#include "batteryhealth.h"

#include <KAuth/Action>
#include <KAuth/ExecuteJob>
#include <KJob>
#include <QFile>
#include <QVariantMap>

static constexpr auto healthModePath =
    "/sys/bus/wmi/drivers/acer-wmi-battery/health_mode";

static constexpr auto calibrationModePath =
    "/sys/bus/wmi/drivers/acer-wmi-battery/calibration_mode";

static constexpr auto temperaturePath =
    "/sys/bus/wmi/drivers/acer-wmi-battery/temperature";

BatteryHealth::BatteryHealth(QObject *parent)
    : QObject(parent)
{
    refresh();
}

bool BatteryHealth::healthAvailable() const
{
    return m_healthAvailable;
}

bool BatteryHealth::healthEnabled() const
{
    return m_healthEnabled;
}

bool BatteryHealth::calibrationAvailable() const
{
    return m_calibrationAvailable;
}

bool BatteryHealth::calibrationEnabled() const
{
    return m_calibrationEnabled;
}

bool BatteryHealth::temperatureAvailable() const
{
    return m_temperatureAvailable;
}

double BatteryHealth::temperatureCelsius() const
{
    return m_temperatureCelsius;
}

bool BatteryHealth::busy() const
{
    return m_busy;
}

QString BatteryHealth::errorMessage() const
{
    return m_errorMessage;
}

void BatteryHealth::refresh()
{
    QFile healthFile(healthModePath);
    QFile calibrationFile(calibrationModePath);
    QFile temperatureFile(temperaturePath);

    m_healthAvailable = false;
    m_healthEnabled = false;
    m_calibrationAvailable = false;
    m_calibrationEnabled = false;
    m_temperatureAvailable = false;
    m_temperatureCelsius = 0.0;

    if (healthFile.open(QIODevice::ReadOnly)) {
        const QByteArray value = healthFile.readAll().trimmed();

        if (value == "0" || value == "1") {
            m_healthAvailable = true;
            m_healthEnabled = value == "1";
        }
    }

    if (calibrationFile.open(QIODevice::ReadOnly)) {
        const QByteArray value = calibrationFile.readAll().trimmed();

        if (value == "0" || value == "1") {
            m_calibrationAvailable = true;
            m_calibrationEnabled = value == "1";
        }
    }

    if (temperatureFile.open(QIODevice::ReadOnly)) {
        bool valid = false;
        const double value = temperatureFile.readAll().trimmed().toDouble(&valid);

        if (valid) {
            m_temperatureAvailable = true;
            m_temperatureCelsius = value / 1000.0;
        }
    }

    Q_EMIT stateChanged();
}

void BatteryHealth::setHealthEnabled(bool enabled)
{
    if (m_busy || !m_healthAvailable || m_calibrationEnabled) {
        return;
    }

    m_busy = true;
    m_errorMessage.clear();
    Q_EMIT stateChanged();

    QVariantMap arguments;
    arguments.insert("value", enabled ? 1 : 0);

    KAuth::Action action(
        "io.github.n16akbar.acerbatteryhealth.sethealth"
    );
    action.setHelperId(
        "io.github.n16akbar.acerbatteryhealth"
    );
    action.setArguments(arguments);

    KAuth::ExecuteJob *job = action.execute();

    connect(
        job,
        &KJob::result,
        this,
        [this](KJob *completedJob) {
            m_busy = false;
            m_errorMessage = completedJob->error()
                ? completedJob->errorString()
                : QString();
            refresh();
        }
    );

    job->start();
}
