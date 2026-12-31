import QtQuick
import Main
import NERO

// The page slot 4 opens: speed in a ring that fills with power or regen and reads it out, the lap timer and torque
// limit beside it, and the temperatures and LV as lamps along the bottom, under the status bar
Rectangle {
    id: endurance

    // A lamp's colour at each Car.Level: missing, fine and past its limit
    readonly property list<color> tones: [Theme.dim, Theme.ok, Theme.warn]

    anchors.fill: parent
    color: Theme.background

    Connections {
        target: Buttons
        // Off while something covers the page, such as the Faults popup
        enabled: endurance.enabled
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
        share: Car.powerShare
        showsReadout: true

        // Speed's baseline where the mock's sits in the ring
        HeroValue {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.baseline: parent.top
            anchors.baselineOffset: 147
            value: Car.text(Car.speed)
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
    }

    // Along the bottom edge as the mock spaces them, each amber while its reading warns, as its bar is on Pit and Performance, and dim until it's heard
    Row {
        x: 40
        y: 415
        spacing: 25

        Lamp {
            text: "Motor " + Car.text(Car.motorTemp, "°")
            tone: endurance.tones[Car.motorTempLevel]
        }
        Lamp {
            text: "Pack " + Car.text(Car.packTemp, "°")
            tone: endurance.tones[Car.packTempLevel]
        }
        Lamp {
            text: "Controller " + Car.text(Car.inverterTemp, "°")
            tone: endurance.tones[Car.inverterTempLevel]
        }
        Lamp {
            text: "LV " + Car.text(Car.lowVoltage, " V", 1)
            tone: endurance.tones[Car.lowVoltageLevel]
        }
    }
}
