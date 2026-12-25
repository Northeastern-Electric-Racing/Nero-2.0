import QtQuick
import Main
import NERO

// The page slots 1 and 2 open: speed in a ring that fills with power or regen, under the status bar
Rectangle {
    id: pit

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
}
