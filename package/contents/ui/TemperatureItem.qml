import QtQuick
import QtQuick.Layouts

import org.kde.kirigami as Kirigami
import org.kde.plasma.components as PlasmaComponents

PlasmaComponents.ItemDelegate {
    id: root

    required property QtObject backend

    hoverEnabled: false
    text: "Battery Temperature"
    topPadding: Kirigami.Units.largeSpacing
    bottomPadding: Kirigami.Units.largeSpacing
    leftPadding: Kirigami.Units.largeSpacing
    rightPadding: Kirigami.Units.largeSpacing
    Accessible.description: valueLabel.text

    contentItem: RowLayout {
        spacing: Kirigami.Units.gridUnit

        PlasmaComponents.Label {
            Layout.fillWidth: true
            text: root.text
            textFormat: Text.PlainText
            elide: Text.ElideRight
        }

        PlasmaComponents.Label {
            id: valueLabel

            text: root.backend.temperatureAvailable
                ? root.backend.temperatureCelsius.toFixed(1) + " °C"
                : "Temperature unavailable"
            color: Kirigami.Theme.disabledTextColor
            textFormat: Text.PlainText
        }
    }
}
