pragma Singleton
import QtQuick

QtObject {
    id: root

    property string currentTheme: "dark"
    readonly property bool isDark: currentTheme === "dark"

    // The new look's palette, named after the Figma mock's variables; light mode mirrors the zinc greys for bright sun
    readonly property color background: isDark ? "#0A0A0B" : "#FFFFFF"
    readonly property color surface: isDark ? "#18181B" : "#F4F4F5"
    readonly property color ink: isDark ? "#F4F4F5" : "#18181B"
    readonly property color dim: isDark ? "#A1A1AA" : "#52525B"
    readonly property color line: isDark ? "#3F3F46" : "#D4D4D8"
    // Dims the page under a popover
    readonly property color scrim: isDark ? "#B3000000" : "#66000000"
    // The unfilled part of a gauge's ring or a tick bar
    readonly property color track: isDark ? "#2A2A2E" : "#D4D4D8"
    // A gauge's fill while regenerating: a bluer green than ok's, deepened in light mode as ok is
    readonly property color regen: isDark ? "#34D399" : "#059669"
    // Green and amber deepen in light mode, where the mock's would fade into white
    readonly property color ok: isDark ? "#22C55E" : "#16A34A"
    readonly property color warn: isDark ? "#FBBF24" : "#B45309"
    readonly property color crit: "#DC2626"
    // A critical fault's text: the mock's lighter red on dark, and crit itself on white, where it reads at 4.8:1
    readonly property color critText: isDark ? "#F87171" : "#DC2626"
    // Ink on an amber or red fill: dark on the bright amber, and white on the deep amber and the red
    readonly property color warnInk: isDark ? "#111111" : "#FFFFFF"
    readonly property color critInk: "#FFFFFF"

    // The new look's text styles, the mock's sizes in Inter, Light where the mock thins them
    readonly property string fontFamily: "Inter"
    readonly property font label: ({
            family: fontFamily,
            pixelSize: 24,
            weight: Font.Normal
        })
    readonly property font labelLight: ({
            family: fontFamily,
            pixelSize: 24,
            weight: Font.Light
        })
    // A reference value's label, tracked out 4% as the mock's
    readonly property font labelSpaced: ({
            family: fontFamily,
            pixelSize: 24,
            weight: Font.Normal,
            letterSpacing: 0.96
        })
    readonly property font body: ({
            family: fontFamily,
            pixelSize: 26,
            weight: Font.Medium
        })
    readonly property font bodyLight: ({
            family: fontFamily,
            pixelSize: 26,
            weight: Font.Light
        })
    readonly property font bodyRegular: ({
            family: fontFamily,
            pixelSize: 26,
            weight: Font.Normal
        })
    readonly property font title: ({
            family: fontFamily,
            pixelSize: 32,
            weight: Font.Medium
        })
    readonly property font titleLight: ({
            family: fontFamily,
            pixelSize: 32,
            weight: Font.Light
        })
    readonly property font value: ({
            family: fontFamily,
            pixelSize: 56,
            weight: Font.Light
        })
    readonly property font valueRegular: ({
            family: fontFamily,
            pixelSize: 56,
            weight: Font.Normal
        })
    // A page's one headline number, such as speed
    readonly property font hero: ({
            family: fontFamily,
            pixelSize: 112,
            weight: Font.Light
        })
    // The unit under a headline number, tracked out 8% as the mock's
    readonly property font unit: ({
            family: fontFamily,
            pixelSize: 24,
            weight: Font.Normal,
            letterSpacing: 1.92
        })

    // The corner radius of the mock's chips and key caps
    readonly property int chipRadius: 10
    // A menu tile's corner radius, and the ink outline round the chosen one
    readonly property real tileRadius: 22.4
    readonly property real tileOutline: 4.2

    // The new look's motion: what slides or grows in eases out over enterDuration, and a colour change takes quickDuration
    readonly property int enterDuration: 220
    readonly property int quickDuration: 150
    readonly property int enterEasing: Easing.OutCubic
    // How far a sliding name starts off to its side
    readonly property int enterShift: 40
    // The scale a card grows in from
    readonly property real enterScale: 0.94

    // Core foregrounds
    readonly property color primaryForeground: isDark ? "#FFFFFF" : "#000000"
    readonly property color accentForeground: "#47A7FF"
    readonly property color inverseForeground: isDark ? "#000000" : "#FFFFFF"
    readonly property color blackForeground: "#000000"
    readonly property color mutedForeground: "#777777"
    readonly property color offCarForeground: "#ff0101"
    readonly property color onGLVMSForeground: "#1cff00"

    // Icon backgrounds
    readonly property color iconHighlightedBackground: isDark ? "#6E6E6E" : "#DCDCDC"
    readonly property color iconBackground: isDark ? "#191919" : "#1919190A"
    readonly property color iconHighlightedGradientStop: isDark ? "#333333" : "#C4C4C4"
    readonly property color iconGradientStop: isDark ? "#111111" : "#1111110A"

    // Status colors
    readonly property color goodStatus: "#55FF00"
    readonly property color cautionStatus: "orange"
    readonly property color criticalStatus: "red"

    // Thermometer status
    readonly property color redThermoStatus: "red"
    readonly property color orangeThermoStatus: "orange"
    readonly property color yellowThermoStatus: "#FFF500"
    readonly property color blueThermoStatus: "blue"
    readonly property color purpleThermoStatus: "purple"

    // Gradients / fills
    readonly property color fillGradientStop: isDark ? "#000000" : "#FFFFFF"

    // Popover / modal
    readonly property color backgroundPicture: "#CBCACA"
    readonly property color popoverBackground: "#FFFFFF"
    readonly property color descriptionButtonBackground: "#000000"
    readonly property color descriptionButtonForeground: "#FFFFFF"

    // Accent colors
    readonly property color accentBlue: "blue"
    readonly property color accentGreen: "#14F504"

    // Microphone
    readonly property color primaryMicrophone: "#00AA00"
    readonly property color secondaryMicrophone: "#00FF00"

    // Detail display gradient
    readonly property color primaryDetailGradient: "black"
    readonly property color secondaryDetailGradient: "#969696"

    // Non-critical warning
    readonly property color nonCriticalBackground: "#ffca62"
    readonly property color nonCriticalForeground: "white"

    // Theme switching
    function setTheme(theme: string) {
        currentTheme = theme;
    }
}
