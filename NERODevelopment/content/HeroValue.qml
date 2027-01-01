import QtQuick
import Main
import NERO

// A page's headline number large over its unit. It's placed by its number's baseline, since Qt's line boxes are
// taller than the mock's 100% ones
Item {
    id: hero

    // A reading, dim and "– –" while it's NaN, not heard
    required property real value
    required property string unit

    implicitWidth: Math.max(number.implicitWidth, unitText.implicitWidth)
    implicitHeight: unitText.y + unitText.height
    baselineOffset: number.baselineOffset

    Text {
        id: number
        anchors.horizontalCenter: parent.horizontalCenter
        text: Car.text(hero.value)
        color: hero.value === hero.value ? Theme.ink : Theme.dim
        font: Theme.hero
    }
    // The mock's line heights and 4 px gap put the unit's baseline 42 px under the number's
    Text {
        id: unitText
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.baseline: number.baseline
        anchors.baselineOffset: 42
        text: hero.unit
        color: Theme.dim
        font: Theme.unit
    }
}
