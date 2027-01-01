import QtQuick
import QtQuick.Shapes
import NERO

// A ring open at the bottom showing a signed share of a limit from the tick at its top: clockwise in ink for a
// positive share and anticlockwise in green for a negative one. Its children sit inside the ring.
Item {
    id: gauge

    // -1 to 1
    property real share: 0
    // What the share means, read out under the ring's centre; none by default
    property string readout

    // The ring's 270° from bottom left over the top to bottom right, so its middle is the tick
    component Arc: ShapePath {
        strokeWidth: 14
        fillColor: "transparent"
        capStyle: ShapePath.FlatCap

        PathAngleArc {
            centerX: 130
            centerY: 130
            radiusX: 123
            radiusY: 123
            startAngle: 135
            sweepAngle: 270
        }
    }

    // Telemetry steps the share several times a second; splicing each change into the last keeps the fill moving smoothly
    Behavior on share {
        SmoothedAnimation {
            velocity: -1
            duration: Theme.quickDuration
        }
    }

    width: 260
    height: 260

    Shape {
        anchors.fill: parent
        preferredRendererType: Shape.CurveRenderer

        Arc {
            strokeColor: Theme.track
        }
        // The same arc trimmed to run from its middle to the share's end, so the fill needs no path of its own
        Arc {
            strokeColor: gauge.share < 0 ? Theme.regen : Theme.ink
            trim.start: Math.min(0.5, 0.5 + gauge.share / 2)
            trim.end: Math.max(0.5, 0.5 + gauge.share / 2)
        }
    }

    // The readout in the ring's opening, where the mock sets it
    Text {
        y: 222
        width: parent.width
        horizontalAlignment: Text.AlignHCenter
        text: gauge.readout
        color: Theme.ink
        font: Theme.bodyRegular
    }

    // The tick at the top the fill starts from
    Rectangle {
        x: 129
        y: -6
        width: 2
        height: 26
        color: Theme.ink
    }
}
