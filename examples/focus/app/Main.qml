import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import NativeAppKit.Controls

ThemedWindow {
    id: window

    required property FocusTimer timer
    readonly property bool captureReady: mark.status === Image.Ready
    readonly property string completionText: !timer.hasCompletion ? ""
        : timer.lastCompletedPhase === FocusTimer.Focus
            ? qsTr("Focus complete. Break started.")
            : qsTr("Break complete. Ready to focus again.")

    visible: true
    minimumWidth: mobile ? 0 : 320
    minimumHeight: mobile ? 0 : Math.max(320, Math.ceil(content.implicitHeight + 2 * theme.metrics.spaceLg))
    title: qsTr("Focus")

    Binding on width {
        when: !window.mobile
        value: 560
    }
    Binding on height {
        when: !window.mobile
        value: 420
    }

    readonly property real buttonHeight: Math.max(mobile ? theme.metrics.touchTarget : theme.metrics.controlHeight,
        theme.bodySize + 2 * theme.metrics.spaceSm)

    function formatTime(seconds) {
        const total = Math.max(0, Math.floor(seconds))
        const minutes = Math.floor(total / 60)
        const remaining = total % 60
        return (minutes < 10 ? "0" : "") + minutes + ":"
            + (remaining < 10 ? "0" : "") + remaining
    }

    function phaseLabel() {
        return timer.phase === FocusTimer.Break ? qsTr("Break") : qsTr("Focus")
    }

    function stateLabel() {
        if (timer.status === FocusTimer.Running)
            return qsTr("Running")
        if (timer.status === FocusTimer.Paused)
            return qsTr("Paused")
        return qsTr("Ready")
    }

    Shortcut {
        sequence: "Ctrl+Return"
        enabled: window.timer.status !== FocusTimer.Running
        onActivated: window.timer.start()
    }

    Shortcut {
        sequence: "Ctrl+P"
        enabled: window.timer.status === FocusTimer.Running
        onActivated: window.timer.pause()
    }

    Shortcut {
        sequences: ["Ctrl+R", "F5"]
        onActivated: window.timer.reset()
    }

    AdaptivePage {
        objectName: "page"
        anchors.fill: parent
        theme: window.theme

        ColumnLayout {
            id: content

            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: window.theme.metrics.spaceSm

            RowLayout {
                Layout.fillWidth: true
                spacing: window.theme.metrics.spaceMd

                Image {
                    id: mark
                    objectName: "focusMark"
                    Layout.preferredWidth: window.theme.metrics.spaceXxl
                    Layout.preferredHeight: window.theme.metrics.spaceXxl
                    source: "icon.svg"
                    sourceSize.width: 64
                    sourceSize.height: 64
                }

                Label {
                    objectName: "heading"
                    Layout.fillWidth: true
                    text: window.title
                    textFormat: Text.PlainText
                    wrapMode: Text.Wrap
                    font.pixelSize: window.theme.titleSize
                    font.weight: Font.DemiBold
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                implicitHeight: timerColumn.implicitHeight + 2 * window.theme.metrics.spaceSm
                Layout.minimumHeight: implicitHeight
                color: window.theme.colors.surface
                border.color: window.theme.colors.border
                radius: window.theme.metrics.radius

                ColumnLayout {
                    id: timerColumn

                    anchors.centerIn: parent
                    width: parent.width - 2 * window.theme.metrics.spaceMd
                    spacing: window.theme.metrics.spaceXs

                    Label {
                        objectName: "phaseStatus"
                        Layout.fillWidth: true
                        horizontalAlignment: Text.AlignHCenter
                        wrapMode: Text.Wrap
                        text: qsTr("%1 · %2").arg(window.phaseLabel()).arg(window.stateLabel())
                        color: window.theme.colors.mutedForeground
                        font.pixelSize: window.theme.secondarySize
                        Accessible.name: text
                    }

                    Label {
                        objectName: "remainingLabel"
                        Layout.fillWidth: true
                        horizontalAlignment: Text.AlignHCenter
                        text: window.formatTime(window.timer.remainingSeconds)
                        color: window.theme.colors.foreground
                        font.pixelSize: Math.round(40 * window.theme.textScale)
                        font.weight: Font.DemiBold
                        fontSizeMode: Text.Fit
                        minimumPixelSize: 20
                        Accessible.name: qsTr("Remaining time: %1").arg(text)
                    }
                }
            }

            Label {
                objectName: "completionMessage"
            visible: !window.mobile || text.length > 0
                Layout.fillWidth: true
                Layout.minimumHeight: Math.ceil(font.pixelSize * 1.3)
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.Wrap
                text: window.completionText
                opacity: text.length > 0 ? 1 : 0
                color: window.theme.colors.foreground
                font.pixelSize: window.theme.secondarySize
                font.weight: Font.DemiBold
                Accessible.name: text
            }

            GridLayout {
                Layout.fillWidth: true
                columns: 3
                columnSpacing: window.theme.metrics.spaceSm
                rowSpacing: window.theme.metrics.spaceSm

                Button {
                    id: startButton
                    objectName: "startButton"
                    Layout.fillWidth: true
                    implicitHeight: window.buttonHeight
                    Layout.minimumHeight: implicitHeight
                    focusPolicy: Qt.StrongFocus
                    palette.button: enabled ? window.theme.colors.accent : window.theme.colors.surface
                    palette.buttonText: enabled ? window.theme.colors.accentForeground : window.theme.colors.mutedForeground
                    palette.windowText: enabled ? window.theme.colors.foreground : window.theme.colors.mutedForeground
                    palette.mid: enabled ? window.theme.colors.accent : window.theme.colors.surface
                    palette.dark: enabled ? window.theme.colors.accent : window.theme.colors.surface
                    palette.brightText: window.theme.colors.accentForeground
                    palette.highlight: window.theme.colors.selection
                    palette.highlightedText: window.theme.colors.selectionForeground
                    enabled: window.timer.status !== FocusTimer.Running
                    text: window.timer.status === FocusTimer.Paused ? qsTr("Resume") : qsTr("Start")
                    Accessible.name: text
                    font.pixelSize: window.theme.bodySize
                    font.weight: Font.DemiBold
                    onClicked: window.timer.start()

                    Rectangle {
                        anchors.fill: parent
                        anchors.margins: -window.theme.metrics.spaceXs
                        visible: startButton.visualFocus
                        color: "transparent"
                        border.color: window.theme.colors.focus
                        border.width: 2
                        radius: window.theme.metrics.radiusSmall
                    }
                }

                Button {
                    id: pauseButton
                    objectName: "pauseButton"
                    Layout.fillWidth: true
                    implicitHeight: window.buttonHeight
                    Layout.minimumHeight: implicitHeight
                    focusPolicy: Qt.StrongFocus
                    palette.button: enabled ? window.theme.colors.accent : window.theme.colors.surface
                    palette.buttonText: enabled ? window.theme.colors.accentForeground : window.theme.colors.mutedForeground
                    palette.windowText: enabled ? window.theme.colors.foreground : window.theme.colors.mutedForeground
                    palette.mid: enabled ? window.theme.colors.accent : window.theme.colors.surface
                    palette.dark: enabled ? window.theme.colors.accent : window.theme.colors.surface
                    palette.brightText: window.theme.colors.accentForeground
                    palette.highlight: window.theme.colors.selection
                    palette.highlightedText: window.theme.colors.selectionForeground
                    enabled: window.timer.status === FocusTimer.Running
                    text: qsTr("Pause")
                    Accessible.name: text
                    font.pixelSize: window.theme.bodySize
                    font.weight: Font.DemiBold
                    onClicked: window.timer.pause()

                    Rectangle {
                        anchors.fill: parent
                        anchors.margins: -window.theme.metrics.spaceXs
                        visible: pauseButton.visualFocus
                        color: "transparent"
                        border.color: window.theme.colors.focus
                        border.width: 2
                        radius: window.theme.metrics.radiusSmall
                    }
                }

                Button {
                    id: resetButton
                    objectName: "resetButton"
                    Layout.fillWidth: true
                    implicitHeight: window.buttonHeight
                    Layout.minimumHeight: implicitHeight
                    focusPolicy: Qt.StrongFocus
                    palette.button: enabled ? window.theme.colors.accent : window.theme.colors.surface
                    palette.buttonText: enabled ? window.theme.colors.accentForeground : window.theme.colors.mutedForeground
                    palette.windowText: enabled ? window.theme.colors.foreground : window.theme.colors.mutedForeground
                    palette.mid: enabled ? window.theme.colors.accent : window.theme.colors.surface
                    palette.dark: enabled ? window.theme.colors.accent : window.theme.colors.surface
                    palette.brightText: window.theme.colors.accentForeground
                    palette.highlight: window.theme.colors.selection
                    palette.highlightedText: window.theme.colors.selectionForeground
                    text: qsTr("Reset")
                    Accessible.name: text
                    font.pixelSize: window.theme.bodySize
                    font.weight: Font.DemiBold
                    onClicked: window.timer.reset()

                    Rectangle {
                        anchors.fill: parent
                        anchors.margins: -window.theme.metrics.spaceXs
                        visible: resetButton.visualFocus
                        color: "transparent"
                        border.color: window.theme.colors.focus
                        border.width: 2
                        radius: window.theme.metrics.radiusSmall
                    }
                }
            }

            GridLayout {
                Layout.fillWidth: true
                columns: content.width < 420 ? 2 : 4
                columnSpacing: window.theme.metrics.spaceSm
                rowSpacing: window.theme.metrics.spaceSm

                Label {
                    objectName: "focusDurationLabel"
                    Layout.fillWidth: true
                    text: qsTr("Focus minutes")
                    wrapMode: Text.Wrap
                    color: window.theme.colors.mutedForeground
                    font.pixelSize: window.theme.secondarySize
                }

                SpinBox {
                    id: focusSpin
                    objectName: "focusMinutesSpin"
                    Layout.preferredWidth: Math.max(104, Math.round(104 * window.theme.textScale))
                    implicitHeight: window.buttonHeight
                    enabled: window.timer.durationsEditable
                    editable: true
                    palette.base: window.theme.colors.surface
                    palette.button: enabled ? window.theme.colors.accent : window.theme.colors.surface
                    palette.buttonText: window.theme.colors.accentForeground
                    palette.text: enabled ? window.theme.colors.foreground : window.theme.colors.mutedForeground
                    palette.mid: enabled ? window.theme.colors.border : window.theme.colors.mutedForeground
                    palette.highlight: window.theme.colors.selection
                    palette.highlightedText: window.theme.colors.selectionForeground
                    from: window.timer.minimumMinutes
                    to: window.timer.maximumMinutes
                    value: window.timer.focusMinutes
                    Accessible.name: qsTr("Focus duration in minutes")
                    onValueModified: window.timer.setFocusMinutes(value)

                    Rectangle {
                        anchors.fill: parent
                        anchors.margins: -window.theme.metrics.spaceXs
                        visible: focusSpin.visualFocus
                        color: "transparent"
                        border.color: window.theme.colors.focus
                        border.width: 2
                        radius: window.theme.metrics.radiusSmall
                        z: 2
                    }
                }

                Label {
                    objectName: "breakDurationLabel"
                    Layout.fillWidth: true
                    text: qsTr("Break minutes")
                    wrapMode: Text.Wrap
                    color: window.theme.colors.mutedForeground
                    font.pixelSize: window.theme.secondarySize
                }

                SpinBox {
                    id: breakSpin
                    objectName: "breakMinutesSpin"
                    Layout.preferredWidth: Math.max(104, Math.round(104 * window.theme.textScale))
                    implicitHeight: window.buttonHeight
                    enabled: window.timer.durationsEditable
                    editable: true
                    palette.base: window.theme.colors.surface
                    palette.button: enabled ? window.theme.colors.accent : window.theme.colors.surface
                    palette.buttonText: window.theme.colors.accentForeground
                    palette.text: enabled ? window.theme.colors.foreground : window.theme.colors.mutedForeground
                    palette.mid: enabled ? window.theme.colors.border : window.theme.colors.mutedForeground
                    palette.highlight: window.theme.colors.selection
                    palette.highlightedText: window.theme.colors.selectionForeground
                    from: window.timer.minimumMinutes
                    to: window.timer.maximumMinutes
                    value: window.timer.breakMinutes
                    Accessible.name: qsTr("Break duration in minutes")
                    onValueModified: window.timer.setBreakMinutes(value)

                    Rectangle {
                        anchors.fill: parent
                        anchors.margins: -window.theme.metrics.spaceXs
                        visible: breakSpin.visualFocus
                        color: "transparent"
                        border.color: window.theme.colors.focus
                        border.width: 2
                        radius: window.theme.metrics.radiusSmall
                        z: 2
                    }
                }
            }

            Label {
                objectName: "shortcutHint"
            visible: !window.mobile
                Layout.fillWidth: true
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.Wrap
                text: qsTr("Ctrl+Return start · Ctrl+P pause · Ctrl+R reset")
                color: window.theme.colors.mutedForeground
                font.pixelSize: window.theme.secondarySize
                Accessible.name: text
            }

            Label {
                objectName: "notificationStatus"
                Layout.fillWidth: true
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.Wrap
                text: window.timer.notificationsAvailable
                    ? qsTr("System notifications: on")
                    : qsTr("System notifications unavailable · in-app completion on")
                color: window.theme.colors.mutedForeground
                font.pixelSize: window.theme.secondarySize
                Accessible.name: text
            }

            Label {
                objectName: "errorLabel"
                Layout.fillWidth: true
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.Wrap
                text: window.timer.storageError || window.timer.durationError || window.timer.notificationError
                visible: text.length > 0
                color: window.theme.colors.error
                font.pixelSize: window.theme.secondarySize
                Accessible.name: text
            }
        }
    }
}
