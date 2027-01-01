import QtQuick
import QtQuick.Shapes
import Main
import NERO

// A ring open at the bottom showing a signed share of a limit from the tick at its top: clockwise in ink for a
// positive share and anticlockwise in green for a negative one. Its children sit inside the ring.
Item {
    id: gauge

    // -1 to 1, and not a number until the car has sent the current and its limit
    property real share: NaN
    readonly property bool known: share === share
    // Where the ring fills to: the share, or the empty ring's 0 while it isn't known
    property real fill: known ? share : 0
    // Whether to read the share out under the ring's centre, as Power or Regen and its percent
    property bool showsReadout: false
    // The share as the ring shows it, in the readout's whole percent, whose sign picks its word, so the number moves
    // with the fill and current jittering around 0 reads Power 0 %
    readonly property int percent: Math.round(fill * 100)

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
    Behavior on fill {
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
            strokeColor: gauge.fill < 0 ? Theme.regen : Theme.ink
            trim.start: Math.min(0.5, 0.5 + gauge.fill / 2)
            trim.end: Math.max(0.5, 0.5 + gauge.fill / 2)
        }
    }

    // The readout in the ring's opening, where the mock sets it
    Text {
        visible: gauge.showsReadout
        y: 222
        width: parent.width
        horizontalAlignment: Text.AlignHCenter
        text: gauge.known ? (gauge.percent < 0 ? "Regen " : "Power ") + Math.abs(gauge.percent) + " %" : Car.text(gauge.share)
        color: gauge.known ? Theme.ink : Theme.dim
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
