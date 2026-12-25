import QtQuick
import Main
import NERO

// The page slot 3 opens: speed in a ring that fills with power or regen and reads it out, and the temperatures
// and torque limit, under the status bar with a TC lamp
Rectangle {
    id: performance

    readonly property real share: SpeedController.powerShare
    // The share as the readout's whole percent, whose sign picks its word, so current jittering around 0 reads Power 0 %
    readonly property int percent: Math.round(share * 100)

    anchors.fill: parent
    color: Theme.background

    Connections {
        target: Buttons
        function onPressed(button) {
            SpeedController.press(button);
        }
    }

    StatusBar {
        width: parent.width

        Lamp {
            text: "TC"
            tone: SpeedController.tractionControl ? Theme.ok : Theme.dim
        }
    }

    // The ring left of centre, where the mock places it
    TwoWayGauge {
        x: 150
        y: 102
        share: performance.share
        readout: (performance.percent < 0 ? "Regen " : "Power ") + Math.abs(performance.percent) + " %"

        // Speed's baseline where the mock's sits in the ring
        HeroValue {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.baseline: parent.top
            anchors.baselineOffset: 147
            value: SpeedController.currentSpeed
            unit: "mph"
        }
    }

    // Right of the ring, where the mock places it
    Column {
        x: 506
        y: 98
        spacing: 19

        PackTempBar {
            value: SpeedController.packTemp
        }
        MotorTempBar {
            value: SpeedController.motorTemp
        }
        // Nero picks this scale and limit, since the car publishes none
        TickBar {
            label: "Controller"
            value: SpeedController.inverterTemp
            text: Math.round(value) + "°"
            from: 0
            to: 90
            limit: 70
        }
        TickBar {
            label: "Torque"
            value: SpeedController.torqueLimit
            text: value + " %"
            from: 0
            to: 100
        }
    }
}
