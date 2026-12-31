#pragma once

#include <cstdint>
#include <functional>

#include <QFutureWatcher>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QVariantMap>

#include <QtQml/qqmlregistration.h>

#include "wmisysfs.h"

class QDBusPendingCallWatcher;

class BatteryControls : public QObject
{
    Q_OBJECT
    QML_ELEMENT

public:
    enum BatteryState
    {
        BatteryStateUnknown = 0,
        BatteryStateCharging = 1,
        BatteryStateDischarging = 2,
        BatteryStateEmpty = 3,
        BatteryStateFullyCharged = 4,
        BatteryStatePendingCharge = 5,
        BatteryStatePendingDischarge = 6,
    };
    Q_ENUM(BatteryState)

    Q_PROPERTY(bool healthAvailable READ healthAvailable NOTIFY healthChanged)
    Q_PROPERTY(bool healthEnabled READ healthEnabled NOTIFY healthChanged)
    Q_PROPERTY(bool calibrationAvailable READ calibrationAvailable NOTIFY
                   calibrationChanged)
    Q_PROPERTY(bool calibrationEnabled READ calibrationEnabled NOTIFY
                   calibrationChanged)
    Q_PROPERTY(bool temperatureAvailable READ temperatureAvailable NOTIFY
                   temperatureChanged)
    Q_PROPERTY(double temperatureCelsius READ temperatureCelsius NOTIFY
                   temperatureChanged)
    Q_PROPERTY(bool temperatureRead READ temperatureRead NOTIFY
                   temperatureChanged)

    Q_PROPERTY(bool capacityAvailable READ capacityAvailable NOTIFY powerChanged)
    Q_PROPERTY(int capacityPercent READ capacityPercent NOTIFY powerChanged)
    Q_PROPERTY(BatteryState batteryState READ batteryState NOTIFY powerChanged)
    Q_PROPERTY(bool linePowerOnline READ linePowerOnline NOTIFY linePowerChanged)

    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)
    Q_PROPERTY(bool chargeOnceActive READ chargeOnceActive NOTIFY
                   chargeOnceChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorChanged)
    Q_PROPERTY(QString stateWarning READ stateWarning NOTIFY warningChanged)

    Q_PROPERTY(bool canChangeChargeLimit READ canChangeChargeLimit NOTIFY
                   permissionsChanged)
    Q_PROPERTY(bool canStartChargeOnce READ canStartChargeOnce NOTIFY
                   permissionsChanged)
    Q_PROPERTY(bool canStopChargeOnce READ canStopChargeOnce NOTIFY
                   permissionsChanged)
    Q_PROPERTY(bool canStartCalibration READ canStartCalibration NOTIFY
                   permissionsChanged)
    Q_PROPERTY(bool canStopCalibration READ canStopCalibration NOTIFY
                   permissionsChanged)

    explicit BatteryControls(QObject *parent = nullptr);

    Q_INVOKABLE void refresh();
    Q_INVOKABLE void setHealthEnabled(bool enabled);
    Q_INVOKABLE void setCalibrationEnabled(bool enabled);
    Q_INVOKABLE void startChargeOnce();
    Q_INVOKABLE void cancelChargeOnce();
    Q_INVOKABLE void clearError();

    bool healthAvailable() const { return m_healthAvailable; }
    bool healthEnabled() const { return m_healthEnabled; }
    bool calibrationAvailable() const { return m_calibrationAvailable; }
    bool calibrationEnabled() const { return m_calibrationEnabled; }
    bool temperatureAvailable() const { return m_temperatureAvailable; }
    double temperatureCelsius() const { return m_temperatureCelsius; }
    bool temperatureRead() const { return m_temperatureRead; }
    bool capacityAvailable() const { return m_batteryPresent && m_percentageValid; }
    int capacityPercent() const { return m_capacityPercent; }
    BatteryState batteryState() const { return m_batteryState; }
    bool linePowerOnline() const { return m_linePowerOnline; }
    bool busy() const { return m_busy; }
    bool chargeOnceActive() const { return m_chargeOnceActive; }
    QString errorMessage() const { return m_errorMessage; }
    QString stateWarning() const { return m_stateWarning; }
    bool canChangeChargeLimit() const { return m_canChangeChargeLimit; }
    bool canStartChargeOnce() const { return m_canStartChargeOnce; }
    bool canStopChargeOnce() const { return m_canStopChargeOnce; }
    bool canStartCalibration() const { return m_canStartCalibration; }
    bool canStopCalibration() const { return m_canStopCalibration; }

Q_SIGNALS:
    void healthChanged();
    void calibrationChanged();
    void temperatureChanged();
    void linePowerChanged();
    void powerChanged();
    void chargeOnceChanged();
    void busyChanged();
    void errorChanged();
    void warningChanged();
    void permissionsChanged();

private:
    void refreshHardware(bool includeTemperature);
    void applySnapshot(const WmiSnapshot &snapshot);
    void applyTemperature(const WmiTemperature &temperature);
    void applyModeState(const QVariantMap &data);
    void applyPowerProperties(const QString &interface, const QVariantMap &props);
    void readDaemonPower();
    void readDevicePower();
    void syncState();
    void maybeStopChargeOnce();
    void setBusy(bool busy);
    void setErrorMessage(const QString &message);
    bool require(bool condition, const QString &message);
    void runModeAction(const QString &actionId, const QVariantMap &arguments,
                       const std::function<void()> &onSuccess = {});
    Q_SLOT void onUpowerChanged(const QString &interface,
                                const QVariantMap &changed,
                                const QStringList &invalidated);
    Q_SLOT void onRefreshFinished();

    QFutureWatcher<WmiSnapshot> m_refreshWatcher;
    bool m_refreshQueued = false;
    bool m_queuedTemperature = false;
    quint64 m_generation = 0;
    quint64 m_startedGeneration = 0;

    bool m_healthAvailable = false;
    bool m_healthEnabled = false;
    bool m_calibrationAvailable = false;
    bool m_calibrationEnabled = false;
    bool m_temperatureAvailable = false;
    double m_temperatureCelsius = 0.0;
    bool m_temperatureRead = false;

    bool m_batteryPresent = false;
    bool m_percentageValid = false;
    int m_capacityPercent = 0;
    BatteryState m_batteryState = BatteryStateUnknown;
    bool m_linePowerOnline = false;
    QPointer<QDBusPendingCallWatcher> m_daemonPowerWatcher;
    QPointer<QDBusPendingCallWatcher> m_devicePowerWatcher;
    bool m_daemonSignalPending = false;
    std::uint8_t m_deviceSignalMask = 0;

    bool m_busy = false;
    bool m_chargeOnceActive = false;
    bool m_chargeOnceStopFailed = false;
    bool m_chargeOnceInterrupted = false;
    QString m_errorMessage;
    QString m_stateWarning;

    bool m_canChangeChargeLimit = false;
    bool m_canStartChargeOnce = false;
    bool m_canStopChargeOnce = false;
    bool m_canStartCalibration = false;
    bool m_canStopCalibration = false;
};
