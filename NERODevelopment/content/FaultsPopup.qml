pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Shapes
import Main
import NERO

// The active faults over whatever is open, short names on the left, critical first and newest first, and the chosen
// one's severity, board, age, advice and topic on the right. A new critical fault opens it at that fault, and until
// the VCU has a button for it, so does Right on a drive page, at the first
Item {
    id: popup

    readonly property list<fault> faults: HeaderController.faults
    // True on a drive page, which has no use of its own for Right
    property bool opensOnRight
    // The chosen fault, kept by topic so one arriving or clearing above it doesn't move the choice
    property string chosenTopic
    readonly property int chosen: Math.max(0, faults.findIndex(fault => fault.topic === chosenTopic))
    readonly property var current: faults[chosen] ?? null
    // Date.now() as of the last whole second, to age the faults by
    property double now: Date.now()
    // Rows sit 51 px tall and 8 apart, five to the list's height
    readonly property int rowPitch: 59
    readonly property int rowsShown: 5

    function show(topic: string): void {
        chosenTopic = topic;
        now = Date.now();
        if (visible)
            return;
        // The body fades and grows in under a status bar that replaces the page's at once, as the refusal card does
        // under the menu's
        visible = true;
        entrance.restart();
    }

    // How long ago a fault went active, as m:ss, to the nearest second: a tick can land a millisecond early, and
    // rounding down would then show a second less
    function age(since: double): string {
        const seconds = Math.max(0, Math.round((now - since) / 1000));
        return `${Math.floor(seconds / 60)}:${String(seconds % 60).padStart(2, "0")}`;
    }

    visible: false
    // Nothing left to show closes it, so a fault arriving later doesn't reopen it unasked. A chosen fault that clears
    // hands the choice to the first, which the list then shows, so a later arrival doesn't move it
    onFaultsChanged: {
        if (faults.length === 0)
            visible = false;
        else if (!faults.some(fault => fault.topic === chosenTopic))
            chosenTopic = faults[0].topic;
    }

    Connections {
        target: HeaderController
        function onCriticalFaultRaised(topic) {
            popup.show(topic);
        }
    }

    // Left and Right move through the faults, wrapping as everywhere else, and Esc closes it
    Connections {
        target: Buttons
        function onPressed(button) {
            if (!popup.visible) {
                if (button === Buttons.Right && popup.opensOnRight && popup.faults.length > 0)
                    popup.show(popup.faults[0].topic);
                return;
            }
            const step = {
                [Buttons.Left]: -1,
                [Buttons.Right]: 1
            }[button];
            if (step !== undefined)
                popup.chosenTopic = popup.faults[(popup.chosen + step + popup.faults.length) % popup.faults.length].topic;
            else if (button === Buttons.Esc)
                popup.visible = false;
        }
    }

    ParallelAnimation {
        id: entrance

        NumberAnimation {
            target: body
            property: "opacity"
            from: 0
            to: 1
            duration: Theme.enterDuration
            easing.type: Theme.enterEasing
        }
        NumberAnimation {
            target: body
            property: "scale"
            from: Theme.enterScale
            to: 1
            duration: Theme.enterDuration
            easing.type: Theme.enterEasing
        }
    }

    Timer {
        interval: 1000
        repeat: true
        running: popup.visible
        onTriggered: popup.now = Date.now()
    }

    // A line of the chosen fault's detail, wrapping in its column, each line Inter's normal 121% of its text size as
    // the mock's, a pixel under Qt's. Its height counts the last line at that too, which Qt leaves at its own
    component Detail: Text {
        width: 340
        height: lineCount * lineHeight
        wrapMode: Text.WordWrap
        lineHeightMode: Text.FixedHeight
        lineHeight: Math.round(font.pixelSize * 1.21)
    }

    // A fault's severity at a glance: a red dot for critical, an amber triangle for a warning, as the mock's
    component Marker: Item {
        id: marker

        required property bool critical

        width: 22
        height: 22

        Rectangle {
            visible: marker.critical
            x: 2
            y: 2
            width: 18
            height: 18
            radius: 9
            color: Theme.crit
        }
        Shape {
            visible: !marker.critical
            anchors.fill: parent
            preferredRendererType: Shape.CurveRenderer

            ShapePath {
                fillColor: Theme.warn
                strokeColor: "transparent"
                PathSvg {
                    path: "M11 1.5L20.5263 15.75H1.47372L11 1.5Z"
                }
            }
        }
    }

    // Everything under the status bar, on the background that hides the page
    Rectangle {
        id: body

        anchors.fill: parent
        color: Theme.background

        Text {
            x: 40
            y: 60
            text: `${popup.chosen + 1} / ${popup.faults.length}`
            color: Theme.dim
            font: Theme.labelLight
        }

        // The faults' short names, scrolled so the chosen row sits third once past the top, and in view to the end
        Item {
            x: 40
            y: 96
            width: 340
            height: 287
            clip: true

            Item {
                id: rows
                width: parent.width
                y: -popup.rowPitch * Math.max(0, Math.min(popup.chosen - 2, popup.faults.length - popup.rowsShown))
                // The list scrolls as the outline slides, so the two arrive together; hidden, both jump, so reopening
                // doesn't slide from where it closed
                Behavior on y {
                    enabled: popup.visible

                    YAnimator {
                        duration: Theme.enterDuration
                        easing.type: Theme.enterEasing
                    }
                }

                // The chosen row's surface and ink outline, under the rows' text, sliding from row to row
                Rectangle {
                    y: popup.chosen * popup.rowPitch
                    Behavior on y {
                        enabled: popup.visible

                        YAnimator {
                            duration: Theme.enterDuration
                            easing.type: Theme.enterEasing
                        }
                    }
                    width: parent.width
                    height: 51
                    radius: Theme.chipRadius
                    color: Theme.surface
                    border.width: 3
                    border.color: Theme.ink
                }

                Repeater {
                    model: popup.faults

                    Item {
                        id: row

                        required property fault modelData
                        required property int index

                        y: index * popup.rowPitch
                        width: rows.width
                        height: 51

                        Marker {
                            x: 16
                            anchors.verticalCenter: parent.verticalCenter
                            critical: row.modelData.critical
                        }
                        Text {
                            x: 50
                            width: row.width - x - 16
                            anchors.verticalCenter: parent.verticalCenter
                            text: row.modelData.name
                            elide: Text.ElideRight
                            color: Theme.ink
                            font: Theme.bodyLight
                        }
                    }
                }
            }
        }

        Rectangle {
            x: 400
            y: 96
            width: 1
            height: 287
            color: Theme.line
        }

        // The chosen fault: its severity, board and age, then its name, what to do, and the topic it came on
        Column {
            x: 420
            y: 100
            width: 340
            spacing: 16

            Column {
                spacing: 8

                Detail {
                    text: popup.current ? `${popup.current.critical ? "Critical" : "Warning"} · ${popup.current.board} · ${popup.age(popup.current.since)}` : ""
                    color: popup.current?.critical ? Theme.critText : Theme.warn
                    font: Theme.labelLight
                }
                Detail {
                    text: popup.current?.name ?? ""
                    color: Theme.ink
                    font: Theme.titleLight
                }
            }
            // Advice by severity: the mock's for a critical fault, and Nero's for a warning
            Detail {
                text: popup.current?.critical ? "Pull off and stop, then switch TS off." : "Finish the run, then have it checked."
                color: Theme.ink
                font: Theme.labelLight
            }
            // The topic's last segment starts its own line, as the mock's does, and a zero-width space after each
            // underscore lets a long one wrap at its words
            Detail {
                text: popup.current?.topic.replace(/\/(?=[^/]*$)/, "/\n").replace(/_/g, "_\u200B") ?? ""
                color: Theme.dim
                font: Theme.labelLight
            }
        }

        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            y: 416
            spacing: 36

            KeyHint {
                key: "arrows"
                action: "Previous / next"
            }
            KeyHint {
                key: "ESC"
                action: "Back"
            }
        }
    }

    // The status bar on its own backdrop, over the body as it grows
    Rectangle {
        width: parent.width
        height: 48
        color: Theme.background

        StatusBar {
            width: parent.width
            title: "Faults"
        }
    }
}
