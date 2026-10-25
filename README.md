# Battery Charge Limit

My personal KDE Plasma 6 System Tray widget for controlling the 80% battery charge limit on my Acer Aspire A514-54.

This project was created for my own laptop and **may not work on other laptops**. You may use or modify it **at your own risk**. I am not responsible for any problems caused by its use :P

## Requirements

### Runtime

- KDE Plasma 6
- An Acer laptop supported by the [acer-wmi-battery](https://github.com/frederik-h/acer-wmi-battery) kernel driver
- The `acer-wmi-battery` driver installed and loaded

### Fedora 44 Setup

```bash
sudo dnf install gcc-c++ cmake ninja-build extra-cmake-modules qt6-qtbase-devel qt6-qtdeclarative-devel kf6-kauth-devel kf6-kcoreaddons-devel libplasma-devel
```