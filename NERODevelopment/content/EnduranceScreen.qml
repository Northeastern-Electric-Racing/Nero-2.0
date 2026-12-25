import QtQuick
import Main
import NERO

// The page slot 4 opens: speed in a ring that fills with power or regen and reads it out, and the lap timer and
// torque limit beside it, under the status bar
Rectangle {
    anchors.fill: parent
    color: Theme.background

    Connections {
        target: Buttons
        function onPressed(button) {
            EnduranceController.press(button);
        }
    }

    StatusBar {
        width: parent.width
    }

    // The ring left of centre, where the mock places it, as on Performance
    TwoWayGauge {
        x: 150
        y: 102
        share: EnduranceController.powerShare
        showsReadout: true

        // Speed's baseline where the mock's sits in the ring
        HeroValue {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.baseline: parent.top
            anchors.baselineOffset: 147
            value: EnduranceController.speed
            unit: "mph"
        }
    }

    // Right of the ring, where the mock places it; Enter starts it and then laps
    LapTimer {
        x: 506
        y: 134
        current: EnduranceController.currentTime
        last: EnduranceController.lastTime
        best: EnduranceController.fastestTime
    }
    // Under the lap timer, where the mock places it
    TorqueBar {
        x: 506
        y: 277
        value: EnduranceController.torqueLimit
    }
}
