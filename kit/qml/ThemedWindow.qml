import QtQuick
import QtQuick.Controls.Basic

ApplicationWindow {
    id: window

    required property Theme theme
    required property UiLanguage uiLanguage
    readonly property bool mobile: Qt.platform.os === "android" || Qt.platform.os === "ios"

    // The system sizes a mobile window; apps set their desktop size and minimum
    // only when not mobile.
    visibility: mobile ? Window.Maximized : Window.Windowed

    // Mobile windows draw edge to edge under the system bars; the window
    // background fills the surface and contentItem keeps safe-area padding.
    Binding {
        target: window
        property: "flags"
        when: window.mobile
        value: Qt.Window | Qt.ExpandedClientAreaHint | Qt.NoTitleBarBackgroundHint
    }

    font.pixelSize: theme.bodySize
    palette.window: theme.colors.background
    palette.base: theme.colors.surface
    palette.alternateBase: theme.colors.background
    palette.windowText: theme.colors.foreground
    palette.text: theme.colors.foreground
    palette.placeholderText: theme.colors.mutedForeground
    palette.button: theme.colors.accent
    palette.buttonText: theme.colors.accentForeground
    palette.mid: theme.colors.accent
    palette.dark: theme.colors.accent
    palette.brightText: theme.colors.accentForeground
    palette.highlight: theme.colors.selection
    palette.highlightedText: theme.colors.selectionForeground
    palette.accent: theme.colors.accent

    background: Rectangle {
        color: window.theme.colors.background
    }

    contentItem.LayoutMirroring.enabled: uiLanguage.rightToLeft
    contentItem.LayoutMirroring.childrenInherit: true
}
