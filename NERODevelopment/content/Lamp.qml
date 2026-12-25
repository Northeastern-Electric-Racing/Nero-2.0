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
    }

    Text {
        anchors.verticalCenter: parent.verticalCenter
        text: lamp.text
        color: Theme.ink
        font: Theme.body
    }
}
