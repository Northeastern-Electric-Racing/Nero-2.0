import QtQuick
import Main

// The motor's temperature on the scale and limit Nero picks, since the car publishes none, for every page that shows it
TickBar {
    label: "Motor"
    value: Car.motorTemp
    unit: "°"
    from: 0
    to: 120
    limit: Car.motorTempLimit
    level: Car.motorTempLevel
}
