#include "batteryhealth.h"

#include <KAuth/Action>
#include <KAuth/ExecuteJob>
#include <KJob>
#include <QFile>
#include <QVariantMap>

static constexpr auto healthModePath =
    "/sys/bus/wmi/drivers/acer-wmi-battery/health_mode";

BatteryHealth::BatteryHealth(QObject *parent)
    : QObject(parent)
{
    refresh();
}

bool BatteryHealth::available() const
{
    return m_available;
}

bool BatteryHealth::enabled() const
{
    return m_enabled;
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
    QFile file(healthModePath);

    if (!file.open(QIODevice::ReadOnly)) {
        m_available = false;
        m_enabled = false;
        Q_EMIT stateChanged();
        return;
    }

    const QByteArray value = file.readAll().trimmed();

    if (value == "0") {
        m_available = true;
        m_enabled = false;
    } else if (value == "1") {
        m_available = true;
        m_enabled = true;
    } else {
        m_available = false;
        m_enabled = false;
    }

    Q_EMIT stateChanged();
}

void BatteryHealth::setEnabled(bool enabled)
{
    if (m_busy || !m_available) {
        return;
    }

    m_busy = true;
    m_errorMessage.clear();
    Q_EMIT stateChanged();

    QVariantMap arguments;
    arguments.insert("value", enabled ? 1 : 0);

    KAuth::Action action(
        "io.github.n16akbar.acerbatteryhealth.set"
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

            if (completedJob->error()) {
                m_errorMessage = completedJob->errorString();
            } else {
                m_errorMessage.clear();
            }

            refresh();
        }
    );

    job->start();
}
