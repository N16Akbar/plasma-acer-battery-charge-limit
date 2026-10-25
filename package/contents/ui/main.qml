import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts

import org.kde.kirigami as Kirigami
import org.kde.plasma.components as PlasmaComponents
import org.kde.plasma.plasmoid

import io.github.n16akbar.acerbatteryhealth

PlasmoidItem {
    BatteryHealth {
        id: backend
    }

    Plasmoid.icon: "battery"

    toolTipMainText: "Battery Charge Limit"

    toolTipSubText: {
        if (!backend.available) {
            return "The acer-wmi-battery driver is unavailable"
        }

        return backend.enabled
            ? "Charging stops at about 80%"
            : "Charging can continue to 100%"
    }

    fullRepresentation: ColumnLayout {
        spacing: Kirigami.Units.largeSpacing

        Layout.minimumWidth: Kirigami.Units.gridUnit * 18
        Layout.minimumHeight: Kirigami.Units.gridUnit * 11
        Layout.preferredWidth: Kirigami.Units.gridUnit * 20
        Layout.preferredHeight: Kirigami.Units.gridUnit * 12

        RowLayout {
            Layout.fillWidth: true
            Layout.leftMargin: Kirigami.Units.largeSpacing
            Layout.rightMargin: Kirigami.Units.largeSpacing
            Layout.topMargin: Kirigami.Units.smallSpacing

            PlasmaComponents.Label {
                Layout.fillWidth: true
                text: "Stop charging at 80%"
                font.bold: true
            }

            Controls.Switch {
                checked: backend.enabled
                enabled: backend.available

                onClicked: backend.setEnabled(checked)
            }
        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            ColumnLayout {
                anchors.centerIn: parent

                width: Math.min(
                    parent.width - Kirigami.Units.gridUnit * 2,
                    Kirigami.Units.gridUnit * 16
                )

                spacing: Kirigami.Units.smallSpacing

                Kirigami.Icon {
                    Layout.alignment: Qt.AlignHCenter
                    implicitWidth: Kirigami.Units.iconSizes.huge
                    implicitHeight: Kirigami.Units.iconSizes.huge
                    source: "battery"
                }

                PlasmaComponents.Label {
                    Layout.fillWidth: true
                    horizontalAlignment: Text.AlignHCenter
                    font.bold: true

                    text: {
                        if (!backend.available) {
                            return "Driver unavailable"
                        }

                        return backend.enabled
                            ? "Charge limit on"
                            : "Charge limit off"
                    }
                }

                PlasmaComponents.Label {
                    Layout.fillWidth: true
                    horizontalAlignment: Text.AlignHCenter
                    wrapMode: Text.WordWrap

                    text: {
                        if (!backend.available) {
                            return "The acer-wmi-battery driver is not loaded or does not support this laptop."
                        }

                        return backend.enabled
                            ? "Charging stops at about 80% to help reduce battery wear."
                            : "Charging can continue to 100%."
                    }
                }
            }
        }
    }
}
