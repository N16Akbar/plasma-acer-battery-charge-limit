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

    readonly property alias controller: backend

    Plasmoid.icon: "battery-full-symbolic"

    BatteryControls {
        id: backend
    }

    toolTipMainText: "Acer Battery Controls"

    toolTipSubText: {
        if (backend.busy) {
            return "Applying battery setting...";
        }

        if (backend.errorMessage.length > 0) {
            return backend.errorMessage;
        }

        if (backend.chargeOnceActive) {
            if (backend.capacityAvailable) {
                return "One-time charge (" + backend.capacityPercent + "%)";
            }

            return "One-time charge";
        }

        if (!backend.healthAvailable && !backend.calibrationAvailable && !backend.temperatureAvailable) {
            return "Battery controls are unavailable";
        }

        if (backend.calibrationEnabled) {
            return "Calibrating...";
        }

        if (backend.healthEnabled) {
            return "Charging limited to 80%";
        }

        return "Charging allowed to 100%";
    }

    switchWidth: Kirigami.Units.gridUnit
    switchHeight: Kirigami.Units.gridUnit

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
                    enabled: backend.canChangeChargeLimit
                    focus: root.expanded

                    onClicked: {
                        backend.setHealthEnabled(checked);
                    }
                }
            }

            Binding {
                target: chargeLimitSwitch
                property: "checked"
                value: {
                    if (backend.busy) {
                        return chargeLimitSwitch.checked;
                    }

                    return backend.healthEnabled;
                }
            }
        }

        Layout.minimumWidth: Kirigami.Units.gridUnit * 20
        implicitWidth: Kirigami.Units.gridUnit * 26
        implicitHeight: contentLayout.implicitHeight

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
                    Layout.fillWidth: true
                    Layout.margins: Kirigami.Units.largeSpacing
                    visible: backend.errorMessage.length > 0
                    type: Kirigami.MessageType.Error
                    text: backend.errorMessage
                }

                ChargeOnceItem {
                    Layout.fillWidth: true
                    backend: root.controller
                }

                TemperatureItem {
                    Layout.fillWidth: true
                    backend: root.controller
                }

                RowLayout {
                    Layout.fillWidth: true
                    Layout.leftMargin: Kirigami.Units.largeSpacing
                    Layout.rightMargin: Kirigami.Units.largeSpacing
                    Layout.topMargin: Kirigami.Units.largeSpacing + Kirigami.Units.smallSpacing
                    Layout.bottomMargin: Kirigami.Units.smallSpacing
                    spacing: Kirigami.Units.largeSpacing

                    Kirigami.Heading {
                        text: "Advanced"
                        level: 5
                        type: Kirigami.Heading.Type.Primary
                        font.weight: Font.Bold
                        opacity: 0.7
                        textFormat: Text.PlainText
                    }

                    Kirigami.Separator {
                        Layout.fillWidth: true
                    }
                }

                CalibrationItem {
                    Layout.fillWidth: true
                    backend: root.controller
                }
            }
        }
    }
}
