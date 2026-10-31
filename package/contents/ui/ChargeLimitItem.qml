import QtQuick
import QtQuick.Layouts

import org.kde.kirigami as Kirigami
import org.kde.plasma.components as PlasmaComponents

PlasmaComponents.ItemDelegate {
    id: root

    required property QtObject backend

    signal changeRequested(bool enabled)

    hoverEnabled: false
    text: "Battery Charge Limit"
    topPadding: Kirigami.Units.largeSpacing
    bottomPadding: Kirigami.Units.largeSpacing
    leftPadding: Kirigami.Units.largeSpacing
    rightPadding: Kirigami.Units.largeSpacing
    Accessible.description: statusLabel.text

    contentItem: RowLayout {
        spacing: Kirigami.Units.gridUnit

        ColumnLayout {
            Layout.fillWidth: true
            spacing: Kirigami.Units.smallSpacing

            PlasmaComponents.Label {
                Layout.fillWidth: true
                text: root.text
                textFormat: Text.PlainText
                elide: Text.ElideRight
            }

            PlasmaComponents.Label {
                id: statusLabel

                Layout.fillWidth: true
                text: {
                    if (!root.backend.healthAvailable) {
                        return "Battery charge limit unavailable"
                    }

                    if (root.backend.calibrationEnabled) {
                        return "Charge limit unavailable during calibration"
                    }

                    return root.backend.healthEnabled
                        ? "Charging stops at 80%"
                        : "Charging can continue to 100%"
                }
                color: Kirigami.Theme.disabledTextColor
                textFormat: Text.PlainText
                elide: Text.ElideRight
            }
        }

        PlasmaComponents.Switch {
            checked: root.backend.healthEnabled
            enabled: root.backend.healthAvailable && !root.backend.busy && !root.backend.calibrationEnabled
            Accessible.name: "Limit battery charging to 80%"
            Accessible.description: "Reduce battery cell stress and delay degradation"

            onClicked: {
                root.changeRequested(checked)
            }
        }
    }
}
