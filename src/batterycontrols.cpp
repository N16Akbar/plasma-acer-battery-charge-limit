#include "batterycontrols.h"

#include <QtConcurrent/QtConcurrent>

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusReply>
#include <QDBusVariant>
#include <QSettings>
#include <QStandardPaths>
#include <QVariantMap>

#include <KAuth/Action>
#include <KAuth/ExecuteJob>
#include <KJob>

static constexpr auto helperId = "com.github.n16akbar.acerbatterycontrols";
static const auto sethealthActionId =
    QStringLiteral("com.github.n16akbar.acerbatterycontrols.sethealth");
static const auto setcalibrationActionId =
    QStringLiteral("com.github.n16akbar.acerbatterycontrols.setcalibration");

namespace
{
    QString stateFilePath()
    {
        return QStandardPaths::writableLocation(QStandardPaths::GenericStateLocation) +
               QStringLiteral("/acerbatterycontrols.ini");
    }

    QVariant readState(const QString &key, const QVariant &fallback)
    {
        QSettings settings(stateFilePath(), QSettings::IniFormat);
        return settings.value(key, fallback);
    }

    void writeState(const QString &key, const QVariant &value)
    {
        QSettings settings(stateFilePath(), QSettings::IniFormat);
        settings.setValue(key, value);
        settings.sync();
    }

    void removeState(const QString &key)
    {
        QSettings settings(stateFilePath(), QSettings::IniFormat);
        settings.remove(key);
        settings.sync();
    }

    const auto chargeOnceKey = QStringLiteral("chargeOnceActive");
    const auto preCalibrationKey = QStringLiteral("preCalibrationHealthMode");

    const auto healthModeDataKey = QStringLiteral("healthMode");
    const auto calibrationModeDataKey = QStringLiteral("calibrationMode");

    const QString upowerService = QStringLiteral("org.freedesktop.UPower");
    const QString upowerPath = QStringLiteral("/org/freedesktop/UPower");
    const QString upowerDevicePath =
        QStringLiteral("/org/freedesktop/UPower/devices/DisplayDevice");
    const QString upowerDaemonInterface = QStringLiteral("org.freedesktop.UPower");
    const QString upowerDeviceInterface = QStringLiteral("org.freedesktop.UPower.Device");
    const QString propertiesInterface =
        QStringLiteral("org.freedesktop.DBus.Properties");

    const QString onBatteryKey = QStringLiteral("OnBattery");
    const QString percentageKey = QStringLiteral("Percentage");
    const QString stateKey = QStringLiteral("State");
    const QString presentKey = QStringLiteral("IsPresent");

    constexpr std::uint8_t presentBit = 1 << 0;
    constexpr std::uint8_t percentageBit = 1 << 1;
    constexpr std::uint8_t stateBit = 1 << 2;

    std::uint8_t powerKeyBit(const QString &key)
    {
        if (key == presentKey)
        {
            return presentBit;
        }
        if (key == percentageKey)
        {
            return percentageBit;
        }
        if (key == stateKey)
        {
            return stateBit;
        }
        return 0;
    }
}

BatteryControls::BatteryControls(QObject *parent) : QObject(parent)
{
    m_chargeOnceActive = readState(chargeOnceKey, false).toBool();

    connect(&m_refreshWatcher, &QFutureWatcherBase::finished, this,
            &BatteryControls::onRefreshFinished);

    QDBusConnection bus = QDBusConnection::systemBus();
    bus.connect(upowerService, upowerPath, propertiesInterface,
                QStringLiteral("PropertiesChanged"), this,
                SLOT(onUpowerChanged(QString, QVariantMap, QStringList)));
    bus.connect(upowerService, upowerDevicePath, propertiesInterface,
                QStringLiteral("PropertiesChanged"), this,
                SLOT(onUpowerChanged(QString, QVariantMap, QStringList)));

    readDaemonPower();
    readDevicePower();
    refreshHardware(false);
}

void BatteryControls::refresh()
{
    refreshHardware(true);
}

void BatteryControls::refreshHardware(bool includeTemperature)
{
    if (m_refreshWatcher.isRunning())
    {
        m_refreshQueued = true;
        m_queuedTemperature = m_queuedTemperature || includeTemperature;
        return;
    }

    m_startedGeneration = m_generation;

    m_refreshWatcher.setFuture(QtConcurrent::run([includeTemperature]() -> WmiSnapshot
                                                 {
        WmiSnapshot snapshot;
        snapshot.health = readWmiMode(healthModePath);
        snapshot.calibration = readWmiMode(calibrationModePath);
        if (includeTemperature)
        {
            snapshot.temperature = readWmiTemperature();
            snapshot.temperatureRead = true;
        }
        return snapshot; }));
}

void BatteryControls::onRefreshFinished()
{
    const WmiSnapshot snapshot = m_refreshWatcher.result();
    const bool stale = m_startedGeneration != m_generation;

    if (!stale)
    {
        applySnapshot(snapshot);
    }
    else if (snapshot.temperatureRead)
    {
        applyTemperature(snapshot.temperature);
    }

    if (m_refreshQueued)
    {
        const bool includeTemp = m_queuedTemperature;
        m_refreshQueued = false;
        m_queuedTemperature = false;
        refreshHardware(includeTemp);
    }
}

void BatteryControls::applySnapshot(const WmiSnapshot &snapshot)
{
    if (m_healthAvailable != snapshot.health.available ||
        m_healthEnabled != snapshot.health.enabled)
    {
        m_healthAvailable = snapshot.health.available;
        m_healthEnabled = snapshot.health.enabled;
        Q_EMIT healthChanged();
    }

    if (m_calibrationAvailable != snapshot.calibration.available ||
        m_calibrationEnabled != snapshot.calibration.enabled)
    {
        m_calibrationAvailable = snapshot.calibration.available;
        m_calibrationEnabled = snapshot.calibration.enabled;
        Q_EMIT calibrationChanged();
    }

    if (snapshot.temperatureRead)
    {
        applyTemperature(snapshot.temperature);
    }

    syncState();
    maybeStopChargeOnce();
}

void BatteryControls::applyTemperature(const WmiTemperature &temperature)
{
    const bool firstRead = !m_temperatureRead;
    const bool changed = firstRead ||
                         m_temperatureAvailable != temperature.available ||
                         m_temperatureCelsius != temperature.celsius;

    m_temperatureRead = true;
    m_temperatureAvailable = temperature.available;
    m_temperatureCelsius = temperature.celsius;

    if (changed)
    {
        Q_EMIT temperatureChanged();
    }
}

void BatteryControls::applyModeState(const QVariantMap &data)
{
    const auto health = data.constFind(healthModeDataKey);
    if (health != data.constEnd())
    {
        const bool enabled = health->toBool();
        if (!m_healthAvailable || m_healthEnabled != enabled)
        {
            m_healthAvailable = true;
            m_healthEnabled = enabled;
            Q_EMIT healthChanged();
        }
    }

    const auto calibration = data.constFind(calibrationModeDataKey);
    if (calibration != data.constEnd())
    {
        const bool enabled = calibration->toBool();
        if (!m_calibrationAvailable || m_calibrationEnabled != enabled)
        {
            m_calibrationAvailable = true;
            m_calibrationEnabled = enabled;
            Q_EMIT calibrationChanged();
        }
    }
}

void BatteryControls::readDaemonPower()
{
    delete m_daemonPowerWatcher.data();
    m_daemonSignalPending = false;

    QDBusConnection bus = QDBusConnection::systemBus();

    QDBusMessage call = QDBusMessage::createMethodCall(
        upowerService, upowerPath, propertiesInterface, QStringLiteral("Get"));
    call << upowerDaemonInterface << onBatteryKey;

    m_daemonPowerWatcher =
        new QDBusPendingCallWatcher(bus.asyncCall(call, 2000), this);
    connect(m_daemonPowerWatcher, &QDBusPendingCallWatcher::finished, this,
            [this](QDBusPendingCallWatcher *watcher)
            {
                watcher->deleteLater();

                const QDBusReply<QDBusVariant> reply(*watcher);
                if (reply.isValid() && !m_daemonSignalPending)
                {
                    applyPowerProperties(
                        upowerDaemonInterface,
                        QVariantMap{{onBatteryKey, reply.value().variant()}});
                }
                m_daemonSignalPending = false;
            });
}

void BatteryControls::readDevicePower()
{
    delete m_devicePowerWatcher.data();
    m_deviceSignalMask = 0;

    QDBusConnection bus = QDBusConnection::systemBus();

    QDBusMessage call = QDBusMessage::createMethodCall(
        upowerService, upowerDevicePath, propertiesInterface,
        QStringLiteral("GetAll"));
    call << upowerDeviceInterface;

    m_devicePowerWatcher =
        new QDBusPendingCallWatcher(bus.asyncCall(call, 2000), this);
    connect(m_devicePowerWatcher, &QDBusPendingCallWatcher::finished, this,
            [this](QDBusPendingCallWatcher *watcher)
            {
                watcher->deleteLater();

                const QDBusReply<QVariantMap> reply(*watcher);
                if (reply.isValid())
                {
                    QVariantMap watched;
                    const QVariantMap all = reply.value();
                    for (auto it = all.cbegin(); it != all.cend(); ++it)
                    {
                        const auto bit = powerKeyBit(it.key());
                        if (bit && !(m_deviceSignalMask & bit))
                        {
                            watched.insert(it.key(), it.value());
                        }
                    }

                    if (!watched.isEmpty())
                    {
                        applyPowerProperties(upowerDeviceInterface, watched);
                    }
                }
                m_deviceSignalMask = 0;
            });
}

void BatteryControls::applyPowerProperties(const QString &interface,
                                           const QVariantMap &props)
{
    bool lineChanged = false;
    bool powerDirty = false;

    if (interface == upowerDaemonInterface)
    {
        const auto onBattery = props.constFind(onBatteryKey);
        if (onBattery != props.constEnd() && onBattery->isValid())
        {
            const bool online = !onBattery->toBool();
            lineChanged = m_linePowerOnline != online;
            m_linePowerOnline = online;
        }
    }
    else if (interface == upowerDeviceInterface)
    {
        const bool wasCapacityAvailable = capacityAvailable();
        const int previousPercent = m_capacityPercent;
        const BatteryState previousState = m_batteryState;

        const auto present = props.constFind(presentKey);
        if (present != props.constEnd())
        {
            m_batteryPresent = present->isValid() && present->toBool();
        }

        const auto percentage = props.constFind(percentageKey);
        if (percentage != props.constEnd())
        {
            m_percentageValid = percentage->isValid();
            if (m_percentageValid)
            {
                m_capacityPercent = qRound(percentage->toDouble());
            }
        }

        const auto state = props.constFind(stateKey);
        if (state != props.constEnd() && state->isValid())
        {
            m_batteryState = static_cast<BatteryState>(state->toUInt());
        }

        powerDirty = wasCapacityAvailable != capacityAvailable() ||
                     previousPercent != m_capacityPercent ||
                     previousState != m_batteryState;
    }

    if (!lineChanged && !powerDirty)
    {
        return;
    }

    if (lineChanged)
    {
        Q_EMIT linePowerChanged();
    }
    if (powerDirty)
    {
        Q_EMIT powerChanged();
    }

    syncState();
    maybeStopChargeOnce();
}

void BatteryControls::onUpowerChanged(const QString &interface,
                                      const QVariantMap &changed,
                                      const QStringList &invalidated)
{
    const bool daemonSignal = interface == upowerDaemonInterface;
    const bool deviceSignal = interface == upowerDeviceInterface;
    if (!daemonSignal && !deviceSignal)
    {
        return;
    }

    QVariantMap watched;
    for (auto it = changed.cbegin(); it != changed.cend(); ++it)
    {
        const auto bit = powerKeyBit(it.key());
        if (daemonSignal && it.key() == onBatteryKey)
        {
            m_daemonSignalPending = true;
        }
        else if (deviceSignal && bit)
        {
            m_deviceSignalMask |= bit;
        }
        else
        {
            continue;
        }

        watched.insert(it.key(), it.value());
    }

    if (!watched.isEmpty())
    {
        applyPowerProperties(interface, watched);
    }

    const bool daemonInvalidated =
        daemonSignal && invalidated.contains(onBatteryKey);
    bool deviceInvalidated = false;
    if (deviceSignal)
    {
        for (const QString &key : invalidated)
        {
            if (powerKeyBit(key))
            {
                deviceInvalidated = true;
                break;
            }
        }
    }

    if (daemonInvalidated)
    {
        readDaemonPower();
    }
    if (deviceInvalidated)
    {
        readDevicePower();
    }
}

void BatteryControls::syncState()
{
    bool chargeOnceDirty = false;
    if (m_chargeOnceActive && m_calibrationEnabled)
    {
        m_chargeOnceInterrupted = true;
        m_chargeOnceActive = false;
        writeState(chargeOnceKey, false);
        chargeOnceDirty = true;
    }
    else if (m_chargeOnceActive && m_healthAvailable && m_healthEnabled)
    {
        m_chargeOnceActive = false;
        writeState(chargeOnceKey, false);
        chargeOnceDirty = true;
    }

    if (!m_calibrationEnabled)
    {
        m_chargeOnceInterrupted = false;
    }

    QString warning;
    if (m_chargeOnceInterrupted)
    {
        warning = QStringLiteral(
            "One-time charging stopped because calibration is running.");
    }
    else if (m_healthEnabled && m_calibrationEnabled)
    {
        warning = QStringLiteral(
            "Battery calibration and the 80% charge limit are both "
            "active. Stop calibration before changing charging settings.");
    }
    const bool warningDirty = m_stateWarning != warning;
    m_stateWarning = warning;

    const bool limitSwitchable =
        m_healthAvailable && !m_calibrationEnabled && !m_chargeOnceActive;
    const bool calibrationSwitchable =
        m_calibrationAvailable && !m_calibrationEnabled && !m_chargeOnceActive;
    const bool powerReady = capacityAvailable() && m_capacityPercent < 100;

    const bool canChangeChargeLimit = !m_busy && limitSwitchable;
    const bool canStartChargeOnce = !m_busy && limitSwitchable &&
                                    m_healthEnabled && powerReady &&
                                    m_linePowerOnline;
    const bool canStopChargeOnce =
        !m_busy && m_chargeOnceActive && m_healthAvailable;
    const bool canStartCalibration =
        !m_busy && calibrationSwitchable && capacityAvailable() &&
        m_linePowerOnline;
    const bool canStopCalibration = !m_busy && m_calibrationEnabled;

    const bool permissionsDirty =
        canChangeChargeLimit != m_canChangeChargeLimit ||
        canStartChargeOnce != m_canStartChargeOnce ||
        canStopChargeOnce != m_canStopChargeOnce ||
        canStartCalibration != m_canStartCalibration ||
        canStopCalibration != m_canStopCalibration;

    m_canChangeChargeLimit = canChangeChargeLimit;
    m_canStartChargeOnce = canStartChargeOnce;
    m_canStopChargeOnce = canStopChargeOnce;
    m_canStartCalibration = canStartCalibration;
    m_canStopCalibration = canStopCalibration;

    if (chargeOnceDirty)
    {
        Q_EMIT chargeOnceChanged();
    }
    if (warningDirty)
    {
        Q_EMIT warningChanged();
    }
    if (permissionsDirty)
    {
        Q_EMIT permissionsChanged();
    }
}

void BatteryControls::maybeStopChargeOnce()
{
    if (!m_chargeOnceActive || m_busy || !m_canStopChargeOnce ||
        m_calibrationEnabled)
    {
        return;
    }

    const bool finished = m_batteryState == BatteryStateFullyCharged ||
                          (m_batteryState == BatteryStatePendingCharge &&
                           m_capacityPercent >= 100);
    if (!finished)
    {
        m_chargeOnceStopFailed = false;
        return;
    }

    if (m_chargeOnceStopFailed)
    {
        return;
    }

    m_chargeOnceStopFailed = true;

    runModeAction(sethealthActionId,
                  QVariantMap{{QStringLiteral("value"), 1}});
}

void BatteryControls::setBusy(bool busy)
{
    if (m_busy == busy)
    {
        return;
    }

    m_busy = busy;
    Q_EMIT busyChanged();
    syncState();
}

void BatteryControls::setErrorMessage(const QString &message)
{
    if (m_errorMessage == message)
    {
        return;
    }

    m_errorMessage = message;
    Q_EMIT errorChanged();
}

void BatteryControls::clearError()
{
    setErrorMessage(QString());
}

bool BatteryControls::require(bool condition, const QString &message)
{
    if (condition)
    {
        return true;
    }

    setErrorMessage(message);
    return false;
}

void BatteryControls::setHealthEnabled(bool enabled)
{
    if (enabled == m_healthEnabled)
    {
        return;
    }

    if (!require(m_canChangeChargeLimit,
                 QStringLiteral("The charge limit cannot be changed right now.")))
    {
        return;
    }

    runModeAction(sethealthActionId,
                  QVariantMap{{QStringLiteral("value"), enabled ? 1 : 0}});
}

void BatteryControls::setCalibrationEnabled(bool enabled)
{
    if (enabled)
    {
        if (!require(m_canStartCalibration,
                     QStringLiteral("Calibration cannot be changed right now.")))
        {
            return;
        }

        const int previousHealthMode = m_healthEnabled ? 1 : 0;
        runModeAction(setcalibrationActionId,
                      QVariantMap{{QStringLiteral("value"), 1}},
                      [this, previousHealthMode]
                      { writeState(preCalibrationKey, previousHealthMode); });
        return;
    }

    if (!require(m_canStopCalibration,
                 QStringLiteral("Calibration cannot be changed right now.")))
    {
        return;
    }

    bool storedOk = false;
    const int stored = readState(preCalibrationKey, 1).toInt(&storedOk);
    const int restore = (storedOk && stored == 0) ? 0 : 1;

    runModeAction(setcalibrationActionId,
                  QVariantMap{{QStringLiteral("value"), 0},
                              {QStringLiteral("restoreHealth"), restore}},
                  [this] { removeState(preCalibrationKey); });
}

void BatteryControls::startChargeOnce()
{
    if (!require(m_canStartChargeOnce,
                 QStringLiteral("One-time charging cannot start right now.")))
    {
        return;
    }

    runModeAction(sethealthActionId, QVariantMap{{QStringLiteral("value"), 0}},
                  [this]
                  {
                      m_chargeOnceStopFailed = false;
                      m_chargeOnceActive = true;
                      writeState(chargeOnceKey, true);
                      Q_EMIT chargeOnceChanged();
                  });
}

void BatteryControls::cancelChargeOnce()
{
    if (!require(m_canStopChargeOnce,
                 QStringLiteral("The 80% limit cannot be restored right now.")))
    {
        return;
    }

    runModeAction(sethealthActionId,
                  QVariantMap{{QStringLiteral("value"), 1}});
}

void BatteryControls::runModeAction(const QString &actionId,
                                    const QVariantMap &arguments,
                                    const std::function<void()> &onSuccess)
{
    setBusy(true);
    setErrorMessage(QString());

    KAuth::Action action(actionId);
    action.setHelperId(helperId);
    action.setArguments(arguments);

    KAuth::ExecuteJob *job = action.execute();

    connect(job, &KJob::result, this,
            [this, onSuccess](KJob *completedJob)
            {
                if (completedJob->error())
                {
                    setBusy(false);
                    setErrorMessage(completedJob->errorString());
                    ++m_generation;
                    refreshHardware(false);
                    return;
                }

                m_busy = false;
                Q_EMIT busyChanged();

                ++m_generation;

                applyModeState(
                    static_cast<KAuth::ExecuteJob *>(completedJob)->data());

                if (onSuccess)
                {
                    onSuccess();
                }

                syncState();
            });

    job->start();
}
