import QtQuick
import NERO

// The running lap over the last and best laps, each as m:ss.t. Each line is as tall as the mock's and centres its
// text, as Figma does, so the baselines land where the mock's do although Qt's own line boxes are taller
Column {
    id: timer

    // In milliseconds; last and best are 0 until a lap is timed
    required property int current
    required property int last
    required property int best

    // A finished lap's name over its time, each line the mock's 115% of its text size
    component Lap: Column {
        id: lap

        required property string label
        required property string time
        property color tone: Theme.ink

        Text {
            height: font.pixelSize * 1.15
            verticalAlignment: Text.AlignVCenter
            text: lap.label
            color: Theme.dim
            font: Theme.labelSpaced
        }
        Text {
            height: font.pixelSize * 1.15
            verticalAlignment: Text.AlignVCenter
            text: lap.time
            color: lap.tone
            font: Theme.bodyLight
        }
    }

    // m:ss.t, tenths being as fine as a driver can use
    function format(ms: int): string {
        return `${Math.floor(ms / 60000)}:${String(Math.floor(ms / 1000) % 60).padStart(2, "0")}.${Math.floor(ms / 100) % 10}`;
    }

    spacing: 10

    // The mock sets the running lap solid, its line just its text size
    Text {
        height: font.pixelSize
        verticalAlignment: Text.AlignVCenter
        text: timer.format(timer.current)
        color: Theme.ink
        font: Theme.value
    }
    // Last and Best read the mock's "– –" until a lap is timed
    Row {
        spacing: 28

        // As wide as the mock's 1:13.0, so Best holds its place whatever the last lap's digits
        Lap {
            width: 69
            label: "Last"
            time: timer.last > 0 ? timer.format(timer.last) : "– –"
        }
        Lap {
            label: "Best"
            time: timer.best > 0 ? timer.format(timer.best) : "– –"
            tone: Theme.ok
        }
    }
}
