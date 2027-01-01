import QtQuick
import Main
import NERO

// The page slot 4 opens: speed in a ring that fills with power or regen and reads it out, the lap timer and torque
// limit beside it, and the temperatures and LV as lamps along the bottom, under the status bar
Rectangle {
    id: endurance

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

    // Along the bottom edge as the mock spaces them, each amber past the limit its bar shows on Pit and Performance
    Row {
        x: 40
        y: 415
        spacing: 25

        Lamp {
            text: "Motor " + EnduranceController.motorTemp + "°"
            tone: EnduranceController.motorTemp > Limits.motorTemp ? Theme.warn : Theme.ok
        }
        Lamp {
            text: "Pack " + EnduranceController.packTemp + "°"
            tone: EnduranceController.packTemp > Limits.packTemp ? Theme.warn : Theme.ok
        }
        Lamp {
            text: "Controller " + EnduranceController.inverterTemp + "°"
            tone: EnduranceController.inverterTemp > Limits.controllerTemp ? Theme.warn : Theme.ok
        }
        Lamp {
            text: "LV " + EnduranceController.lowVoltage.toFixed(1) + " V"
            tone: EnduranceController.lowVoltage < Limits.lowVoltage ? Theme.warn : Theme.ok
        }
    }
}
