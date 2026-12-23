#pragma once

#include <functional>
#include <memory>

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantMap>
#include <QWindow>
#include <QtQml/qqmlregistration.h>

#include "batteryoperationpolicy.h"

class BatteryControls : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(bool healthAvailable READ healthAvailable NOTIFY stateChanged)
    Q_PROPERTY(bool healthEnabled READ healthEnabled NOTIFY stateChanged)
    Q_PROPERTY(
        bool calibrationAvailable READ calibrationAvailable NOTIFY stateChanged)
    Q_PROPERTY(
        bool calibrationEnabled READ calibrationEnabled NOTIFY stateChanged)
    Q_PROPERTY(
        bool temperatureAvailable READ temperatureAvailable NOTIFY stateChanged)
    Q_PROPERTY(
        double temperatureCelsius READ temperatureCelsius NOTIFY stateChanged)
    Q_PROPERTY(bool busy READ busy NOTIFY stateChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY stateChanged)
    Q_PROPERTY(bool capacityAvailable READ capacityAvailable NOTIFY stateChanged)
    Q_PROPERTY(int capacityPercent READ capacityPercent NOTIFY stateChanged)
    Q_PROPERTY(bool chargeOnceActive READ chargeOnceActive NOTIFY stateChanged)
    Q_PROPERTY(bool linePowerOnline READ linePowerOnline NOTIFY stateChanged)
    Q_PROPERTY(bool canChangeChargeLimit READ canChangeChargeLimit NOTIFY stateChanged)
    Q_PROPERTY(bool canStartChargeOnce READ canStartChargeOnce NOTIFY stateChanged)
    Q_PROPERTY(bool canStopChargeOnce READ canStopChargeOnce NOTIFY stateChanged)
    Q_PROPERTY(bool canStartCalibration READ canStartCalibration NOTIFY stateChanged)
    Q_PROPERTY(bool canStopCalibration READ canStopCalibration NOTIFY stateChanged)

public:
    explicit BatteryControls(QObject *parent = nullptr);

    bool healthAvailable() const;
    bool healthEnabled() const;
    bool calibrationAvailable() const;
    bool calibrationEnabled() const;
    bool temperatureAvailable() const;
    double temperatureCelsius() const;
    bool busy() const;
    QString errorMessage() const;
    bool capacityAvailable() const;
    int capacityPercent() const;
    bool chargeOnceActive() const;
    bool linePowerOnline() const;
    bool canChangeChargeLimit() const;
    bool canStartChargeOnce() const;
    bool canStopChargeOnce() const;
    bool canStartCalibration() const;
    bool canStopCalibration() const;

    Q_INVOKABLE void refresh();
    Q_INVOKABLE void setHealthEnabled(bool enabled);
    Q_INVOKABLE void setCalibrationEnabled(bool enabled);
    Q_INVOKABLE void startChargeOnce();
    Q_INVOKABLE void cancelChargeOnce();

Q_SIGNALS:
    void stateChanged();

private:
    QWindow *createAuthenticationHost();
    void destroyAuthenticationHost();
    void loadChargeOnceState();
    void setChargeOnceActive(bool active);
    void setChargeOnceWatching(bool watching);
    BatteryOperationState operationState() const;
    void runModeAction(const QString &actionId, int value,
                       const std::function<void()> &onSuccess = {});
    void restoreHealthMode();
    Q_SLOT void onUpowerPropertiesChanged(const QString &interface,
                                          const QVariantMap &changed,
                                          const QStringList &invalidated);

    bool m_healthAvailable = false;
    bool m_healthEnabled = false;
    bool m_calibrationAvailable = false;
    bool m_calibrationEnabled = false;
    bool m_temperatureAvailable = false;
    double m_temperatureCelsius = 0.0;
    bool m_busy = false;
    QString m_errorMessage;
    bool m_capacityAvailable = false;
    int m_capacityPercent = 0;
    bool m_chargeOnceActive = false;
    bool m_restoreLimitAfterCalibration = false;
    bool m_linePowerAvailable = false;
    bool m_linePowerOnline = false;
    QString m_batteryStatus;
    std::unique_ptr<QWindow> m_authenticationHost;
};
