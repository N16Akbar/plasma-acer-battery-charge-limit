Name:           acer-battery-controls
Version:        1.0.0
Release:        1%{?dist}
Summary:        KDE Plasma 6 widget for battery charging on Acer laptops
License:        MIT
URL:            https://github.com/N16Akbar/plasma-acer-battery-charge-limit
Source0:        %{url}/archive/refs/tags/v%{version}.tar.gz

BuildRequires:  cmake
BuildRequires:  ninja-build
BuildRequires:  gcc-c++
BuildRequires:  extra-cmake-modules
BuildRequires:  qt6-qtbase-devel
BuildRequires:  qt6-qtdeclarative-devel
BuildRequires:  kf6-kauth-devel
BuildRequires:  kf6-kcoreaddons-devel
BuildRequires:  kf6-kconfig-devel
BuildRequires:  libplasma-devel

Requires:       plasma-workspace >= 6.0

%description
A system tray widget for controlling battery charging on Acer laptops. This requires frederik-h/acer-wmi-battery kernel driver.

%prep
%autosetup -n plasma-acer-battery-charge-limit-%{version}

%build
%cmake -G Ninja
%cmake_build

%install
%cmake_install

%files
%license LICENSE
%doc README.md
%{_libdir}/qt6/qml/com/github/n16akbar/acerbatterycontrols/
%{_libexecdir}/kf6/kauth/acerbatterycontrolshelper
%{_datadir}/dbus-1/system.d/com.github.n16akbar.acerbatterycontrols.conf
%{_datadir}/dbus-1/system-services/com.github.n16akbar.acerbatterycontrols.service
%{_datadir}/polkit-1/actions/com.github.n16akbar.acerbatterycontrols.policy
%{_datadir}/plasma/plasmoids/com.github.n16akbar.acerbatterycontrols/
