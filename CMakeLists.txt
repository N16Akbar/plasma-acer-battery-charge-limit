cmake_minimum_required(VERSION 3.16)

project(acer-battery-controls LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ECM REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

set(QT_MAJOR_VERSION 6)

include(KDEInstallDirs6)
include(KDECMakeSettings)
include(KDECompilerSettings)

find_package(Qt6 REQUIRED COMPONENTS Core Qml Gui DBus)
qt_policy(SET QTP0001 NEW)

find_package(KF6 REQUIRED COMPONENTS Auth CoreAddons)
find_package(Plasma REQUIRED COMPONENTS Plasma)

qt_add_qml_module(
  batterycontrols
  URI
  com.github.n16akbar.acerbatterycontrols
  VERSION
  1.0
  SHARED
  OUTPUT_DIRECTORY
  ${CMAKE_CURRENT_BINARY_DIR}/com/github/n16akbar/acerbatterycontrols
  SOURCES
  src/batterycontrols.cpp
  src/batterycontrols.h
  src/batteryoperationpolicy.h)

set_target_properties(batterycontrolsplugin PROPERTIES PREFIX "lib")

target_include_directories(batterycontrols
                           PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(batterycontrols PRIVATE Qt6::Core Qt6::Gui Qt6::Qml
                                               Qt6::DBus KF6::AuthCore
                                               KF6::CoreAddons)

install(TARGETS batterycontrols LIBRARY DESTINATION ${KDE_INSTALL_LIBDIR})

install(
  TARGETS batterycontrolsplugin
  LIBRARY DESTINATION ${KDE_INSTALL_QMLDIR}/com/github/n16akbar/acerbatterycontrols
)

install(
  FILES
    ${CMAKE_CURRENT_BINARY_DIR}/com/github/n16akbar/acerbatterycontrols/qmldir
    ${CMAKE_CURRENT_BINARY_DIR}/com/github/n16akbar/acerbatterycontrols/batterycontrols.qmltypes
  DESTINATION ${KDE_INSTALL_QMLDIR}/com/github/n16akbar/acerbatterycontrols)

add_executable(acerbatterycontrolshelper src/helper.cpp src/helper.h)

target_link_libraries(acerbatterycontrolshelper PRIVATE Qt6::Core KF6::AuthCore)

install(TARGETS acerbatterycontrolshelper DESTINATION ${KAUTH_HELPER_INSTALL_DIR})

kauth_install_helper_files(acerbatterycontrolshelper
                           com.github.n16akbar.acerbatterycontrols root)

kauth_install_actions(com.github.n16akbar.acerbatterycontrols
                      com.github.n16akbar.acerbatterycontrols.actions)

plasma_install_package(package com.github.n16akbar.acerbatterycontrols)
