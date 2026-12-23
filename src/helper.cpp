#include "helper.h"

#include <KAuth/HelperSupport>
#include <QFile>

#include "batteryconfig.h"

static bool modeEnabled(const char *path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) && file.readAll().trimmed() == "1";
}

static KAuth::ActionReply writeValue(const char *path, int value,
                                     const QString &description)
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly))
    {
        auto reply = KAuth::ActionReply::HelperErrorReply();
        reply.setErrorDescription(description);
        return reply;
    }
    const QByteArray data = QByteArray::number(value);
    if (file.write(data) != data.size() || !file.flush())
    {
        auto reply = KAuth::ActionReply::HelperErrorReply();
        reply.setErrorDescription(description);
        return reply;
    }
    file.close();
    return KAuth::ActionReply::SuccessReply();
}

KAuth::ActionReply BatteryControlsHelper::sethealth(const QVariantMap &arguments)
{
    bool valid = false;
    const int value = arguments.value("value").toInt(&valid);
    if (!valid || (value != 0 && value != 1))
    {
        auto reply = KAuth::ActionReply::HelperErrorReply();
        reply.setErrorDescription("The requested battery charge limit value is invalid.");
        return reply;
    }
    if (modeEnabled(calibrationModePath))
    {
        auto reply = KAuth::ActionReply::HelperErrorReply();
        reply.setErrorDescription("The battery charge limit cannot be changed during calibration.");
        return reply;
    }
    return writeValue(healthModePath, value,
                      QStringLiteral("The battery charge limit could not be changed."));
}

KAuth::ActionReply BatteryControlsHelper::setcalibration(const QVariantMap &arguments)
{
    bool valid = false;
    const int value = arguments.value("value").toInt(&valid);
    if (!valid || (value != 0 && value != 1))
    {
        auto reply = KAuth::ActionReply::HelperErrorReply();
        reply.setErrorDescription("The requested battery calibration value is invalid.");
        return reply;
    }
    if (value == 1 && !readPowerState().linePowerOnline)
    {
        auto error = KAuth::ActionReply::HelperErrorReply();
        error.setErrorDescription(
            "Connect the power adapter before starting battery calibration.");
        return error;
    }

    auto reply = writeValue(
        calibrationModePath, value,
        QStringLiteral("Battery calibration could not be changed."));
    if (reply.failed())
    {
        return reply;
    }
    if (value == 1 &&
        (!modeEnabled(calibrationModePath) || modeEnabled(healthModePath)))
    {
        const auto rollback = writeValue(
            calibrationModePath, 0,
            QStringLiteral("Battery calibration could not be rolled back."));
        auto error = KAuth::ActionReply::HelperErrorReply();
        if (rollback.failed())
        {
            error.setErrorDescription(QStringLiteral(
                "Calibration started inconsistently and rollback failed."));
        }
        else
        {
            error.setErrorDescription(QStringLiteral(
                "Calibration did not start with the 80% charge limit disabled and was stopped."));
        }
        return error;
    }
    return reply;
}

KAuth::ActionReply BatteryControlsHelper::restorehealth(const QVariantMap &arguments)
{
    if (!arguments.isEmpty())
    {
        auto reply = KAuth::ActionReply::HelperErrorReply();
        reply.setErrorDescription("The restore-only action does not accept arguments.");
        return reply;
    }
    if (modeEnabled(calibrationModePath))
    {
        auto reply = KAuth::ActionReply::HelperErrorReply();
        reply.setErrorDescription(
            "The 80% charge limit cannot be restored during calibration.");
        return reply;
    }
    return writeValue(
        healthModePath, 1,
        QStringLiteral("The battery charge limit could not be restored."));
}

KAUTH_HELPER_MAIN("com.github.n16akbar.acerbatterycontrols", BatteryControlsHelper)
