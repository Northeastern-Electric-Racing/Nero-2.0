pragma ComponentBehavior: Bound

import QtQuick
import NERO

// A reading as its name and value over 16 slanted ticks that fill along a fixed scale, the tick holding its
// limit amber, and the value and filled ticks amber once past the limit
Column {
    id: bar

    required property string label
    required property real value
    // The value as shown, with its unit
    required property string text
    required property real from
    required property real to
    // None for a reading without one, such as a percent: no amber tick, and never past it
    property real limit: NaN
    // A voltage warns under its limit, a temperature over it
    property bool warnsBelow: false

    readonly property int tickCount: 16
    // A tick lights once the value covers it, and the limit's is the one it falls in
    readonly property int filledTicks: Math.floor(Math.max(0, Math.min((value - from) / (to - from), 1)) * tickCount)
    readonly property int limitTick: isNaN(limit) ? -1 : Math.floor((limit - from) / (to - from) * tickCount)
    readonly property bool pastLimit: warnsBelow ? value < limit : value > limit

    // A pixel under the mock's 8, since Qt's line box for the label is a pixel taller than Figma's
    spacing: 7

    Row {
        spacing: 8

        Text {
            text: bar.label
            color: Theme.dim
            font: Theme.labelLight
        }
        Text {
            text: bar.text
            color: bar.pastLimit ? Theme.warn : Theme.ink
            font: Theme.labelLight
        }
    }

    // Each tick leans 20° within the 9 px step the mock spaces them at
    Item {
        width: 144
        height: 16

        Repeater {
            model: bar.tickCount

            Rectangle {
                required property int index

                x: 3.15 + 9 * index
                y: 1.2
                width: 4
                height: 16
                rotation: 20
                antialiasing: true
                color: index === bar.limitTick || (bar.pastLimit && index < bar.filledTicks) ? Theme.warn : index < bar.filledTicks ? Theme.ink : Theme.track
            }
        }
    }
}
