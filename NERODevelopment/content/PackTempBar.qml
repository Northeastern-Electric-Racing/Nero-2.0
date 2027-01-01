import QtQuick
import NERO

// The pack's temperature on the scale and limit Nero picks, since the car publishes none, for every page that shows it
TickBar {
    label: "Pack"
    text: Math.round(value) + "°"
    from: 0
    to: 80
    limit: Limits.packTemp
}
