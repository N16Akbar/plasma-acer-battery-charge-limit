cmake_minimum_required(VERSION 3.16)

project(acer-battery-health LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ECM REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

set(QT_MAJOR_VERSION 6)

include(KDEInstallDirs6)
include(KDECMakeSettings)
include(KDECompilerSettings)

find_package(Qt6 REQUIRED COMPONENTS Core Qml)
qt_policy(SET QTP0001 NEW)

find_package(KF6 REQUIRED COMPONENTS Auth CoreAddons)
find_package(Plasma REQUIRED COMPONENTS Plasma)

qt_add_qml_module(batteryhealth
    URI io.github.n16akbar.acerbatteryhealth
    VERSION 1.0
    SHARED
    OUTPUT_DIRECTORY
        ${CMAKE_CURRENT_BINARY_DIR}/io/github/n16akbar/acerbatteryhealth
    SOURCES
        src/batteryhealth.cpp
        src/batteryhealth.h
)

set_target_properties(batteryhealthplugin PROPERTIES
    PREFIX "lib"
)

target_include_directories(batteryhealth
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)


target_link_libraries(batteryhealth
    PRIVATE
        Qt6::Core
        Qt6::Qml
        KF6::AuthCore
        KF6::CoreAddons
)

install(
    TARGETS batteryhealth
    LIBRARY DESTINATION ${KDE_INSTALL_LIBDIR}
)

install(
    TARGETS batteryhealthplugin
    LIBRARY DESTINATION
        ${KDE_INSTALL_QMLDIR}/io/github/n16akbar/acerbatteryhealth
)

install(
    FILES
        ${CMAKE_CURRENT_BINARY_DIR}/io/github/n16akbar/acerbatteryhealth/qmldir
        ${CMAKE_CURRENT_BINARY_DIR}/io/github/n16akbar/acerbatteryhealth/batteryhealth.qmltypes
    DESTINATION
        ${KDE_INSTALL_QMLDIR}/io/github/n16akbar/acerbatteryhealth
)

add_executable(acerbatteryhealthhelper
    src/helper.cpp
    src/helper.h
)

target_link_libraries(acerbatteryhealthhelper
    PRIVATE
        Qt6::Core
        KF6::AuthCore
)

install(
    TARGETS acerbatteryhealthhelper
    DESTINATION ${KAUTH_HELPER_INSTALL_DIR}
)

kauth_install_helper_files(
    acerbatteryhealthhelper
    io.github.n16akbar.acerbatteryhealth
    root
)

kauth_install_actions(
    io.github.n16akbar.acerbatteryhealth
    io.github.n16akbar.acerbatteryhealth.actions
)

plasma_install_package(
    package
    io.github.n16akbar.acerbatteryhealth
)
