#include <KAuth/ActionReply>
#include <KAuth/HelperSupport>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusVariant>
#include <QObject>
#include <QVariant>
#include <QVariantMap>

#include "wmisysfs.h"

class BatteryControlsHelper : public QObject
{
    Q_OBJECT

public Q_SLOTS:
    KAuth::ActionReply sethealth(const QVariantMap &arguments);
    KAuth::ActionReply setcalibration(const QVariantMap &arguments);
};

namespace
{
    KAuth::ActionReply failure(const QString &description)
    {
        auto reply = KAuth::ActionReply::HelperErrorReply();
        reply.setErrorDescription(description);
        return reply;
    }

    bool parseBinaryArg(const QVariantMap &arguments, const QString &key,
                        const QString &label, int *value, QString *error)
    {
        const QVariant raw = arguments.value(key);

        if (raw.typeId() != QMetaType::Int || (raw.toInt() != 0 && raw.toInt() != 1))
        {
            *error = QStringLiteral("The %1 must be 0 or 1.").arg(label);
            return false;
        }

        *value = raw.toInt();
        return true;
    }

    bool readLinePowerOnline(bool *online, QString *error)
    {
        QDBusMessage call = QDBusMessage::createMethodCall(
            QStringLiteral("org.freedesktop.UPower"),
            QStringLiteral("/org/freedesktop/UPower"),
            QStringLiteral("org.freedesktop.DBus.Properties"),
            QStringLiteral("Get"));
        call << QStringLiteral("org.freedesktop.UPower")
             << QStringLiteral("OnBattery");

        const QDBusMessage reply =
            QDBusConnection::systemBus().call(call, QDBus::Block, 2000);
        if (reply.type() != QDBusMessage::ReplyMessage || reply.arguments().isEmpty())
        {
            *error = QStringLiteral("The power source could not be determined.");
            return false;
        }

        const QVariant onBattery =
            reply.arguments().constFirst().value<QDBusVariant>().variant();
        *online = !onBattery.toBool();
        return true;
    }
}

KAuth::ActionReply BatteryControlsHelper::sethealth(const QVariantMap &arguments)
{
    int value = 0;
    QString error;
    if (!parseBinaryArg(arguments, QStringLiteral("value"),
                        QStringLiteral("requested battery value"), &value, &error))
    {
        return failure(error);
    }

    if (readWmiMode(calibrationModePath).enabled)
    {
        return failure(QStringLiteral(
            "The battery charge limit cannot be changed during calibration."));
    }

    QString writeError;
    if (!writeWmiMode(healthModePath, value == 1, &writeError))
    {
        return failure(
            QStringLiteral("The battery charge limit could not be changed: %1")
                .arg(writeError));
    }

    auto reply = KAuth::ActionReply::SuccessReply();
    reply.addData(QStringLiteral("healthMode"), value == 1);
    return reply;
}

KAuth::ActionReply
BatteryControlsHelper::setcalibration(const QVariantMap &arguments)
{
    int value = 0;
    QString error;
    if (!parseBinaryArg(arguments, QStringLiteral("value"),
                        QStringLiteral("requested battery value"), &value, &error))
    {
        return failure(error);
    }

    QString writeError;

    if (value == 1)
    {
        bool online = false;
        QString powerError;
        if (!readLinePowerOnline(&online, &powerError))
        {
            return failure(powerError);
        }

        if (!online)
        {
            return failure(QStringLiteral(
                "Connect the power adapter before starting battery "
                "calibration."));
        }

        const WmiMode healthMode = readWmiMode(healthModePath);

        if (healthMode.enabled && !writeWmiMode(healthModePath, false, &writeError))
        {
            return failure(
                QStringLiteral("The battery charge limit could not be "
                               "disabled: %1")
                    .arg(writeError));
        }

        if (!writeWmiMode(calibrationModePath, true, &writeError))
        {
            if (healthMode.enabled)
            {
                QString ignored;
                writeWmiMode(healthModePath, true, &ignored);
            }
            return failure(
                QStringLiteral("Battery calibration could not be started: %1")
                    .arg(writeError));
        }

        auto reply = KAuth::ActionReply::SuccessReply();
        if (healthMode.available)
        {
            reply.addData(QStringLiteral("healthMode"), false);
        }
        reply.addData(QStringLiteral("calibrationMode"), true);
        return reply;
    }

    int restore = 1;
    if (!parseBinaryArg(arguments, QStringLiteral("restoreHealth"),
                        QStringLiteral("restored battery value"), &restore,
                        &error))
    {
        return failure(error);
    }

    const bool restoreEnabled = restore == 1;

    const WmiMode healthMode = readWmiMode(healthModePath);

    if (!writeWmiMode(calibrationModePath, false, &writeError))
    {
        return failure(
            QStringLiteral("Battery calibration could not be stopped: %1")
                .arg(writeError));
    }

    if (healthMode.available && healthMode.enabled != restoreEnabled
        && !writeWmiMode(healthModePath, restoreEnabled, &writeError))
    {
        return failure(
            QStringLiteral("The battery charge limit could not be restored: %1")
                .arg(writeError));
    }

    auto reply = KAuth::ActionReply::SuccessReply();
    reply.addData(QStringLiteral("calibrationMode"), false);
    if (healthMode.available)
    {
        reply.addData(QStringLiteral("healthMode"), restoreEnabled);
    }
    return reply;
}

KAUTH_HELPER_MAIN("com.github.n16akbar.acerbatterycontrols",
                  BatteryControlsHelper)

#include "helper.moc"
