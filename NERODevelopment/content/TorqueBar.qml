import QtQuick
import Main

// The VCU's torque limit as a percent of full torque, which has no limit of its own, for every page that shows it
TickBar {
    label: "Torque"
    value: Car.torqueLimit
    unit: " %"
    from: 0
    to: 100
}
