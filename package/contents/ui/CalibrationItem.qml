import QtQuick
import QtQuick.Layouts

import org.kde.kirigami as Kirigami
import org.kde.plasma.components as PlasmaComponents

PlasmaComponents.ItemDelegate {
    id: root

    required property QtObject backend

    hoverEnabled: false
    text: "Battery Calibration"
    topPadding: Kirigami.Units.largeSpacing
    bottomPadding: Kirigami.Units.largeSpacing
    leftPadding: Kirigami.Units.largeSpacing
    rightPadding: Kirigami.Units.largeSpacing
    Accessible.description: statusLabel.text

    contentItem: ColumnLayout {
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
                if (!root.backend.calibrationAvailable) {
                    return "Driver status unavailable"
                }

                if (root.backend.calibrationEnabled) {
                    return "Calibration is active and managed from a terminal"
                }

                return "Manage calibration from a terminal"
            }
            color: Kirigami.Theme.disabledTextColor
            textFormat: Text.PlainText
            elide: Text.ElideRight
        }
    }
}
