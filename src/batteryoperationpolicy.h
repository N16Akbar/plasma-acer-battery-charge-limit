#pragma once

struct BatteryOperationState
{
    bool busy = false;
    bool healthAvailable = false;
    bool healthEnabled = false;
    bool calibrationAvailable = false;
    bool calibrationEnabled = false;
    bool chargeOnceActive = false;
    bool capacityAvailable = false;
    int capacityPercent = 0;
    bool linePowerAvailable = false;
    bool linePowerOnline = false;
};

struct BatteryOperationPolicy
{
    static bool canChangeChargeLimit(const BatteryOperationState &s)
    {
        return !s.busy && s.healthAvailable && !s.calibrationEnabled &&
               !s.chargeOnceActive;
    }
    static bool canStartChargeOnce(const BatteryOperationState &s)
    {
        return !s.busy && !s.chargeOnceActive && s.healthAvailable &&
               s.healthEnabled && !s.calibrationEnabled && s.capacityAvailable &&
               s.capacityPercent < 100 && s.linePowerAvailable && s.linePowerOnline;
    }
    static bool canStopChargeOnce(const BatteryOperationState &s)
    {
        return !s.busy && s.chargeOnceActive;
    }
    static bool canStartCalibration(const BatteryOperationState &s)
    {
        return !s.busy && s.calibrationAvailable && !s.calibrationEnabled &&
               !s.chargeOnceActive && s.linePowerAvailable && s.linePowerOnline;
    }
    static bool canStopCalibration(const BatteryOperationState &s)
    {
        return !s.busy && s.calibrationAvailable && s.calibrationEnabled;
    }
};
