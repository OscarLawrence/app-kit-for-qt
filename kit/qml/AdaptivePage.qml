import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

// A column that fills the available height and scrolls when it cannot fit, as in
// landscape, at large text sizes or with the on-screen keyboard open. It keeps
// the text cursor above the keyboard.
Flickable {
    id: page

    required property Theme theme
    default property alias content: column.data
    readonly property real margin: theme.metrics.spaceLg
    // Height of this page hidden behind the keyboard, if the system did not
    // already shrink the window for it.
    property real keyboardOverlap: 0
    // Untyped: these expose platform members qmllint cannot see.
    readonly property var inputMethod: Qt.inputMethod
    readonly property var focusItem: Window.activeFocusItem

    contentWidth: width
    contentHeight: Math.max(height, column.implicitHeight + 2 * margin) + keyboardOverlap
    boundsBehavior: Flickable.StopAtBounds
    clip: true
    ScrollBar.vertical: ScrollBar {}

    function reveal() {
        if (!visible)
            return
        const keyboard = inputMethod.keyboardRectangle
        // Qt 6.12 reports this rectangle in physical pixels on Android.
        const scale = Qt.platform.os === "android" ? Screen.devicePixelRatio : 1
        const bottom = page.mapToItem(null, 0, page.height).y
        keyboardOverlap = inputMethod.visible && keyboard.height > 0
            ? Math.max(0, Math.min(page.height, bottom - keyboard.y / scale)) : 0

        const item = focusItem
        if (!item || item.cursorRectangle === undefined)
            return
        let ancestor = item
        while (ancestor && ancestor !== column)
            ancestor = ancestor.parent
        if (!ancestor)
            return
        const cursor = item.mapToItem(page.contentItem, item.cursorRectangle)
        const visibleHeight = page.height - keyboardOverlap
        if (cursor.y < page.contentY + margin)
            page.contentY = Math.max(0, cursor.y - margin)
        else if (cursor.y + cursor.height > page.contentY + visibleHeight - margin)
            page.contentY = Math.max(0, cursor.y + cursor.height + margin - visibleHeight)
    }

    onHeightChanged: Qt.callLater(reveal)

    Connections {
        target: Qt.inputMethod
        function onKeyboardRectangleChanged() { Qt.callLater(page.reveal) }
        function onVisibleChanged() { Qt.callLater(page.reveal) }
        function onCursorRectangleChanged() { Qt.callLater(page.reveal) }
    }

    ColumnLayout {
        id: column

        x: page.margin
        y: page.margin
        width: page.width - 2 * page.margin
        height: page.contentHeight - page.keyboardOverlap - 2 * page.margin
        spacing: page.theme.metrics.spaceMd
    }
}
