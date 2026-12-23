Name:           acer-battery-controls
Version:        1.0.0
Release:        1%{?dist}
Summary:        KDE Plasma 6 widget for battery charging on Acer laptops
License:        MIT
URL:            https://github.com/N16Akbar/acer-battery-controls
Source0:        %{url}/archive/refs/tags/v%{version}.tar.gz

BuildRequires:  cmake
BuildRequires:  gcc-c++
BuildRequires:  extra-cmake-modules
BuildRequires:  qt6-qtbase-devel
BuildRequires:  qt6-qtdeclarative-devel
BuildRequires:  kf6-kauth-devel
BuildRequires:  kf6-kcoreaddons-devel
BuildRequires:  libplasma-devel

%if 0%{?suse_version}
BuildRequires:  kf6-extra-cmake-modules
BuildRequires:  qt6-base-devel
BuildRequires:  qt6-declarative-devel
BuildRequires:  libplasma6-devel
%endif

Requires:       (plasma-workspace >= 6.0 or plasma6-workspace)

%description
A system tray widget for controlling battery charging on Acer laptops:
an 80 percent charge limit, a one-time full charge, battery temperature,
and a calibration run. Requires the acer-wmi-battery kernel driver.

%prep
%autosetup -n acer-battery-controls-%{version}

%build
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr
cmake --build build

%install
DESTDIR=%{buildroot} cmake --install build

%files
%license LICENSE
%doc README.md
%{_libdir}/libbatterycontrols.so
%{_libdir}/qt6/qml/com/github/n16akbar/acerbatterycontrols/
%{_libexecdir}/kf6/kauth/acerbatterycontrolshelper
%{_datadir}/dbus-1/system.d/com.github.n16akbar.acerbatterycontrols.conf
%{_datadir}/dbus-1/system-services/com.github.n16akbar.acerbatterycontrols.service
%{_datadir}/polkit-1/actions/com.github.n16akbar.acerbatterycontrols.policy
%{_datadir}/plasma/plasmoids/com.github.n16akbar.acerbatterycontrols/
