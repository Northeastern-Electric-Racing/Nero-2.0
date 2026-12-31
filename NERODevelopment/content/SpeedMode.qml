import QtQuick
import Main
import NERO

// The page slot 3 opens: speed in a ring that fills with power or regen and reads it out, the temperatures and
// torque limit, and the run's reference values along the bottom, under the status bar with a TC lamp
Rectangle {
    anchors.fill: parent
    color: Theme.background

    StatusBar {
        width: parent.width

        Lamp {
            text: "TC"
            tone: Car.tractionControl ? Theme.ok : Theme.dim
        }
    }

    // The ring left of centre, where the mock places it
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

    // Right of the ring, where the mock places it
    Column {
        x: 506
        y: 98
        spacing: 19

        PackTempBar {
            value: Car.packTemp
        }
        MotorTempBar {
            value: Car.motorTemp
        }
        // Nero picks this scale and limit, since the car publishes none
        TickBar {
            label: "Controller"
            value: Car.inverterTemp
            text: Car.text(value, "°")
            from: 0
            to: 90
            limit: Limits.controllerTemp
        }
        TorqueBar {
            value: Car.torqueLimit
        }
    }

    // The run's reference values, centred along the bottom edge
    Row {
        anchors.horizontalCenter: parent.horizontalCenter
        y: 416
        spacing: 36

        ValueSlot {
            label: "Top"
            value: Car.text(Car.topSpeed)
            unit: "mph"
        }
        ValueSlot {
            label: "Max"
            value: Car.text(Car.maxDraw)
            unit: "A"
        }
        ValueSlot {
            label: "Regen limit"
            value: Car.text(Car.regenLimit)
            unit: "A"
        }
        ValueSlot {
            label: "DCL"
            value: Car.text(Car.dischargeLimit)
            unit: "A"
        }
    }
}
