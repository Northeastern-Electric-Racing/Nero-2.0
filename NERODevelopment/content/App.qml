// Copyright (C) 2021 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR GPL-3.0-only
import QtQuick
import NERO

Window {
    width: 800
    height: 480
    color: Theme.background

    visible: true
    title: "NERO"
    FontLoader {
        id: webFont
        source: "fonts/Roboto-Black.ttf"
    }
    // The new look's Inter in the three weights it uses, picked by font.weight under one family
    FontLoader {
        source: "fonts/Inter-Light.ttf"
    }
    FontLoader {
        source: "fonts/Inter-Regular.ttf"
    }
    FontLoader {
        source: "fonts/Inter-Medium.ttf"
    }

    NavigationController {}
}
