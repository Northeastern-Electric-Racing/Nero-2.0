pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Shapes
import NERO

// One wheel button and what it does here: its key cap, a word or the ◀ ▶ arrows, then the action
Row {
    id: hint

    // "ENTER", "ESC", or "arrows" for the ◀ ▶ pair
    required property string key
    required property string action
    // The key's colour and the action's, for a hint on a coloured strip
    property color ink: Theme.ink
    property color dim: Theme.dim

    spacing: 12

    Rectangle {
        anchors.verticalCenter: parent.verticalCenter
        width: (hint.key === "arrows" ? arrows.width : word.width) + 16
        height: Math.max(30, word.height)
        radius: Theme.chipRadius
        color: "transparent"
        border.width: 1.5
        border.color: hint.dim

        Text {
            id: word
            anchors.centerIn: parent
            visible: hint.key !== "arrows"
            text: hint.key
            color: hint.ink
            font: Theme.label
        }

        // The mock's two triangles, from its SVG paths
        Row {
            id: arrows
            anchors.centerIn: parent
            visible: hint.key === "arrows"
            spacing: 4

            Repeater {
                model: ["M1 7L8.5 1.80385V12.1962L1 7Z", "M11 7L3.5 12.1962L3.5 1.80385L11 7Z"]

                Shape {
                    id: arrow
                    required property string modelData
                    width: 12
                    height: 14
                    preferredRendererType: Shape.CurveRenderer

                    ShapePath {
                        fillColor: hint.ink
                        strokeColor: "transparent"
                        PathSvg {
                            path: arrow.modelData
                        }
                    }
                }
            }
        }
    }

    Text {
        anchors.verticalCenter: parent.verticalCenter
        text: hint.action
        color: hint.dim
        font: Theme.labelLight
    }
}
