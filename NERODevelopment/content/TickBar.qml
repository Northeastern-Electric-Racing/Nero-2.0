pragma ComponentBehavior: Bound

import QtQuick
import Main
import NERO

// A reading as its name and value over 16 slanted ticks that fill along a fixed scale, the tick holding its
// limit amber, the value and filled ticks amber while it warns, and the value dim until it's heard
Column {
    id: bar

    required property string label
    // NaN until it's heard
    required property real value
    // What follows the value as shown, and the decimals it shows
    property string unit
    property int decimals: 0
    required property real from
    required property real to
    // None for a reading without one, such as a percent: no amber tick
    property real limit: NaN
    // A Car.Level: where the reading stands against its limit. One without a limit is only missing or fine
    property int level: value === value ? Car.Ok : Car.Missing

    readonly property int tickCount: 16
    // A tick lights once the value covers it, and the limit's is the one it falls in
    readonly property int filledTicks: Math.floor(Math.max(0, Math.min((value - from) / (to - from), 1)) * tickCount)
    readonly property int limitTick: isNaN(limit) ? -1 : Math.floor((limit - from) / (to - from) * tickCount)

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
            text: Car.text(bar.value, bar.unit, bar.decimals)
            color: [Theme.dim, Theme.ink, Theme.warn][bar.level]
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
                color: index === bar.limitTick || (bar.level === Car.Warn && index < bar.filledTicks) ? Theme.warn : index < bar.filledTicks ? Theme.ink : Theme.track
            }
        }
    }
}
