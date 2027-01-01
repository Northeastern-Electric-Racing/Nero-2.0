pragma Singleton

import QtQml

// Where readings turn amber, which Nero picks since the car publishes none, kept in one place so a reading's
// bar and lamp agree on every page
QtObject {
    readonly property real motorTemp: 90
    readonly property real packTemp: 60
    readonly property real controllerTemp: 70
    // LV warns under its limit, the temperatures over theirs
    readonly property real lowVoltage: 21.5
}
