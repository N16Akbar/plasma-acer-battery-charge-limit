import QtQuick
import QtQuick.Layouts

import org.kde.kirigami as Kirigami
import org.kde.plasma.components as PlasmaComponents

import com.github.n16akbar.acerbatterycontrols

ColumnLayout {
    id: root

    required property BatteryControls backend
    property bool confirmationVisible: false

    PlasmaComponents.ItemDelegate {
        id: calibrationDelegate

        Layout.fillWidth: true

        enabled: {
            if (root.backend.calibrationEnabled) {
                return root.backend.canStopCalibration;
            }

            return root.backend.canStartCalibration;
        }
        hoverEnabled: true
        topPadding: Kirigami.Units.largeSpacing
        bottomPadding: Kirigami.Units.largeSpacing
        leftPadding: Kirigami.Units.largeSpacing
        rightPadding: Kirigami.Units.largeSpacing
        text: "Calibration"

        onClicked: {
            if (!root.backend.calibrationEnabled) {
                root.confirmationVisible = !root.confirmationVisible;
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
                    id: statusLabel

                    Layout.fillWidth: true
                    color: Kirigami.Theme.disabledTextColor
                    textFormat: Text.PlainText
                    wrapMode: Text.WordWrap

                    text: {
                        if (!root.backend.calibrationAvailable) {
                            return "Battery calibration unavailable.";
                        }

                        if (root.backend.calibrationEnabled) {
                            return "Click Stop after the full cycle finishes.";
                        }

                        if (!root.backend.linePowerOnline) {
                            return "Connect the power adapter to start.";
                        }

                        return "This feature is experimental.";
                    }
                }
            }

            Kirigami.Icon {
                Layout.preferredWidth: Kirigami.Units.iconSizes.smallMedium
                Layout.preferredHeight: Kirigami.Units.iconSizes.smallMedium

                visible: !root.backend.calibrationEnabled
                source: {
                    if (root.confirmationVisible) {
                        return "arrow-up";
                    }

                    return "arrow-down";
                }
            }

            PlasmaComponents.Button {
                visible: root.backend.calibrationEnabled
                text: "Stop"

                onClicked: {
                    root.confirmationVisible = false;
                    root.backend.setCalibrationEnabled(false);
                }
            }
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        Layout.leftMargin: Kirigami.Units.largeSpacing
        Layout.rightMargin: Kirigami.Units.largeSpacing
        Layout.topMargin: Kirigami.Units.smallSpacing
        Layout.bottomMargin: Kirigami.Units.largeSpacing

        visible: root.confirmationVisible && !root.backend.calibrationEnabled

        PlasmaComponents.Label {
            Layout.fillWidth: true
            text: "Turns off the 80% limit, charges to 100%, then discharges and recharges once. Takes a long time."
            textFormat: Text.PlainText
            wrapMode: Text.WordWrap
        }

        RowLayout {
            Layout.fillWidth: true

            Item {
                Layout.fillWidth: true
            }

            PlasmaComponents.Button {
                text: "Start"
                enabled: root.backend.canStartCalibration

                onClicked: {
                    root.confirmationVisible = false;
                    root.backend.setCalibrationEnabled(true);
                }
            }
        }
    }
}
