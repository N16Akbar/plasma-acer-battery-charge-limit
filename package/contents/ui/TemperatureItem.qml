import QtQuick
import QtQuick.Layouts

import org.kde.kirigami as Kirigami
import org.kde.plasma.components as PlasmaComponents

import com.github.n16akbar.acerbatterycontrols

PlasmaComponents.ItemDelegate {
    id: root

    required property BatteryControls backend

    hoverEnabled: false
    focusPolicy: Qt.NoFocus
    topPadding: Kirigami.Units.largeSpacing
    bottomPadding: Kirigami.Units.largeSpacing
    leftPadding: Kirigami.Units.largeSpacing
    rightPadding: Kirigami.Units.largeSpacing

    text: "Temperature"

    readonly property string heatIcon: "temperature-normal"

    contentItem: RowLayout {
        spacing: Kirigami.Units.largeSpacing

        Kirigami.Icon {
            source: root.heatIcon
            Layout.preferredWidth: Kirigami.Units.iconSizes.smallMedium
            Layout.preferredHeight: Kirigami.Units.iconSizes.smallMedium
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: Kirigami.Units.smallSpacing

            PlasmaComponents.Label {
                Layout.fillWidth: true
                text: root.text
                textFormat: Text.PlainText
                elide: Text.ElideRight
            }
        }

        PlasmaComponents.Label {
            id: valueLabel

            text: {
                if (root.backend.temperatureAvailable) {
                    return root.backend.temperatureCelsius.toFixed(1) + " °C";
                }

                return "Unavailable";
            }
            // color: Kirigami.Theme.neutralTextColor
            font.pointSize: Kirigami.Theme.defaultFont.pointSize
            textFormat: Text.PlainText
        }
    }
}
