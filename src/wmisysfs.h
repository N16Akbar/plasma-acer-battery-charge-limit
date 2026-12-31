#pragma once

#include <QString>

inline constexpr auto healthModePath =
    "/sys/bus/wmi/drivers/acer-wmi-battery/health_mode";

inline constexpr auto calibrationModePath =
    "/sys/bus/wmi/drivers/acer-wmi-battery/calibration_mode";

inline constexpr auto temperaturePath =
    "/sys/bus/wmi/drivers/acer-wmi-battery/temperature";

struct WmiMode
{
    bool available = false;
    bool enabled = false;
};

struct WmiTemperature
{
    bool available = false;
    double celsius = 0.0;
};

struct WmiSnapshot
{
    WmiMode health;
    WmiMode calibration;
    WmiTemperature temperature;
    bool temperatureRead = false;
};

WmiMode readWmiMode(const char *path);

WmiTemperature readWmiTemperature();

bool writeWmiMode(const char *path, bool enabled, QString *error = nullptr);
