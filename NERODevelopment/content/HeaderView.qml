import QtQuick
import NERO
import Main

Item {
    id: header
    width: 800
    height: 100

    property int criticalCount: HeaderController.criticalCount
    property int warningCount: HeaderController.warningCount
    property string modeTitle: ""
    property real titleHorizontalCenterOffset: 0

    NonCriticalWarning {
        id: nonCriticalWarning
        anchors.left: parent.left
        anchors.top: parent.top
        dimension: parent.height / 2
        anchors.leftMargin: nonCriticalWarning.width / 10
        visible: header.warningCount > 0
        numWarnings: header.warningCount
    }

    CriticalFaultIcon {
        id: criticalFaultIcon
        visible: header.criticalCount > 0
        anchors.left: nonCriticalWarning.right
        anchors.top: parent.top
        anchors.topMargin: criticalFaultIcon.height / 5
        dimension: parent.height / 2 * 0.9
        numWarnings: header.criticalCount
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
