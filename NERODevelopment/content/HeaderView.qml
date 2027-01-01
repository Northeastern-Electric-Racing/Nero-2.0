import QtQuick
import NERO
import Main

Item {
    id: header
    width: 800
    height: 100

    property var criticalFaults: HeaderController.criticalFaults
    property var nonCriticalFaults: HeaderController.nonCriticalFaults
    property string modeTitle: ""
    property real titleHorizontalCenterOffset: 0

    NonCriticalWarning {
        id: nonCriticalWarning
        anchors.left: parent.left
        anchors.top: parent.top
        dimension: parent.height / 2
        anchors.leftMargin: nonCriticalWarning.width / 10
        visible: nonCriticalFaults.length > 0
        numWarnings: nonCriticalFaults.length
    }

    CriticalFaultIcon {
        id: criticalFaultIcon
        visible: criticalFaults.length > 0
        anchors.left: nonCriticalWarning.right
        anchors.top: parent.top
        anchors.topMargin: criticalFaultIcon.height / 5
        dimension: parent.height / 2 * 0.9
        numWarnings: criticalFaults.length
    }

    LabelText {
        visible: modeTitle !== ""
        text: modeTitle
        anchors.centerIn: parent
        anchors.horizontalCenterOffset: header.titleHorizontalCenterOffset
        color: Theme.offCarForeground
        font.pixelSize: 36
        font.bold: true
    }
}
