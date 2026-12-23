<div align="center">

[![Acer Battery Controls icon](docs/images/acer-battery-controls-256.png)](https://github.com/N16Akbar/acer-battery-controls)

# Acer Battery Controls

**A KDE Plasma 6 system tray widget for managing battery charging on Acer laptops.**

Requires the experimental [`acer-wmi-battery`](https://github.com/frederik-h/acer-wmi-battery) kernel driver. Designed for the Acer Aspire A514-54 (see [`MODELS.md`](https://github.com/frederik-h/acer-wmi-battery/blob/main/MODELS.md) for compatibility with other models).

[![License: MIT](https://img.shields.io/badge/License-MIT-6e7681?style=flat-square)](LICENSE)
[![KDE Plasma 6](https://img.shields.io/badge/KDE%20Plasma%206-1d99f3?style=flat-square&logo=kdeplasma&logoColor=white)](https://kde.org/plasma-desktop/)
[![Qt 6](https://img.shields.io/badge/Qt%206-41cd52?style=flat-square&logo=qt&logoColor=white)](https://www.qt.io/)

[Usage](#usage) • [Requirements](#requirements) • [Installation](#build-from-source) • [License](#license)

![Acer Battery Controls widget preview](docs/images/widget-preview.png)

</div>

---

<!-- ## Features

| **Charge limit switch** | Toggle Acer Battery Health Mode to limit charging to about 80%. Threshold is fixed by the firmware. |
| **Charge to 100% once** | Temporarily lift the 80% limit for a single full charge. The limit restores automatically at 100%. |
| **Battery temperature** | Show temperature of the battery. |
| **Calibration** | Run a full calibration cycle to improve capacity estimates. Experimental, like the upstream driver. | -->

## Usage

Add the widget from Plasma's widget picker. It appears in the system tray.

## Requirements

- [`acer-wmi-battery`](https://github.com/frederik-h/acer-wmi-battery)
- KDE Plasma 6
- Qt 6
- KDE Frameworks 6
- CMake
- Ninja

## Build From Source

```bash
# Build the project and prepare installation to /usr
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr
cmake --build build

# Install system-wide, or the widget will not work
sudo cmake --install build

# Restart plasmashell to reload the widget
systemctl --user restart plasma-plasmashell.service
```

## Acknowledgements

Battery control comes from the [`acer-wmi-battery`](https://github.com/frederik-h/acer-wmi-battery) kernel driver.

## License

This project is licensed under the [MIT License](LICENSE).
