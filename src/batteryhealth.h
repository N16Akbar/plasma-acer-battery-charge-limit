#pragma once

#include <QObject>
#include <QString>
#include <QtQml/qqmlregistration.h>

class BatteryHealth : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(bool healthAvailable READ healthAvailable NOTIFY stateChanged)
    Q_PROPERTY(bool healthEnabled READ healthEnabled NOTIFY stateChanged)
    Q_PROPERTY(bool calibrationAvailable READ calibrationAvailable NOTIFY stateChanged)
    Q_PROPERTY(bool calibrationEnabled READ calibrationEnabled NOTIFY stateChanged)
    Q_PROPERTY(bool temperatureAvailable READ temperatureAvailable NOTIFY stateChanged)
    Q_PROPERTY(double temperatureCelsius READ temperatureCelsius NOTIFY stateChanged)
    Q_PROPERTY(bool busy READ busy NOTIFY stateChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY stateChanged)

public:
    explicit BatteryHealth(QObject *parent = nullptr);

    bool healthAvailable() const;
    bool healthEnabled() const;
    bool calibrationAvailable() const;
    bool calibrationEnabled() const;
    bool temperatureAvailable() const;
    double temperatureCelsius() const;
    bool busy() const;
    QString errorMessage() const;

    Q_INVOKABLE void refresh();
    Q_INVOKABLE void setHealthEnabled(bool enabled);

Q_SIGNALS:
    void stateChanged();

private:
    bool m_healthAvailable = false;
    bool m_healthEnabled = false;
    bool m_calibrationAvailable = false;
    bool m_calibrationEnabled = false;
    bool m_temperatureAvailable = false;
    double m_temperatureCelsius = 0.0;
    bool m_busy = false;
    QString m_errorMessage;
};
