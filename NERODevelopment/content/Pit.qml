import QtQuick
import Main
import NERO

// The page slots 1 and 2 open: speed in a ring that fills with power or regen, the direction, and the
// temperatures and LV against their limits, under the status bar
Rectangle {
    id: pit

    readonly property bool reverse: !HomeController.direction

    anchors.fill: parent
    color: Theme.background

    Connections {
        target: Buttons
        function onPressed(button) {
            HomeController.press(button);
        }
    }

    StatusBar {
        width: parent.width
    }

    // The ring left of centre, where the mock places it
    TwoWayGauge {
        x: 150
        y: 134
        share: HomeController.powerShare

        // Speed's baseline where the mock's sits in the ring
        HeroValue {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.baseline: parent.top
            anchors.baselineOffset: 155
            value: HomeController.speed
            unit: "mph"
        }
    }

    // Right of the ring, where the mock places it
    Column {
        x: 506
        y: 122
        spacing: 19

        // The gear the VCU is in lit, reverse in amber as a caution
        Row {
            spacing: 28

            Text {
                text: "R"
                color: pit.reverse ? Theme.warn : Theme.dim
                font: Theme.valueRegular
            }
            Text {
                text: "D"
                color: pit.reverse ? Theme.dim : Theme.ink
                font: Theme.valueRegular
            }
        }

        // Nero picks these scales and limits, since the car publishes none
        TickBar {
            label: "Motor"
            value: HomeController.motorTemp
            text: Math.round(value) + "°"
            from: 0
            to: 120
            limit: 90
        }
        TickBar {
            label: "Pack"
            value: HomeController.packTemp
            text: Math.round(value) + "°"
            from: 0
            to: 80
            limit: 60
        }
        TickBar {
            label: "LV"
            value: HomeController.lowVoltage
            text: value.toFixed(1) + " V"
            from: 18
            to: 28
            limit: 21.5
            warnsBelow: true
        }
    }
}
