import QtQuick
import QtQuick.Layouts

import org.kde.kirigami as Kirigami
import org.kde.plasma.components as PlasmaComponents

import com.github.n16akbar.acerbatterycontrols

PlasmaComponents.ItemDelegate {
    id: root

    required property BatteryControls backend

    hoverEnabled: false
    topPadding: Kirigami.Units.largeSpacing
    bottomPadding: Kirigami.Units.largeSpacing
    leftPadding: Kirigami.Units.largeSpacing
    rightPadding: Kirigami.Units.largeSpacing

    text: {
        if (root.backend.chargeOnceActive) {
            return "Charging to 100% once";
        }

        return "Charge to 100% once";
    }

    contentItem: RowLayout {
        spacing: Kirigami.Units.largeSpacing

        Kirigami.Icon {
            source: {
                if (root.backend.chargeOnceActive) {
                    return "battery-100-charging-symbolic";
                }

                return "battery-100-symbolic";
            }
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

            PlasmaComponents.Label {
                id: statusLabel

                Layout.fillWidth: true
                color: Kirigami.Theme.disabledTextColor
                textFormat: Text.PlainText
                elide: Text.ElideRight

                text: {
                    if (root.backend.chargeOnceActive) {
                        if (root.backend.capacityAvailable) {
                            return root.backend.capacityPercent + "%";
                        }

                        return "Waiting for battery charge level...";
                    }

                    if (!root.backend.capacityAvailable) {
                        return "Battery charge level unavailable";
                    }

                    if (!root.backend.healthEnabled) {
                        return "Turn on the 80% charge limit first";
                    }

                    if (root.backend.calibrationEnabled) {
                        return "Unavailable while calibration is running";
                    }

                    return "Restores the 80% limit afterwards";
                }
            }
        }

        PlasmaComponents.Button {
            enabled: {
                if (root.backend.chargeOnceActive) {
                    return root.backend.canStopChargeOnce;
                }

                return root.backend.canStartChargeOnce;
            }

            text: {
                if (root.backend.chargeOnceActive) {
                    return "Stop";
                }

                return "Start";
            }


            onClicked: {
                if (root.backend.chargeOnceActive) {
                    root.backend.cancelChargeOnce();
                } else {
                    root.backend.startChargeOnce();
                }
            }
        }
    }
}
