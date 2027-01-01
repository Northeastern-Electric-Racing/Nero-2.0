import QtQuick

// The motor's temperature on the scale and limit Nero picks, since the car publishes none, for every page that shows it
TickBar {
    label: "Motor"
    text: Math.round(value) + "°"
    from: 0
    to: 120
    limit: 90
}
