pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts

import org.kde.kirigami as Kirigami
import org.kde.plasma.components as PlasmaComponents
import org.kde.plasma.extras as PlasmaExtras
import org.kde.plasma.plasmoid

import com.github.n16akbar.acerbatterycontrols

PlasmoidItem {
    id: root

    BatteryControls {
        id: backend
    }

    Plasmoid.icon: {
        if ((backend.chargeOnceActive || backend.calibrationEnabled) && !backend.linePowerOnline) {
            return "battery-caution-symbolic";
        }
        if (backend.chargeOnceActive) {
            if (backend.batteryState === BatteryControls.BatteryStateCharging) {
                return "battery-100-charging-symbolic";
            }
            return "battery-good-symbolic";
        }
        if (backend.calibrationEnabled) {
            return "battery-caution-symbolic";
        }
        if (backend.healthEnabled) {
            return "battery-080-symbolic";
        }
        return "battery-full-symbolic";
    }

    toolTipMainText: "Acer Battery Controls"

    toolTipSubText: {
        if (backend.busy) {
            return "Applying settings...";
        }

        if (backend.errorMessage.length > 0) {
            return backend.errorMessage;
        }

        if (backend.stateWarning.length > 0) {
            return backend.stateWarning;
        }

        if (!backend.healthAvailable && !backend.calibrationAvailable && !backend.temperatureAvailable) {
            return "Battery controls are unavailable";
        }

        if (backend.chargeOnceActive) {
            if (!backend.linePowerOnline) {
                return "Please reconnect the power adapter to run one-time charge";
            }

            if (backend.capacityAvailable) {
                return "One-time charge (" + backend.capacityPercent + "%)";
            }

            return "Charging to 100% once";
        }

        if (backend.calibrationEnabled) {
            if (!backend.linePowerOnline) {
                return "Please reconnect the power adapter to run calibration";
            }

            if (backend.capacityAvailable) {
                return "In calibration (" + backend.capacityPercent + "%)";
            }

            return "In calibration";
        }

        if (backend.healthEnabled) {
            return "Limited charging to 80%";
        }

        return "Charging to 100%";
    }

    onExpandedChanged: {
        if (root.expanded) {
            backend.refresh();
        }
    }

    fullRepresentation: PlasmaExtras.Representation {
        collapseMarginsHint: true

        header: PlasmaExtras.PlasmoidHeading {
            contentItem: RowLayout {
                spacing: Kirigami.Units.smallSpacing

                PlasmaComponents.Switch {
                    id: chargeLimitSwitch

                    text: "Limit charging to 80%"
                    icon.name: "battery-080-symbolic"
                    checked: backend.healthEnabled
                    enabled: backend.canChangeChargeLimit
                    focus: root.expanded

                    onToggled: {
                        const target = checked;
                        checked = Qt.binding(() => backend.healthEnabled);
                        backend.setHealthEnabled(target);
                    }
                }

                Item {
                    Layout.fillWidth: true
                }

                PlasmaComponents.BusyIndicator {
                    visible: backend.busy
                    running: backend.busy

                    Layout.preferredWidth: Kirigami.Units.iconSizes.smallMedium
                    Layout.preferredHeight: Kirigami.Units.iconSizes.smallMedium
                }
            }
        }

        Layout.minimumWidth: Kirigami.Units.gridUnit * 20
        implicitWidth: Kirigami.Units.gridUnit * 26
        implicitHeight: Math.min(contentLayout.implicitHeight, Kirigami.Units.gridUnit * 24)

        PlasmaComponents.ScrollView {
            id: scroller

            anchors.fill: parent
            contentWidth: availableWidth
            contentHeight: contentLayout.implicitHeight

            PlasmaComponents.ScrollBar.horizontal.policy: Qt.ScrollBarAlwaysOff

            ColumnLayout {
                id: contentLayout

                width: scroller.availableWidth
                spacing: 0

                Kirigami.InlineMessage {
                    id: errorBanner

                    Layout.fillWidth: true
                    Layout.topMargin: Kirigami.Units.smallSpacing
                    Layout.leftMargin: Kirigami.Units.smallSpacing
                    Layout.rightMargin: Kirigami.Units.smallSpacing
                    Layout.bottomMargin: 0
                    visible: backend.errorMessage.length > 0
                    type: Kirigami.MessageType.Error
                    text: backend.errorMessage

                    actions: [
                        Kirigami.Action {
                            icon.name: "dialog-close"
                            text: "Dismiss"
                            onTriggered: backend.clearError()
                        }
                    ]
                }

                Kirigami.InlineMessage {
                    Layout.fillWidth: true
                    Layout.topMargin: Kirigami.Units.smallSpacing
                    Layout.leftMargin: Kirigami.Units.smallSpacing
                    Layout.rightMargin: Kirigami.Units.smallSpacing
                    Layout.bottomMargin: 0
                    visible: backend.stateWarning.length > 0
                    type: Kirigami.MessageType.Warning
                    text: backend.stateWarning
                }

                RowLayout {
                    id: chargeOnceRow

                    Layout.fillWidth: true
                    Layout.leftMargin: Kirigami.Units.largeSpacing
                    Layout.rightMargin: Kirigami.Units.largeSpacing
                    Layout.topMargin: Kirigami.Units.largeSpacing
                    Layout.bottomMargin: 0
                    spacing: Kirigami.Units.largeSpacing

                    readonly property string title: backend.chargeOnceActive ? "Charging to 100% once" : "Charge to 100% once"

                    Kirigami.Icon {
                        source: {
                            if (backend.chargeOnceActive && !backend.linePowerOnline) {
                                return "battery-caution-symbolic";
                            }
                            return backend.chargeOnceActive ? "battery-100-charging-symbolic" : "battery-100-symbolic";
                        }
                        Layout.preferredWidth: Kirigami.Units.iconSizes.smallMedium
                        Layout.preferredHeight: Kirigami.Units.iconSizes.smallMedium
                    }

                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: Kirigami.Units.smallSpacing

                        PlasmaComponents.Label {
                            Layout.fillWidth: true
                            text: chargeOnceRow.title
                            textFormat: Text.PlainText
                            elide: Text.ElideRight
                        }

                        PlasmaComponents.Label {
                            Layout.fillWidth: true
                            color: Kirigami.Theme.disabledTextColor
                            textFormat: Text.PlainText
                            elide: Text.ElideRight

                            text: {
                                if (backend.chargeOnceActive) {
                                    if (!backend.linePowerOnline) {
                                        return "Please reconnect the power adapter";
                                    }

                                    if (backend.capacityAvailable) {
                                        return backend.capacityPercent + "%";
                                    }

                                    return "Waiting for battery charge level...";
                                }

                                if (!backend.healthAvailable) {
                                    return "Charge limit unavailable";
                                }

                                if (backend.calibrationEnabled) {
                                    return "Unavailable while calibration is running";
                                }

                                if (!backend.healthEnabled) {
                                    return "Turn on the 80% charge limit first";
                                }

                                if (!backend.capacityAvailable) {
                                    return "Battery level unavailable";
                                }

                                if (!backend.linePowerOnline) {
                                    return "Connect the power adapter to start";
                                }

                                if (backend.capacityPercent >= 100) {
                                    return "Battery is already at 100%";
                                }

                                return "Restores the 80% limit afterwards";
                            }
                        }
                    }

                    PlasmaComponents.Button {
                        enabled: backend.chargeOnceActive ? backend.canStopChargeOnce : backend.canStartChargeOnce
                        text: backend.chargeOnceActive ? "Stop" : "Start"

                        onClicked: {
                            if (backend.chargeOnceActive) {
                                backend.cancelChargeOnce();
                            } else {
                                backend.startChargeOnce();
                            }
                        }
                    }
                }

                RowLayout {
                    id: temperatureRow

                    Layout.fillWidth: true
                    Layout.leftMargin: Kirigami.Units.largeSpacing
                    Layout.rightMargin: Kirigami.Units.largeSpacing
                    Layout.topMargin: Kirigami.Units.largeSpacing
                    Layout.bottomMargin: 0
                    spacing: Kirigami.Units.largeSpacing

                    readonly property color heatColor: {
                        if (!backend.temperatureAvailable) {
                            return Kirigami.Theme.disabledTextColor;
                        }
                        if (backend.temperatureCelsius >= 45.0) {
                            return Kirigami.Theme.negativeTextColor;
                        }
                        if (backend.temperatureCelsius >= 38.0) {
                            return Kirigami.Theme.neutralTextColor;
                        }
                        return Kirigami.Theme.textColor;
                    }

                    Kirigami.Icon {
                        source: "temperature-normal-symbolic"
                        color: temperatureRow.heatColor
                        Layout.preferredWidth: Kirigami.Units.iconSizes.smallMedium
                        Layout.preferredHeight: Kirigami.Units.iconSizes.smallMedium
                    }

                    PlasmaComponents.Label {
                        Layout.fillWidth: true
                        text: "Temperature"
                        textFormat: Text.PlainText
                        elide: Text.ElideRight
                    }

                    PlasmaComponents.Label {
                        text: {
                            if (!backend.temperatureRead) {
                                return "—";
                            }
                            if (backend.temperatureAvailable) {
                                return backend.temperatureCelsius.toFixed(1) + " °C";
                            }
                            return "Cannot read temperature";
                        }
                        color: temperatureRow.heatColor
                        textFormat: Text.PlainText
                    }
                }

                PlasmaComponents.ItemDelegate {
                    id: calibrationDelegate

                    Layout.fillWidth: true
                    hoverEnabled: backend.calibrationAvailable && !backend.calibrationEnabled
                    topPadding: Kirigami.Units.largeSpacing
                    bottomPadding: Kirigami.Units.largeSpacing
                    leftPadding: Kirigami.Units.largeSpacing
                    rightPadding: Kirigami.Units.largeSpacing

                    property bool confirmationVisible: false

                    text: "Calibration"

                    onClicked: {
                        if (backend.calibrationAvailable && !backend.calibrationEnabled) {
                            confirmationVisible = !confirmationVisible;
                        }
                    }

                    contentItem: RowLayout {
                        spacing: Kirigami.Units.largeSpacing

                        ColumnLayout {
                            Layout.fillWidth: true

                            PlasmaComponents.Label {
                                Layout.fillWidth: true
                                text: calibrationDelegate.text
                                textFormat: Text.PlainText
                                elide: Text.ElideRight
                            }

                            PlasmaComponents.Label {
                                Layout.fillWidth: true
                                visible: text.length > 0
                                color: Kirigami.Theme.disabledTextColor
                                textFormat: Text.PlainText
                                wrapMode: Text.WordWrap

                                text: {
                                    if (!backend.calibrationAvailable) {
                                        return "Battery calibration is unavailable";
                                    }

                                    if (backend.chargeOnceActive) {
                                        return "Unavailable while charging to 100% once";
                                    }

                                    if (backend.calibrationEnabled) {
                                        if (!backend.linePowerOnline) {
                                            return "Please reconnect the power adapter";
                                        }

                                        if (backend.batteryState === BatteryControls.BatteryStateCharging) {
                                            return "Charging";
                                        }

                                        if (backend.batteryState === BatteryControls.BatteryStateDischarging) {
                                            return "Discharging";
                                        }

                                        if (backend.batteryState === BatteryControls.BatteryStateFullyCharged) {
                                            return "Fully charged";
                                        }

                                        return "Not charging";
                                    }

                                    if (!backend.capacityAvailable) {
                                        return "Battery level unavailable";
                                    }

                                    if (!backend.linePowerOnline) {
                                        return "Connect the power adapter to start";
                                    }

                                    return "";
                                }
                            }
                        }

                        Kirigami.Icon {
                            Layout.preferredWidth: Kirigami.Units.iconSizes.smallMedium
                            Layout.preferredHeight: Kirigami.Units.iconSizes.smallMedium

                            visible: !backend.calibrationEnabled
                            source: calibrationDelegate.confirmationVisible ? "arrow-up" : "arrow-down"
                        }

                        PlasmaComponents.Button {
                            visible: backend.calibrationEnabled
                            enabled: backend.canStopCalibration
                            text: "Stop"

                            onClicked: {
                                calibrationDelegate.confirmationVisible = false;
                                backend.setCalibrationEnabled(false);
                            }
                        }
                    }
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    Layout.leftMargin: Kirigami.Units.largeSpacing
                    Layout.rightMargin: Kirigami.Units.largeSpacing
                    Layout.topMargin: 0
                    Layout.bottomMargin: Kirigami.Units.largeSpacing

                    visible: calibrationDelegate.confirmationVisible && !backend.calibrationEnabled

                    PlasmaComponents.Label {
                        Layout.fillWidth: true
                        text: "Experimental: This may take a long time, and your previous charge limit will be restored afterwards."
                        textFormat: Text.PlainText
                        wrapMode: Text.WordWrap
                    }

                    PlasmaComponents.Button {
                        text: "Start"
                        enabled: backend.canStartCalibration
                        Layout.alignment: Qt.AlignRight

                        onClicked: {
                            calibrationDelegate.confirmationVisible = false;
                            backend.setCalibrationEnabled(true);
                        }
                    }
                }
            }
        }
    }
}
