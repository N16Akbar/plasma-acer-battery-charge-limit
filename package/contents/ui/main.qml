pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts

import org.kde.kirigami as Kirigami
import org.kde.plasma.components as PlasmaComponents
import org.kde.plasma.extras as PlasmaExtras
import org.kde.plasma.plasmoid

import io.github.n16akbar.acerbatteryhealth

PlasmoidItem {
    id: root

    readonly property alias controller: backend

    Plasmoid.icon: "battery"

    BatteryHealth {
        id: backend
    }

    toolTipMainText: "Acer Battery Controls"

    toolTipSubText: {
        if (backend.busy) {
            return "Applying battery charge limit"
        }

        if (backend.errorMessage.length > 0) {
            return backend.errorMessage
        }

        if (!backend.healthAvailable && !backend.calibrationAvailable && !backend.temperatureAvailable) {
            return "Acer battery driver data is unavailable"
        }

        if (backend.calibrationEnabled) {
            return "Battery calibration is active"
        }

        return backend.healthEnabled
            ? "Charging is limited to 80%"
            : "Charging can continue to 100%"
    }

    onExpandedChanged: function () {
        if (root.expanded) {
            backend.refresh()
        }
    }

    function runHealthChange(enabled) {
        root.expanded = false
        Qt.callLater(function () {
            backend.setHealthEnabled(enabled)
        })
    }

    fullRepresentation: PlasmaExtras.Representation {
        collapseMarginsHint: true

        implicitWidth: Kirigami.Units.gridUnit * 24
        implicitHeight: contentLayout.implicitHeight

        ColumnLayout {
            id: contentLayout

            anchors.left: parent.left
            anchors.right: parent.right
            spacing: 0

            Kirigami.InlineMessage {
                Layout.fillWidth: true
                Layout.margins: Kirigami.Units.smallSpacing
                visible: backend.errorMessage.length > 0
                type: Kirigami.MessageType.Error
                text: backend.errorMessage
            }

            ChargeLimitItem {
                Layout.fillWidth: true
                backend: root.controller

                onChangeRequested: function (enabled) {
                    root.runHealthChange(enabled)
                }
            }

            Kirigami.Separator {
                Layout.fillWidth: true
            }

            TemperatureItem {
                Layout.fillWidth: true
                backend: root.controller
            }

            Kirigami.Separator {
                Layout.fillWidth: true
            }

            CalibrationItem {
                Layout.fillWidth: true
                backend: root.controller
            }

            Kirigami.InlineMessage {
                Layout.fillWidth: true
                Layout.margins: Kirigami.Units.smallSpacing
                visible: backend.calibrationAvailable
                type: backend.calibrationEnabled
                    ? Kirigami.MessageType.Warning
                    : Kirigami.MessageType.Information
                text: backend.calibrationEnabled
                    ? "Battery calibration is active. Keep AC power connected and leave the laptop unused. After the discharge and recharge cycle finishes, disable calibration manually with:\n\necho 0 | sudo tee /sys/bus/wmi/drivers/acer-wmi-battery/calibration_mode"
                    : "Battery calibration uses an experimental driver feature and is managed from a terminal. Before starting, connect AC power. Calibration disables the 80% charge limit, charges the battery to 100%, discharges it, and recharges it once. The process can take a long time. Leave the laptop unused for accurate capacity estimates. Start calibration with:\n\necho 1 | sudo tee /sys/bus/wmi/drivers/acer-wmi-battery/calibration_mode"
            }

            PlasmaComponents.BusyIndicator {
                Layout.alignment: Qt.AlignHCenter
                Layout.topMargin: Kirigami.Units.smallSpacing
                Layout.bottomMargin: Kirigami.Units.smallSpacing
                visible: backend.busy
                running: visible
            }
        }
    }
}
