#include "helper.h"

#include <KAuth/HelperSupport>
#include <QFile>

static constexpr auto healthModePath =
    "/sys/bus/wmi/drivers/acer-wmi-battery/health_mode";

static constexpr auto calibrationModePath =
    "/sys/bus/wmi/drivers/acer-wmi-battery/calibration_mode";

static bool modeEnabled(const char *path)
{
    QFile file(path);

    return
        file.open(QIODevice::ReadOnly) &&
        file.readAll().trimmed() == "1";
}

KAuth::ActionReply BatteryHealthHelper::sethealth(
    const QVariantMap &arguments)
{
    bool valid = false;
    const int value = arguments.value("value").toInt(&valid);

    if (!valid || (value != 0 && value != 1)) {
        auto reply = KAuth::ActionReply::HelperErrorReply();
        reply.setErrorDescription(
            "The requested battery charge limit value is invalid."
        );
        return reply;
    }

    if (modeEnabled(calibrationModePath)) {
        auto reply = KAuth::ActionReply::HelperErrorReply();
        reply.setErrorDescription(
            "The battery charge limit cannot be changed during calibration."
        );
        return reply;
    }

    QFile file(healthModePath);

    if (!file.open(QIODevice::WriteOnly)) {
        auto reply = KAuth::ActionReply::HelperErrorReply();
        reply.setErrorDescription(
            "The battery charge limit could not be changed."
        );
        return reply;
    }

    const QByteArray data = QByteArray::number(value);

    if (file.write(data) != data.size()) {
        auto reply = KAuth::ActionReply::HelperErrorReply();
        reply.setErrorDescription(
            "The battery charge limit could not be changed."
        );
        return reply;
    }

    return KAuth::ActionReply::SuccessReply();
}

KAUTH_HELPER_MAIN(
    "io.github.n16akbar.acerbatteryhealth",
    BatteryHealthHelper
)
