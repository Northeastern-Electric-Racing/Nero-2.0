pragma ComponentBehavior: Bound

import QtQuick
import Main
import NERO

Item {
    id: navigation
    anchors.fill: parent
    focus: true

    height: 480
    width: 800

    // One row per VCU nero_index (Cerberus-2.0 nero_menu_t). A page opens full screen, entries expand
    // in the carousel's place, and quit closes NERO.
    readonly property var pages: [
        { index: 0, title: "Off", page: "OffScreen2.qml" },
        { index: 1, title: "Pit", page: "Pit.qml" },
        { index: 2, title: "Reverse", page: "Pit.qml" },
        { index: 3, title: "Performance", page: "SpeedMode.qml" },
        { index: 4, title: "Endurance", page: "EnduranceScreen.qml" },
        {
            index: 5, title: "Games", entries: [
                { title: "FLAPPY BIRD", page: "FlappyBird.qml" },
                { title: "SNAKE", page: "Snake.qml" },
                { title: "2048", page: "Game2048.qml" },
                { title: "DOOM", page: "DoomView.qml" }
            ]
        },
        {
            index: 6, title: "Themes", entries: [
                { title: "LIGHT", theme: "light" },
                { title: "DARK", theme: "dark" }
            ]
        },
        { index: 7, title: "Exit", quit: true }
    ]
    readonly property var current: pages.find(p => p.index === Vcu.navIndex)

    property string entryPage: ""
    readonly property string openPage: Vcu.homeMenu || current === undefined ? "" : (current.page ?? entryPage)
    readonly property bool expanded: !Vcu.homeMenu && current?.entries !== undefined && entryPage === ""
    readonly property bool showingPage: openPage !== ""
    // The driver closed the refusal card; a new attempt or another reason brings it back
    property bool refusalClosed

    // A slot's title, wrapping past either end as the VCU does
    function titleAt(index: int): string {
        const slot = (index + pages.length) % pages.length;
        return pages.find(p => p.index === slot)?.title ?? "";
    }

    readonly property var keyButtons: ({
            [Qt.Key_Escape]: Buttons.Esc,
            [Qt.Key_Left]: Buttons.Left,
            [Qt.Key_Right]: Buttons.Right,
            [Qt.Key_Up]: Buttons.UpRegen,
            [Qt.Key_Down]: Buttons.DownRegen,
            [Qt.Key_Return]: Buttons.Enter,
            [Qt.Key_Enter]: Buttons.Enter
        })

    // Deferred so the list isn't destroyed inside its own handler; skipped if the VCU moved meanwhile
    function openLater(page: string) {
        const index = Vcu.navIndex;
        Qt.callLater(() => {
            if (Vcu.navIndex === index && !Vcu.homeMenu)
                entryPage = page;
        });
    }

    // Shows the active faults for 3 s, unless there are none or Right turned alerts off
    function refreshFaultDialog(): void {
        faultDialog.close();
        autoCloseTimer.stop();
        const count = HeaderController.criticalFaults.length + HeaderController.nonCriticalFaults.length;
        if (!HeaderController.faultAlertsEnabled || count === 0)
            return;
        faultDialog.open();
        autoCloseTimer.restart();
    }

    Connections {
        target: Vcu
        function onNavIndexChanged() {
            navigation.entryPage = "";
        }
        function onHomeMenuChanged() {
            navigation.entryPage = "";
        }
        function onOpened() {
            if (navigation.current?.quit)
                Qt.quit();
        }
        function onStateRejectionChanged() {
            navigation.refusalClosed = false;
        }
    }

    // On the menu, where the VCU does nothing with Esc, it closes the refusal card; Enter there is a new attempt
    Connections {
        target: Buttons
        function onPressed(button) {
            if (button === Buttons.Enter)
                navigation.refusalClosed = false;
            else if (button === Buttons.Esc && refusal.visible)
                navigation.refusalClosed = true;
        }
    }

    Keys.onPressed: event => {
        const button = keyButtons[event.key];
        if (button !== undefined && !event.isAutoRepeat)
            Buttons.press(button);
    }

    StatusBar {
        id: statusBar
        width: parent.width
        visible: !navigation.showingPage
        title: Vcu.functionalStateLabel
    }

    // The selected slot large in the middle, its neighbours at the sides, and where it is in the menu
    Item {
        id: carousel
        anchors.fill: parent
        visible: !navigation.showingPage && !navigation.expanded

        // The slot shown before the VCU's last move, to tell which side the new one comes from
        property int previousIndex: 0

        Connections {
            target: Vcu
            function onNavIndexChanged() {
                const count = navigation.pages.length;
                const step = (Vcu.navIndex - carousel.previousIndex + count) % count;
                carousel.previousIndex = Vcu.navIndex;
                // One step either way, wrapping included, slides in from that side; a jump only fades in
                slideIn.from = 160 + (step === 1 ? Theme.enterShift : step === count - 1 ? -Theme.enterShift : 0);
                slideIn.restart();
            }
        }

        // Not Animators: restarted within a frame of starting, as by a burst of changes, they stop partway
        ParallelAnimation {
            id: slideIn

            property real from: 160

            NumberAnimation {
                target: selected
                property: "x"
                from: slideIn.from
                to: 160
                duration: Theme.enterDuration
                easing.type: Theme.enterEasing
            }
            NumberAnimation {
                target: selected
                property: "opacity"
                from: 0
                to: 1
                duration: Theme.enterDuration
                easing.type: Theme.enterEasing
            }
        }

        Text {
            id: selected
            x: 160
            y: 176
            width: 480
            horizontalAlignment: Text.AlignHCenter
            // An index firmware has but this table doesn't yet keeps the menu up
            text: navigation.current?.title ?? "No page " + Vcu.navIndex
            color: Theme.ink
            font: Theme.value
        }

        Text {
            x: 40
            y: 196
            visible: navigation.current !== undefined
            text: "‹  " + navigation.titleAt(Vcu.navIndex - 1)
            color: Theme.dim
            font: Theme.labelLight
        }

        Text {
            x: 560
            y: 196
            width: 200
            horizontalAlignment: Text.AlignRight
            visible: navigation.current !== undefined
            text: navigation.titleAt(Vcu.navIndex + 1) + "  ›"
            color: Theme.dim
            font: Theme.labelLight
        }

        Text {
            x: 160
            y: 268
            width: 480
            horizontalAlignment: Text.AlignHCenter
            visible: navigation.current !== undefined
            text: (Vcu.navIndex + 1) + " / " + navigation.pages.length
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
                action: "Open"
            }
        }
    }

    // A slot with entries lists them where the carousel was, until one is chosen
    Loader {
        anchors.centerIn: parent
        active: navigation.expanded
        sourceComponent: MenuList {
            entries: navigation.current?.entries ?? []
            onChosen: entry => entry.page ? navigation.openLater(entry.page) : Theme.setTheme(entry.theme)
        }
    }

    // A state change the VCU refused from its menu shows over the dimmed menu as a card of what was refused and what to do, until the VCU clears it or Esc closes it
    Rectangle {
        id: refusal
        y: statusBar.height
        width: parent.width
        height: parent.height - statusBar.height
        visible: Vcu.homeMenu && Vcu.stateRejectionActive && !navigation.refusalClosed
        color: Theme.scrim

        // Fades in as the card grows to size, so a refusal arrives instead of flashing; it leaves at once
        onVisibleChanged: {
            if (visible)
                refusalIn.restart();
        }

        ParallelAnimation {
            id: refusalIn

            NumberAnimation {
                target: refusal
                property: "opacity"
                from: 0
                to: 1
                duration: Theme.enterDuration
                easing.type: Theme.enterEasing
            }
            NumberAnimation {
                target: card
                property: "scale"
                from: Theme.enterScale
                to: 1
                duration: Theme.enterDuration
                easing.type: Theme.enterEasing
            }
        }

        RefusalCard {
            id: card
            anchors.centerIn: parent
            title: "Can't enter " + (navigation.current?.title ?? "that page")
            action: Vcu.stateRejectionAdvice
        }
    }

    Loader {
        anchors.fill: parent
        active: navigation.openPage !== ""
        source: active ? "/qt/qml/content/" + navigation.openPage : ""
    }

    // Any change in the active faults or the alerts toggle pops the dialog afresh
    Connections {
        target: HeaderController
        function onCriticalFaultsChanged() {
            navigation.refreshFaultDialog();
        }
        function onNonCriticalFaultsChanged() {
            navigation.refreshFaultDialog();
        }
        function onFaultAlertsEnabledChanged() {
            navigation.refreshFaultDialog();
        }
    }

    Timer {
        id: autoCloseTimer
        interval: 3000
        onTriggered: faultDialog.close()
    }

    FaultDialog {
        id: faultDialog
        dimension: 300
        criticalList: HeaderController.criticalFaults
        nonCriticalList: HeaderController.nonCriticalFaults
    }
}
