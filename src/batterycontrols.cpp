#include "batterycontrols.h"

#include <KAuth/Action>
#include <KAuth/ExecuteJob>
#include <KJob>
#include <QDBusConnection>
#include <QFile>
#include <QGuiApplication>
#include <QScreen>
#include <QSettings>
#include <QVariantMap>
#include <QWindow>

#include "batteryconfig.h"

static constexpr auto settingsOrganization = "N16Akbar";
static constexpr auto settingsApplication = "AcerBatteryControls";
static constexpr auto chargeOnceActiveKey = "operations/chargeOnceActive";
static constexpr auto helperId = "com.github.n16akbar.acerbatterycontrols";

BatteryControls::BatteryControls(QObject *parent) : QObject(parent)
{
    loadChargeOnceState();
    refresh();
}

bool BatteryControls::healthAvailable() const { return m_healthAvailable; }

bool BatteryControls::healthEnabled() const { return m_healthEnabled; }

bool BatteryControls::calibrationAvailable() const
{
    return m_calibrationAvailable;
}

bool BatteryControls::calibrationEnabled() const { return m_calibrationEnabled; }

bool BatteryControls::temperatureAvailable() const
{
    return m_temperatureAvailable;
}

double BatteryControls::temperatureCelsius() const
{
    return m_temperatureCelsius;
}

bool BatteryControls::busy() const { return m_busy; }

QString BatteryControls::errorMessage() const { return m_errorMessage; }

bool BatteryControls::capacityAvailable() const { return m_capacityAvailable; }

int BatteryControls::capacityPercent() const { return m_capacityPercent; }

bool BatteryControls::chargeOnceActive() const { return m_chargeOnceActive; }
bool BatteryControls::linePowerOnline() const { return m_linePowerOnline; }

BatteryOperationState BatteryControls::operationState() const
{
    return {m_busy,
            m_healthAvailable,
            m_healthEnabled,
            m_calibrationAvailable,
            m_calibrationEnabled,
            m_chargeOnceActive,
            m_capacityAvailable,
            m_capacityPercent,
            m_linePowerAvailable,
            m_linePowerOnline};
}

bool BatteryControls::canChangeChargeLimit() const
{
    return BatteryOperationPolicy::canChangeChargeLimit(operationState());
}
bool BatteryControls::canStartChargeOnce() const
{
    return BatteryOperationPolicy::canStartChargeOnce(operationState());
}
bool BatteryControls::canStopChargeOnce() const
{
    return BatteryOperationPolicy::canStopChargeOnce(operationState());
}
bool BatteryControls::canStartCalibration() const
{
    return BatteryOperationPolicy::canStartCalibration(operationState());
}
bool BatteryControls::canStopCalibration() const
{
    return BatteryOperationPolicy::canStopCalibration(operationState());
}

void BatteryControls::loadChargeOnceState()
{
    QSettings settings(settingsOrganization, settingsApplication);
    m_chargeOnceActive = settings.value(chargeOnceActiveKey, false).toBool();
    setChargeOnceWatching(m_chargeOnceActive);
}

void BatteryControls::setChargeOnceActive(bool active)
{
    m_chargeOnceActive = active;
    QSettings settings(settingsOrganization, settingsApplication);
    settings.setValue(chargeOnceActiveKey, active);
    settings.sync();
    setChargeOnceWatching(active);
}

void BatteryControls::setChargeOnceWatching(bool watching)
{
    if (watching)
    {
        QDBusConnection::systemBus().connect(
            QStringLiteral("org.freedesktop.UPower"),
            QStringLiteral("/org/freedesktop.UPower/devices/DisplayDevice"),
            QStringLiteral("org.freedesktop.DBus.Properties"),
            QStringLiteral("PropertiesChanged"),
            this,
            SLOT(onUpowerPropertiesChanged(QString, QVariantMap, QStringList)));
    }
    else
    {
        QDBusConnection::systemBus().disconnect(
            QStringLiteral("org.freedesktop.UPower"),
            QStringLiteral("/org/freedesktop.UPower/devices/DisplayDevice"),
            QStringLiteral("org.freedesktop.DBus.Properties"),
            QStringLiteral("PropertiesChanged"),
            this,
            SLOT(onUpowerPropertiesChanged(QString, QVariantMap, QStringList)));
    }
}

void BatteryControls::onUpowerPropertiesChanged(const QString &interface,
                                              const QVariantMap &changed,
                                              const QStringList &)
{
    if (interface != QStringLiteral("org.freedesktop.UPower.Device"))
    {
        return;
    }

    if (!changed.contains(QStringLiteral("Percentage")) &&
        !changed.contains(QStringLiteral("State")))
    {
        return;
    }

    refresh();

    if (m_chargeOnceActive &&
        ((m_capacityAvailable && m_capacityPercent >= 100) ||
         m_batteryStatus.compare(QStringLiteral("Full"), Qt::CaseInsensitive) == 0) &&
        !m_busy)
    {
        restoreHealthMode();
    }
}

QWindow *BatteryControls::createAuthenticationHost()
{
    if (m_authenticationHost)
    {
        return m_authenticationHost.get();
    }

    QWindow *focusedWindow = QGuiApplication::focusWindow();
    QScreen *targetScreen = QGuiApplication::primaryScreen();
    if (focusedWindow != nullptr)
    {
        targetScreen = focusedWindow->screen();
    }

    if (targetScreen == nullptr)
    {
        return nullptr;
    }

    const QRect availableGeometry = targetScreen->availableGeometry();

    auto host = std::make_unique<QWindow>(targetScreen);
    host->setTitle(QStringLiteral("Acer Battery Controls Authentication"));
    host->setFlags(Qt::Tool | Qt::FramelessWindowHint |
                   Qt::WindowDoesNotAcceptFocus);
    host->setOpacity(0.0);
    host->resize(1, 1);
    host->setPosition(availableGeometry.center());
    host->create();
    host->show();

    m_authenticationHost = std::move(host);
    return m_authenticationHost.get();
}

void BatteryControls::destroyAuthenticationHost()
{
    if (!m_authenticationHost)
    {
        return;
    }

    m_authenticationHost->hide();
    m_authenticationHost->destroy();
    m_authenticationHost.reset();
}

void BatteryControls::refresh()
{
    QFile healthFile(healthModePath);
    QFile calibrationFile(calibrationModePath);
    QFile temperatureFile(temperaturePath);

    m_errorMessage.clear();

    m_healthAvailable = false;
    m_healthEnabled = false;
    m_calibrationAvailable = false;
    m_calibrationEnabled = false;
    m_temperatureAvailable = false;
    m_temperatureCelsius = 0.0;

    const BatteryPowerState power = readPowerState();
    m_capacityAvailable = power.capacityAvailable;
    m_capacityPercent = power.capacityPercent;
    m_batteryStatus = power.batteryStatus;
    m_linePowerAvailable = power.linePowerAvailable;
    m_linePowerOnline = power.linePowerOnline;

    if (healthFile.open(QIODevice::ReadOnly))
    {
        const QByteArray value = healthFile.readAll().trimmed();

        if (value == "0" || value == "1")
        {
            m_healthAvailable = true;
            m_healthEnabled = value == "1";
        }
    }

    if (calibrationFile.open(QIODevice::ReadOnly))
    {
        const QByteArray value = calibrationFile.readAll().trimmed();

        if (value == "0" || value == "1")
        {
            m_calibrationAvailable = true;
            m_calibrationEnabled = value == "1";
        }
    }

    if (temperatureFile.open(QIODevice::ReadOnly))
    {
        bool valid = false;
        const double value = temperatureFile.readAll().trimmed().toDouble(&valid);

        if (valid)
        {
            m_temperatureAvailable = true;
            m_temperatureCelsius = value / 1000.0;
        }
    }

    if (m_chargeOnceActive && m_calibrationEnabled)
    {
        setChargeOnceActive(false);
        m_restoreLimitAfterCalibration = true;
        m_errorMessage = QStringLiteral(
            "One-time charging stopped because calibration is running.");
    }
    else if (m_chargeOnceActive && m_healthAvailable && m_healthEnabled)
    {
        setChargeOnceActive(false);
    }

    if (m_restoreLimitAfterCalibration && !m_calibrationEnabled && !m_busy)
    {
        if (m_healthAvailable && !m_healthEnabled)
        {
            restoreHealthMode();
        }
        else
        {
            m_restoreLimitAfterCalibration = false;
        }
    }

    if (m_healthEnabled && m_calibrationEnabled)
    {
        m_errorMessage = QStringLiteral(
            "Battery calibration and the 80% charge limit are both active. Stop calibration before changing charging settings.");
    }

    Q_EMIT stateChanged();
}

void BatteryControls::setCalibrationEnabled(bool enabled)
{
    if ((enabled && !canStartCalibration()) ||
        (!enabled && !canStopCalibration()))
    {
        m_errorMessage = QStringLiteral(
            "Calibration cannot be changed right now.");
        Q_EMIT stateChanged();
        return;
    }

    int calibrationValue = 0;
    if (enabled)
    {
        calibrationValue = 1;
    }

    runModeAction(
        QStringLiteral("com.github.n16akbar.acerbatterycontrols.setcalibration"),
        calibrationValue);
}

void BatteryControls::runModeAction(const QString &actionId, int value,
                                  const std::function<void()> &onSuccess)
{
    m_busy = true;
    m_errorMessage.clear();
    Q_EMIT stateChanged();

    KAuth::Action action(actionId);
    action.setHelperId(helperId);

    QVariantMap arguments;
    arguments.insert("value", value);
    action.setArguments(arguments);

    QWindow *authenticationHost = createAuthenticationHost();

    if (authenticationHost == nullptr)
    {
        m_busy = false;
        m_errorMessage =
            QStringLiteral("No screen is available for authentication.");
        Q_EMIT stateChanged();
        return;
    }

    action.setParentWindow(authenticationHost);

    KAuth::ExecuteJob *job = action.execute();

    connect(job, &KJob::result, this, [this, onSuccess](KJob *completedJob)
            {
        m_busy = false;
        destroyAuthenticationHost();

        if (onSuccess && !completedJob->error()) {
            onSuccess();
        }

        refresh();

        if (completedJob->error()) {
            m_errorMessage = completedJob->errorString();
            Q_EMIT stateChanged();
        } });

    job->start();
}

void BatteryControls::restoreHealthMode()
{
    if (!canStopChargeOnce() && !m_restoreLimitAfterCalibration)
    {
        m_errorMessage = QStringLiteral(
            "The 80% limit cannot be restored right now.");
        Q_EMIT stateChanged();
        return;
    }

    if (m_calibrationEnabled)
    {
        m_errorMessage = QStringLiteral(
            "The 80% limit cannot be restored right now.");
        Q_EMIT stateChanged();
        return;
    }

    m_restoreLimitAfterCalibration = false;
    m_busy = true;
    m_errorMessage.clear();
    Q_EMIT stateChanged();

    KAuth::Action action("com.github.n16akbar.acerbatterycontrols.restorehealth");
    action.setHelperId(helperId);

    KAuth::ExecuteJob *job = action.execute();

    connect(job, &KJob::result, this, [this](KJob *completedJob)
            {
        m_busy = false;

        if (!completedJob->error()) {
            setChargeOnceActive(false);
        }

        refresh();

        if (completedJob->error()) {
            m_errorMessage = completedJob->errorString();
            Q_EMIT stateChanged();
        } });

    job->start();
}

void BatteryControls::setHealthEnabled(bool enabled)
{
    if (enabled == m_healthEnabled)
    {
        return;
    }

    if (!canChangeChargeLimit())
    {
        m_errorMessage = QStringLiteral(
            "The charge limit cannot be changed right now.");
        Q_EMIT stateChanged();
        return;
    }

    int healthValue = 0;
    if (enabled)
    {
        healthValue = 1;
    }

    runModeAction(
        QStringLiteral("com.github.n16akbar.acerbatterycontrols.sethealth"),
        healthValue);
}

void BatteryControls::startChargeOnce()
{
    if (!canStartChargeOnce())
    {
        m_errorMessage = QStringLiteral(
            "One-time charging cannot start right now.");
        Q_EMIT stateChanged();
        return;
    }

    runModeAction(
        QStringLiteral("com.github.n16akbar.acerbatterycontrols.sethealth"), 0,
        [this]
        { setChargeOnceActive(true); });
}

void BatteryControls::cancelChargeOnce() { restoreHealthMode(); }
