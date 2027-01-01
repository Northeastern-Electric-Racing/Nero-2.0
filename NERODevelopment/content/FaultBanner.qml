import QtQuick
import Main
import NERO

// A critical fault that went active on a drive page, as a strip under the status bar, so the gauges stay in view: its
// name, what to do, and the key that opens the Faults popup. It leaves after ten seconds, or when the fault clears
Rectangle {
    id: banner

    // The fault it announces, none when empty
    property string topic
    readonly property string name: HeaderController.faults.find(fault => fault.topic === topic)?.name ?? ""

    function show(topic: string): void {
        banner.topic = topic;
        timeout.restart();
    }

    y: 48
    width: parent.width
    height: 46
    visible: name !== ""
    color: Theme.crit

    Row {
        x: 24
        anchors.verticalCenter: parent.verticalCenter
        spacing: 12

        Rectangle {
            anchors.verticalCenter: parent.verticalCenter
            width: 14.4
            height: 14.4
            radius: width / 2
            color: Theme.critInk
        }
        Text {
            text: banner.name + " · Pull off and stop"
            color: Theme.critInk
            font: Theme.label
        }
    }

    KeyHint {
        anchors.right: parent.right
        anchors.rightMargin: 24
        anchors.verticalCenter: parent.verticalCenter
        key: "right"
        action: "Details"
        ink: Theme.critInk
        dim: Theme.critInk
    }

    Timer {
        id: timeout
        interval: 10000
        onTriggered: banner.topic = ""
    }
}
