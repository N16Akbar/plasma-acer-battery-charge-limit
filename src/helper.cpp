#include "helper.h"

#include <KAuth/HelperSupport>
#include <QFile>

static constexpr auto healthModePath =
    "/sys/bus/wmi/drivers/acer-wmi-battery/health_mode";

KAuth::ActionReply BatteryHealthHelper::set(
    const QVariantMap &arguments)
{
    bool valid = false;
    const int value = arguments.value("value").toInt(&valid);

    if (!valid || (value != 0 && value != 1)) {
        auto reply = KAuth::ActionReply::HelperErrorReply();
        reply.setErrorDescription("The requested charge-limit value is invalid.");
        return reply;
    }

    if (!QFile::exists(healthModePath)) {
        auto reply = KAuth::ActionReply::HelperErrorReply();
        reply.setErrorDescription(
            "The acer-wmi-battery driver is not available.");
        return reply;
    }

    QFile file(healthModePath);

    if (!file.open(QIODevice::WriteOnly)) {
        auto reply = KAuth::ActionReply::HelperErrorReply();
        reply.setErrorDescription(
            "The battery charge limit could not be changed.");
        return reply;
    }

    const QByteArray data = QByteArray::number(value);

    if (file.write(data) != data.size()) {
        auto reply = KAuth::ActionReply::HelperErrorReply();
        reply.setErrorDescription(
            "The battery charge limit could not be changed.");
        return reply;
    }

    return KAuth::ActionReply::SuccessReply();
}

KAUTH_HELPER_MAIN(
    "io.github.n16akbar.acerbatteryhealth",
    BatteryHealthHelper
)