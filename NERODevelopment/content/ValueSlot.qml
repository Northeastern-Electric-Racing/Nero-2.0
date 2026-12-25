import QtQuick
import NERO

// A reference value as its label, value and unit along one baseline, which their one size keeps them on
Row {
    id: slot

    required property string label
    required property string value
    required property string unit

    spacing: 8

    Text {
        text: slot.label
        color: Theme.dim
        font: Theme.labelSpaced
    }
    Row {
        spacing: 4

        Text {
            text: slot.value
            color: Theme.ink
            font: Theme.labelLight
        }
        Text {
            text: slot.unit
            color: Theme.dim
            font: Theme.labelLight
        }
    }
}
