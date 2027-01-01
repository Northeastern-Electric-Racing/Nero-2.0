import QtQuick
import Main
import NERO

// A reference value as its label, value and unit along one baseline, which their one size keeps them on
Row {
    id: slot

    required property string label
    // A reading, dim and "– –" while it's NaN, not heard
    required property real value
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
            text: Car.text(slot.value)
            color: slot.value === slot.value ? Theme.ink : Theme.dim
            font: Theme.labelLight
        }
        Text {
            text: slot.unit
            color: Theme.dim
            font: Theme.labelLight
        }
    }
}
