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

    BatteryHealth {
        id: backend
    }

    Plasmoid.icon: "battery"

    toolTipMainText: "Battery Charge Limit"

    toolTipSubText: {
        if (backend.busy) {
            return "Changing the charge limit"
        }

        if (!backend.available) {
            return "The acer-wmi-battery driver is unavailable"
        }

        if (backend.errorMessage.length > 0) {
            return backend.errorMessage
        }

        return backend.enabled
            ? "Charging stops at about 80%"
            : "Charging can continue to 100%"
    }

    onExpandedChanged: {
        if (expanded) {
            backend.refresh()
        }
    }

    fullRepresentation: PlasmaExtras.Representation {
        collapseMarginsHint: true

        implicitWidth: Kirigami.Units.gridUnit * 24
        implicitHeight: Kirigami.Units.gridUnit * 24

        header: PlasmaExtras.PlasmoidHeading {
            leftPadding: mirrored
                ? 0
                : Kirigami.Units.smallSpacing
            rightPadding: mirrored
                ? Kirigami.Units.smallSpacing
                : 0

            contentItem: RowLayout {
                spacing: Kirigami.Units.smallSpacing

                PlasmaComponents.Switch {
                    text: "Stop charging at 80%"
                    icon.name: "battery"
                    checked: backend.enabled
                    enabled: backend.available && !backend.busy
                    focus: root.expanded

                    onToggled: {
                        const requestedValue = checked
                        root.expanded = false
                        Qt.callLater(() => backend.setEnabled(requestedValue))
                    }
                }

                Item {
                    Layout.fillWidth: true
                }
            }
        }

        PlasmaExtras.PlaceholderMessage {
            anchors.centerIn: parent

            width: Math.min(
                parent.width - Kirigami.Units.gridUnit * 2,
                Kirigami.Units.gridUnit * 16
            )

            iconName: backend.errorMessage.length > 0
                ? "dialog-error"
                : "battery"

            text: {
                if (backend.busy) {
                    return "Changing charge limit"
                }

                if (backend.errorMessage.length > 0) {
                    return "Charge limit was not changed"
                }

                if (!backend.available) {
                    return "Driver unavailable"
                }

                return backend.enabled
                    ? "Charge limit on"
                    : "Charge limit off"
            }

            explanation: {
                if (backend.busy) {
                    return "Complete the administrator authentication request"
                }

                if (backend.errorMessage.length > 0) {
                    return backend.errorMessage
                }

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
