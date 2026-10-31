# Acer Battery Controls

A KDE Plasma 6 system tray widget for Acer battery controls on supported laptops.

The widget can enable or disable Acer Battery Health Mode, display battery temperature, and show battery calibration status. Battery Health Mode limits charging to about 80%. The threshold is fixed.

This project is designed for the Acer Aspire A514-54 and may not work on other models. It requires the experimental acer-wmi-battery kernel driver.

## Requirements

- KDE Plasma 6
- An Acer laptop supported by acer-wmi-battery
- The acer-wmi-battery driver installed and loaded

## Fedora 44 setup

```bash
sudo dnf install gcc-c++ cmake ninja-build extra-cmake-modules qt6-qtbase-devel qt6-qtdeclarative-devel kf6-kauth-devel kf6-kcoreaddons-devel libplasma-devel
```

## Build and install

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr
cmake --build build
sudo cmake --install build
systemctl --user restart plasma-plasmashell.service
```

## Battery calibration

Battery calibration uses an experimental driver feature and is managed from a terminal.

Before starting, connect AC power. Calibration disables the 80% charge limit, charges the battery to 100%, discharges it, and recharges it once. The process can take a long time. Leave the laptop unused for accurate capacity estimates. Start calibration with:

```bash
echo 1 | sudo tee /sys/bus/wmi/drivers/acer-wmi-battery/calibration_mode
```

After the discharge and recharge cycle finishes, disable calibration manually because the driver does not yet handle the completion event:

```bash
echo 0 | sudo tee /sys/bus/wmi/drivers/acer-wmi-battery/calibration_mode
```
