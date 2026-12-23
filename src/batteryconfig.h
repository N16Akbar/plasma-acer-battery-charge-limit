#pragma once

#include <QDir>
#include <QFile>
#include <QString>
#include <QStringList>

inline constexpr auto healthModePath =
    "/sys/bus/wmi/drivers/acer-wmi-battery/health_mode";

inline constexpr auto calibrationModePath =
    "/sys/bus/wmi/drivers/acer-wmi-battery/calibration_mode";

inline constexpr auto temperaturePath =
    "/sys/bus/wmi/drivers/acer-wmi-battery/temperature";

struct BatteryPowerState
{
    bool capacityAvailable = false;
    int capacityPercent = 0;
    QString batteryStatus;
    bool linePowerAvailable = false;
    bool linePowerOnline = false;
};

inline BatteryPowerState readPowerState()
{
    BatteryPowerState state;

    const QDir supplies(QStringLiteral("/sys/class/power_supply"));
    const QStringList entries =
        supplies.entryList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);

    for (const QString &entry : entries)
    {
        const QString basePath = supplies.filePath(entry);
        QFile typeFile(basePath + QStringLiteral("/type"));
        if (!typeFile.open(QIODevice::ReadOnly))
        {
            continue;
        }
        const QByteArray type = typeFile.readAll().trimmed();

        if (type == "Battery")
        {
            QFile capacityFile(basePath + QStringLiteral("/capacity"));
            if (capacityFile.open(QIODevice::ReadOnly))
            {
                state.capacityAvailable = true;
                state.capacityPercent =
                    capacityFile.readAll().trimmed().toInt();
            }
            QFile statusFile(basePath + QStringLiteral("/status"));
            if (statusFile.open(QIODevice::ReadOnly))
            {
                state.batteryStatus =
                    QString::fromUtf8(statusFile.readAll().trimmed());
            }
        }
        else if (type == "Mains" || type == "USB" || type == "USB_C")
        {
            QFile onlineFile(basePath + QStringLiteral("/online"));
            if (onlineFile.open(QIODevice::ReadOnly))
            {
                const QByteArray value = onlineFile.readAll().trimmed();
                if (value == "0" || value == "1")
                {
                    state.linePowerAvailable = true;
                    state.linePowerOnline =
                        state.linePowerOnline || value == "1";
                }
            }
        }
    }

    return state;
}
