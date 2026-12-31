cmake_minimum_required(VERSION 3.16)

project(acer-battery-controls VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

configure_file(
  metadata.json.in
  ${CMAKE_CURRENT_BINARY_DIR}/metadata.json @ONLY)

find_package(ECM REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

set(QT_MAJOR_VERSION 6)

include(KDEInstallDirs6)
include(KDECMakeSettings)
include(KDECompilerSettings)
include(ECMQmlModule)

find_package(Qt6 REQUIRED COMPONENTS Core Qml Concurrent DBus)
qt_policy(SET QTP0001 NEW)

find_package(KF6 REQUIRED COMPONENTS Auth CoreAddons)
find_package(Plasma REQUIRED COMPONENTS Plasma)

ecm_add_qml_module(batterycontrols
  URI
  com.github.n16akbar.acerbatterycontrols
  VERSION
  1.0
  GENERATE_PLUGIN_SOURCE)

target_sources(batterycontrols
  PRIVATE
  src/batterycontrols.cpp
  src/batterycontrols.h
  src/wmisysfs.cpp
  src/wmisysfs.h)

target_include_directories(batterycontrols
  PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(
  batterycontrols PRIVATE Qt6::Core Qt6::Qml Qt6::Concurrent Qt6::DBus
  KF6::AuthCore KF6::CoreAddons)

ecm_finalize_qml_module(batterycontrols)

add_executable(acerbatterycontrolshelper src/helper.cpp src/wmisysfs.cpp
  src/wmisysfs.h)

target_link_libraries(acerbatterycontrolshelper PRIVATE Qt6::Core Qt6::DBus
  KF6::AuthCore)

install(TARGETS acerbatterycontrolshelper DESTINATION ${KAUTH_HELPER_INSTALL_DIR})

kauth_install_helper_files(acerbatterycontrolshelper
  com.github.n16akbar.acerbatterycontrols root)

kauth_install_actions(com.github.n16akbar.acerbatterycontrols
  com.github.n16akbar.acerbatterycontrols.actions)

plasma_install_package(package com.github.n16akbar.acerbatterycontrols)

install(
  FILES ${CMAKE_CURRENT_BINARY_DIR}/metadata.json
  DESTINATION
  ${KDE_INSTALL_DATADIR}/plasma/plasmoids/com.github.n16akbar.acerbatterycontrols)
