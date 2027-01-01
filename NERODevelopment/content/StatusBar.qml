pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import QtQuick.Shapes
import Main
import NERO

// The bar across the top of the home menu and the new look's pages: the VCU's state or the page's name, active
// faults, TS, any lamps the page adds and the state of charge
Item {
    id: bar

    readonly property int criticalCount: HeaderController.criticalFaults.length
    readonly property int warningCount: HeaderController.nonCriticalFaults.length
    readonly property bool chargeKnown: HeaderController.stateOfChargeKnown
    readonly property int charge: HeaderController.stateOfCharge
    // The mock's "Low" battery turns amber; 20% is where a run should end
    readonly property bool chargeLow: chargeKnown && charge <= 20
    // The functional state names the drive pages too, since entering Pit, Reverse, Performance or Endurance is a
    // state change. A page the VCU has no state for, such as Games, names itself, but never over No VCU, Invalid
    // or Faulted, which the driver must still see there
    property string title
    // Lamps a page adds after TS, such as Performance's TC
    default property alias lamps: pageLamps.data

    // A fault count on a coloured chip, after the icon given as its child
    component FaultChip: Rectangle {
        id: chip

        required property int count
        required property color ink
        default property alias icon: iconSlot.data

        visible: count > 0
        width: content.width + 24
        height: content.height + 8
        radius: Theme.chipRadius

        Row {
            id: content
            anchors.centerIn: parent
            spacing: 8

            Item {
                id: iconSlot
                anchors.verticalCenter: parent.verticalCenter
                width: childrenRect.width
                height: childrenRect.height
            }
            Text {
                text: chip.count
                color: chip.ink
                font: Theme.body
            }
        }
    }

    height: 48

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 24
        anchors.rightMargin: 24
        spacing: 24

        Row {
            Text {
                text: bar.title && !Vcu.abnormal ? bar.title : Vcu.functionalStateLabel
                color: Theme.dim
                font: Theme.label
            }
            // A state change the VCU refused on a page, which is leaving it, says what to do here for as long as the
            // VCU gives the reason; refused from the menu, it shows as the menu's card
            Text {
                visible: !Vcu.homeMenu && Vcu.stateRejectionActive
                text: " - " + Vcu.stateRejectionAdvice
                color: Theme.warn
                font: Theme.label
            }
        }

        Item {
            Layout.fillWidth: true
        }

        // Fault counts, critical as a red chip with a dot and non-critical as an amber one with a triangle
        Row {
            spacing: 10
            visible: bar.criticalCount > 0 || bar.warningCount > 0

            FaultChip {
                count: bar.criticalCount
                color: Theme.crit
                ink: Theme.critInk

                Rectangle {
                    width: 14.4
                    height: 14.4
                    radius: width / 2
                    color: Theme.critInk
                }
            }

            FaultChip {
                count: bar.warningCount
                color: Theme.warn
                ink: Theme.warnInk

                // The mock's triangle, from its SVG path, inset as in its 18 px box
                Item {
                    width: 18
                    height: 15.66

                    Shape {
                        x: 1.2
                        width: 15.59
                        height: 11.75
                        preferredRendererType: Shape.CurveRenderer

                        ShapePath {
                            fillColor: Theme.warnInk
                            strokeColor: "transparent"
                            PathSvg {
                                path: "M7.79423 0L15.5885 11.745H0L7.79423 0Z"
                            }
                        }
                    }
                }
            }
        }

        Lamp {
            text: "TS"
            tone: Vcu.tsOn ? Theme.ok : Theme.dim
        }

        Row {
            id: pageLamps
            visible: children.length > 0
            spacing: 24
        }

        // State of charge as a battery that fills with it, then the percent; – – before the BMS sends it
        Row {
            spacing: 10

            Item {
                anchors.verticalCenter: parent.verticalCenter
                width: 50
                height: 26

                Rectangle {
                    width: 46
                    height: 26
                    radius: Theme.chipRadius
                    color: "transparent"
                    border.width: 2
                    border.color: Theme.line
                }
                Rectangle {
                    x: 46
                    y: 8
                    width: 4
                    height: 10
                    radius: 2
                    color: Theme.line
                }
                Rectangle {
                    x: 4
                    y: 4
                    visible: bar.chargeKnown
                    width: 38 * Math.max(0, Math.min(bar.charge, 100)) / 100
                    height: 18
                    radius: Theme.chipRadius
                    color: bar.chargeLow ? Theme.warn : Theme.ink
                }
            }

            Row {
                anchors.verticalCenter: parent.verticalCenter
                spacing: 2

                Text {
                    id: chargeValue
                    text: bar.chargeKnown ? bar.charge : "– –"
                    color: !bar.chargeKnown ? Theme.dim : bar.chargeLow ? Theme.warn : Theme.ink
                    font: Theme.titleLight
                }
                Text {
                    anchors.baseline: chargeValue.baseline
                    text: "%"
                    color: Theme.dim
                    font: Theme.bodyLight
                }
            }
        }
    }
}
