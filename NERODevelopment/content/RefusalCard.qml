import QtQuick
import NERO

// Says the VCU refused a state change: what was refused, what to do, and the key that closes it
Rectangle {
    id: card

    required property string title
    required property string action

    width: 620
    height: content.height + 48
    radius: 16
    color: Theme.surface
    border.width: 2
    border.color: Theme.crit

    Column {
        id: content
        x: 28
        y: 24
        width: parent.width - 56
        spacing: 8

        Row {
            spacing: 12

            Rectangle {
                anchors.verticalCenter: parent.verticalCenter
                width: 18
                height: 18
                radius: width / 2
                color: Theme.crit
            }
            Text {
                text: card.title
                color: Theme.ink
                font: Theme.title
            }
        }

        Text {
            width: parent.width
            wrapMode: Text.WordWrap
            text: card.action
            color: Theme.ink
            font: Theme.titleLight
        }

        // The mock sets the hint 8 px further down than the lines above it
        Item {
            width: closeHint.width
            height: closeHint.height + 8

            KeyHint {
                id: closeHint
                y: 8
                key: "ESC"
                action: "Close"
            }
        }
    }
}
