import QtQuick
import NERO

// An on/off state as a coloured dot before its name, like the status bar's TS
Row {
    id: lamp

    required property string text
    property color tone: Theme.ok

    spacing: 10

    Rectangle {
        anchors.verticalCenter: parent.verticalCenter
        width: 18
        height: 18
        radius: width / 2
        color: lamp.tone

        // Eases between on and off, so a lamp changing catches the eye without blinking
        Behavior on color {
            ColorAnimation {
                duration: Theme.quickDuration
            }
        }
    }

    Text {
        anchors.verticalCenter: parent.verticalCenter
        text: lamp.text
        color: Theme.ink
        font: Theme.body
    }
}
