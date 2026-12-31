import QtQuick
import Main

// The pack's temperature on the scale and limit Nero picks, since the car publishes none, for every page that shows it
TickBar {
    label: "Pack"
    value: Car.packTemp
    unit: "°"
    from: 0
    to: 80
    limit: Car.packTempLimit
    level: Car.packTempLevel
}
