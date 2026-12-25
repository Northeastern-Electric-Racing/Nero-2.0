pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Shapes
import Main
import NERO

// The page slot 5 opens: the games as a row of icon tiles that Left and Right choose between, the chosen one's name
// and best score under them, and Enter playing it over the page, under a status bar titled Games
Rectangle {
    id: page

    // In the mock's order, each with the page that plays it, its best score (Doom keeps none), and its 56 px icon as
    // the mock's SVG path, holes wound the other way, so the icon is drawn in ink and follows the theme. The best is
    // read through a function, so only the line showing it rebinds when a game ends
    readonly property var games: [
        {
            name: "Flappy Bird",
            page: "FlappyBird.qml",
            best: () => FlappyBirdController.bestScore,
            icon: "M4.7 29.2A18.7 17.5 0 1 1 42 29.2A18.7 17.5 0 1 1 4.7 29.2ZM40.1 23.3H48.5A2.8 2.8 0 0 1 51.3 26.1V29.9A2.8 2.8 0 0 1 48.5 32.7H40.1A2.8 2.8 0 0 1 37.3 29.9V26.1A2.8 2.8 0 0 1 40.1 23.3ZM28 22.2A3.5 3.5 0 1 0 35 22.2A3.5 3.5 0 1 0 28 22.2ZM9.3 33.8A9.3 5.8 0 1 0 28 33.8A9.3 5.8 0 1 0 9.3 33.8Z"
        },
        {
            name: "Snake",
            page: "Snake.qml",
            best: () => SnakeController.bestScore,
            icon: "M6.1 37.3H11.7A1.4 1.4 0 0 1 13.1 38.7V44.3A1.4 1.4 0 0 1 11.7 45.7H6.1A1.4 1.4 0 0 1 4.7 44.3V38.7A1.4 1.4 0 0 1 6.1 37.3ZM15.4 37.3H21A1.4 1.4 0 0 1 22.4 38.7V44.3A1.4 1.4 0 0 1 21 45.7H15.4A1.4 1.4 0 0 1 14 44.3V38.7A1.4 1.4 0 0 1 15.4 37.3ZM24.7 37.3H30.3A1.4 1.4 0 0 1 31.7 38.7V44.3A1.4 1.4 0 0 1 30.3 45.7H24.7A1.4 1.4 0 0 1 23.3 44.3V38.7A1.4 1.4 0 0 1 24.7 37.3ZM24.7 28H30.3A1.4 1.4 0 0 1 31.7 29.4V35A1.4 1.4 0 0 1 30.3 36.4H24.7A1.4 1.4 0 0 1 23.3 35V29.4A1.4 1.4 0 0 1 24.7 28ZM24.7 18.7H30.3A1.4 1.4 0 0 1 31.7 20.1V25.7A1.4 1.4 0 0 1 30.3 27.1H24.7A1.4 1.4 0 0 1 23.3 25.7V20.1A1.4 1.4 0 0 1 24.7 18.7ZM34.1 18.7H39.7A1.4 1.4 0 0 1 41.1 20.1V25.7A1.4 1.4 0 0 1 39.7 27.1H34.1A1.4 1.4 0 0 1 32.7 25.7V20.1A1.4 1.4 0 0 1 34.1 18.7ZM44.5 18.7H47.9A2.5 2.5 0 0 1 50.4 21.2V24.5A2.5 2.5 0 0 1 47.9 27.1H44.5A2.5 2.5 0 0 1 42 24.5V21.2A2.5 2.5 0 0 1 44.5 18.7Z"
        },
        {
            name: "2048",
            page: "Game2048.qml",
            best: () => Game2048Controller.bestScore,
            icon: "M7.5 4.7H22.9A2.8 2.8 0 0 1 25.7 7.5V22.9A2.8 2.8 0 0 1 22.9 25.7H7.5A2.8 2.8 0 0 1 4.7 22.9V7.5A2.8 2.8 0 0 1 7.5 4.7ZM33.1 4.7H48.5A2.8 2.8 0 0 1 51.3 7.5V22.9A2.8 2.8 0 0 1 48.5 25.7H33.1A2.8 2.8 0 0 1 30.3 22.9V7.5A2.8 2.8 0 0 1 33.1 4.7ZM7.5 30.3H22.9A2.8 2.8 0 0 1 25.7 33.1V48.5A2.8 2.8 0 0 1 22.9 51.3H7.5A2.8 2.8 0 0 1 4.7 48.5V33.1A2.8 2.8 0 0 1 7.5 30.3ZM33.1 30.3H48.5A2.8 2.8 0 0 1 51.3 33.1V48.5A2.8 2.8 0 0 1 48.5 51.3H33.1A2.8 2.8 0 0 1 30.3 48.5V33.1A2.8 2.8 0 0 1 33.1 30.3Z"
        },
        {
            name: "Doom",
            page: "DoomView.qml",
            icon: "M49 28C49 39.6 39.6 49 28 49C16.4 49 7 39.6 7 28C7 16.4 16.4 7 28 7C39.6 7 49 16.4 49 28ZM11.6 28C11.6 37 19 44.4 28 44.4C37 44.4 44.4 37 44.4 28C44.4 19 37 11.6 28 11.6C19 11.6 11.6 19 11.6 28ZM23.3 28A4.7 4.7 0 1 1 32.7 28A4.7 4.7 0 1 1 23.3 28ZM25.7 0H30.3V11.7H25.7ZM25.7 44.3H30.3V56H25.7ZM0 25.7H11.7V30.3H0ZM44.3 25.7H56V30.3H44.3Z"
        }
    ]
    property int selected: 0
    readonly property var game: games[selected]
    // The page of the game being played, empty while choosing
    property string playing: ""

    anchors.fill: parent
    color: Theme.background

    // Left and Right choose, wrapping at both ends as the home menu does, and Enter plays; a game being played takes
    // the buttons, as does the Faults popup while it covers the page, and Esc leaves it and the page for the home
    // menu, as the VCU goes home
    Connections {
        target: Buttons
        enabled: page.enabled && page.playing === ""
        function onPressed(button) {
            if (button === Buttons.Left || button === Buttons.Right)
                page.selected = (page.selected + (button === Buttons.Right ? 1 : page.games.length - 1)) % page.games.length;
            else if (button === Buttons.Enter)
                page.playing = page.game.page;
        }
    }

    // Hidden under a game, which needn't paint every pixel
    Item {
        anchors.fill: parent
        visible: page.playing === ""

        StatusBar {
            width: parent.width
            title: "Games"
        }

        Text {
            x: 560
            y: 60
            width: 200
            horizontalAlignment: Text.AlignRight
            text: (page.selected + 1) + " / " + page.games.length
            color: Theme.dim
            font: Theme.labelLight
        }

        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            y: 104
            spacing: 48

            Repeater {
                model: page.games

                // A game's icon on a tile, outlined in ink while chosen
                Rectangle {
                    id: tile

                    required property var modelData
                    required property int index

                    width: 112
                    height: 112
                    radius: Theme.tileRadius
                    color: Theme.background
                    border.width: index === page.selected ? Theme.tileOutline : 0
                    border.color: Theme.ink

                    // The outline thins off the old tile as it thickens on the new, so the choice moves rather than jumps
                    Behavior on border.width {
                        NumberAnimation {
                            duration: Theme.quickDuration
                        }
                    }

                    Shape {
                        anchors.centerIn: parent
                        width: 56
                        height: 56
                        preferredRendererType: Shape.CurveRenderer

                        ShapePath {
                            fillColor: Theme.ink
                            strokeColor: "transparent"
                            fillRule: ShapePath.WindingFill
                            PathSvg {
                                path: tile.modelData.icon
                            }
                        }
                    }
                }
            }
        }

        Text {
            x: 160
            y: 236
            width: 480
            horizontalAlignment: Text.AlignHCenter
            text: page.game.name
            color: Theme.ink
            font: Theme.value
        }
        // The mock's "– –" until a best is kept
        Text {
            x: 160
            y: 314
            width: 480
            horizontalAlignment: Text.AlignHCenter
            visible: page.game.best !== undefined
            text: "Best " + (page.game.best?.() || "– –")
            color: Theme.dim
            font: Theme.labelLight
        }

        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            y: 416
            spacing: 36

            KeyHint {
                key: "arrows"
                action: "Choose"
            }
            KeyHint {
                key: "ENTER"
                action: "Play"
            }
            KeyHint {
                key: "ESC"
                action: "Back"
            }
        }
    }

    // The game being played, over the page until Esc sends the VCU home, which unloads Games and the game with it.
    // Its file name resolves beside this file, in the content module
    Loader {
        anchors.fill: parent
        source: page.playing
    }
}
