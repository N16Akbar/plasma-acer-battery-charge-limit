<div align="center">

<a href="https://github.com/N16Akbar/plasma-acer-battery-charge-limit">
  <img src="docs/images/acer-battery-controls-256.png" alt="Acer Battery Controls icon" width="112" />
</a>

# Acer Battery Controls

**A system tray widget for KDE Plasma 6 to manage battery charging on supported Acer laptops.**

<p>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-MIT-6e7681?style=for-the-badge" alt="License: MIT" /></a>
  <a href="https://kde.org/plasma-desktop/"><img src="https://img.shields.io/badge/KDE%20Plasma%206-1d99f3?style=for-the-badge&logo=kdeplasma&logoColor=white" alt="KDE Plasma 6" /></a>
  <a href="https://www.qt.io/"><img src="https://img.shields.io/badge/Qt%206-41cd52?style=for-the-badge&logo=qt&logoColor=white" alt="Qt 6" /></a>
</p>

<sub>
  <a href="#usage">Usage</a> &nbsp;·&nbsp;
  <a href="#building-from-source">Building from Source</a> &nbsp;·&nbsp;
  <a href="#acknowledgements">Acknowledgements</a> &nbsp;·&nbsp;
  <a href="#license">License</a>
</sub>

<br />
<br />

<table>
  <tr>
    <td align="center">
      <img src="docs/images/widget-preview.png" alt="Acer Battery Controls widget preview" />
    </td>
  </tr>
</table>

</div>

> [!NOTE]
> Designed for the Acer Aspire A514-54, this widget requires the [`acer-wmi-battery`](https://github.com/frederik-h/acer-wmi-battery) kernel driver and works on any laptop supported in [`MODELS.md`](https://github.com/frederik-h/acer-wmi-battery/blob/main/MODELS.md).

---

## Usage

1. Add the widget from **Add or Manage Widgets**, or open **Configure System Tray** to enable it. Go to **General**, search for **Acer Battery Controls**, and choose how you want it shown.
2. Open the widget from the system tray. Here, you can toggle the battery charge limit, see the battery temperature, and run battery calibration.

> [!NOTE]
> The calibration feature has not been tested by me yet.

## Building from Source

### Prerequisites

Make sure the following are installed.

- [`acer-wmi-battery`](https://github.com/frederik-h/acer-wmi-battery)
- KDE Plasma 6 (who would've guessed)
- Qt 6
- KDE Frameworks 6
- CMake
- Ninja

> [!IMPORTANT]
> This widget needs to be installed system-wide, otherwise this will not work.

```bash
# Clone this repository
git clone https://github.com/N16Akbar/plasma-acer-battery-charge-limit
cd plasma-acer-battery-charge-limit

# Build and install the project to /usr
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr
cmake --build build
sudo cmake --install build

# Restart plasmashell to reload the widget
systemctl --user restart plasma-plasmashell.service
```

---

## Acknowledgements

**[acer-wmi-battery](https://github.com/frederik-h/acer-wmi-battery)** by **[frederik-h](https://github.com/frederik-h)** for the battery kernel driver.

## License

This project is licensed under the [MIT License](LICENSE).
