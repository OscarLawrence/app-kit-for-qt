pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import NativeAppKit.Controls

ThemedWindow {
    id: window

    required property Backend backend
    required property Picker picker
    readonly property bool captureReady: mark.status === Image.Ready && !backend.busy
    readonly property bool compact: width < Math.max(720, theme.bodySize * 42)
    readonly property bool inlineHistory: !compact || width >= theme.bodySize * 14
    readonly property bool blocked: backend.busy || picker.active || dismissal.visible
    property bool reading: false
    property bool allowClose: false

    minimumWidth: mobile ? 0 : 320
    minimumHeight: mobile ? 0 : 300
    visible: true
    title: backend.dirty ? qsTr("%1 • — Markdown").arg(backend.name)
                         : qsTr("%1 — Markdown").arg(backend.name)

    Binding on width {
        when: !window.mobile
        value: 960
    }
    Binding on height {
        when: !window.mobile
        value: 640
    }

    // Height of the window hidden behind the on-screen keyboard.
    readonly property var inputMethod: Qt.inputMethod
    readonly property real keyboardOverlap: {
        const keyboard = inputMethod.keyboardRectangle
        if (!mobile || !inputMethod.visible || keyboard.height <= 0)
            return 0
        // Qt 6.12 reports physical pixels on Android, and shifts the iOS
        // rectangle while it pans the window.
        const top = Qt.platform.os === "ios" ? height - keyboard.height
                                             : keyboard.y / Screen.devicePixelRatio
        return Math.max(0, height - top - SafeArea.margins.bottom)
    }

    onClosing: close => {
        // Mobile: the system Back action. The draft is kept, so leaving is safe.
        if (mobile) {
            close.accepted = !reading && !searchBar.visible
            if (searchBar.visible)
                hideFind()
            else if (reading)
                showEditor()
            return
        }
        close.accepted = allowClose
        if (!allowClose)
            backend.requestClose()
    }

    function showEditor() {
        reading = false
        editor.forceActiveFocus()
    }

    function showFind() {
        reading = false
        searchBar.visible = true
        query.forceActiveFocus()
        query.selectAll()
    }

    function findMatch(backwards: bool) {
        if (!searchBar.visible)
            showFind()
        if (query.text.length === 0)
            return
        const start = backwards ? editor.selectionStart : editor.selectionEnd
        const match = backend.find(query.text, start, backwards)
        searchStatus.text = match === -1 ? qsTr("No match") : ""
        if (match >= 0)
            editor.select(match, match + query.text.length)
    }

    function hideFind() {
        searchBar.visible = false
        searchStatus.text = ""
        showEditor()
    }

    function updatePreview() {
        if (previewPane.visible)
            preview.text = backend.preview()
    }

    function resetEditorPosition() {
        editor.cursorPosition = 0
    }

    component ActionButton: Button {
        id: action
        focusPolicy: Qt.StrongFocus
        horizontalPadding: window.compact ? 4 : 12
        implicitWidth: Math.max(44, implicitContentWidth + leftPadding + rightPadding)
        Layout.minimumHeight: Math.max(window.mobile ? window.theme.metrics.touchTarget
                                                     : window.theme.metrics.controlHeight, implicitHeight)
        readonly property bool emphasized: enabled && (checked || highlighted)
        palette.buttonText: !enabled ? window.theme.colors.mutedForeground
                                     : down ? window.theme.colors.selectionForeground
                                     : emphasized ? window.theme.colors.accentForeground : window.theme.colors.foreground
        contentItem: Label {
            text: action.text
            font: action.font
            color: action.palette.buttonText
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
        background: Rectangle {
            color: action.down ? window.theme.colors.selection
                   : action.emphasized ? window.theme.colors.accent : window.theme.colors.surface
            border.color: action.hovered ? window.theme.colors.focus : window.theme.colors.border
            radius: window.theme.metrics.radiusSmall
        }

        Rectangle {
            anchors.fill: parent
            anchors.margins: -2
            visible: action.visualFocus
            color: "transparent"
            border.color: window.theme.colors.focus
            border.width: 2
            radius: window.theme.metrics.radiusSmall
        }
    }

    Shortcut { sequences: [StandardKey.New]; enabled: !window.blocked; onActivated: window.backend.requestNew() }
    Shortcut { sequences: [StandardKey.Open]; enabled: !window.blocked; onActivated: window.backend.requestOpen() }
    Shortcut { sequences: [StandardKey.Save]; enabled: !window.blocked; onActivated: window.backend.save() }
    Shortcut { sequences: [StandardKey.SaveAs]; enabled: !window.blocked; onActivated: window.backend.saveAs() }
    Shortcut { sequences: [StandardKey.Close, StandardKey.Quit]; enabled: !window.blocked; onActivated: window.close() }
    Shortcut { sequences: [StandardKey.Find]; enabled: !window.blocked; onActivated: window.showFind() }
    Shortcut { sequences: [StandardKey.FindNext]; enabled: !window.blocked; onActivated: window.findMatch(false) }
    Shortcut { sequences: [StandardKey.FindPrevious]; enabled: !window.blocked; onActivated: window.findMatch(true) }
    Shortcut { sequence: "Escape"; enabled: searchBar.visible && !window.blocked; onActivated: window.hideFind() }

    Connections {
        target: window.backend
        function onContentsEdited() {
            searchStatus.text = ""
            if (previewPane.visible)
                previewDelay.restart()
        }
        function onDocumentReplaced() {
            window.updatePreview()
            window.showEditor()
            Qt.callLater(window.resetEditorPosition)
        }
        function onConfirmDismissal() { dismissal.open() }
        function onCloseApproved() {
            window.allowClose = true
            Qt.callLater(window.close)
        }
    }

    Timer {
        id: previewDelay
        interval: 180
        onTriggered: window.updatePreview()
    }

    Loader {
        active: window.picker.useDialogs
        sourceComponent: QtPicker {
            picker: window.picker
            parentWindow: window
            mobile: window.mobile
            documentName: window.backend.name
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: window.theme.metrics.spaceMd
        anchors.bottomMargin: window.theme.metrics.spaceMd + window.keyboardOverlap
        spacing: window.theme.metrics.spaceSm

        RowLayout {
            Layout.fillWidth: true
            spacing: window.theme.metrics.spaceSm

            Image {
                id: mark
                Layout.preferredWidth: 30
                Layout.preferredHeight: 30
                source: "icon.svg"
                sourceSize.width: 64
                sourceSize.height: 64
            }
            Label {
                Layout.fillWidth: true
                Layout.minimumWidth: 0
                text: window.backend.name
                textFormat: Text.PlainText
                elide: Text.ElideMiddle
                font.pixelSize: window.theme.titleSize
                font.weight: Font.DemiBold
                ToolTip.visible: !window.mobile && pathHover.hovered && window.backend.path.length > 0
                ToolTip.text: window.backend.path
                HoverHandler { id: pathHover }
            }
            Label {
                visible: text.length > 0
                text: window.backend.busy ? qsTr("Working…")
                      : window.backend.dirty ? (window.mobile ? qsTr("Not exported") : qsTr("Unsaved"))
                      : window.backend.path.length === 0 ? ""
                      : window.mobile ? qsTr("Exported") : qsTr("Saved")
                textFormat: Text.PlainText
                color: window.theme.colors.mutedForeground
                font.pixelSize: window.theme.secondarySize
            }
        }

        RowLayout {
            Layout.fillWidth: true
            enabled: !window.blocked

            ActionButton {
                text: qsTr("File")
                onClicked: fileMenu.open()
                Menu {
                    id: fileMenu
                    y: parent.height
                    MenuItem { text: qsTr("New"); onTriggered: window.backend.requestNew() }
                    MenuItem {
                        text: qsTr("Save As…")
                        visible: !window.mobile
                        height: visible ? implicitHeight : 0
                        onTriggered: window.backend.saveAs()
                    }
                    MenuItem {
                        text: qsTr("Undo")
                        visible: !window.inlineHistory
                        height: visible ? implicitHeight : 0
                        enabled: editor.canUndo
                        onTriggered: { editor.undo(); window.showEditor() }
                    }
                    MenuItem {
                        text: qsTr("Redo")
                        visible: !window.inlineHistory
                        height: visible ? implicitHeight : 0
                        enabled: editor.canRedo
                        onTriggered: { editor.redo(); window.showEditor() }
                    }
                    MenuSeparator {}
                    MenuItem { text: qsTr("Close"); onTriggered: window.close() }
                }
            }
            ActionButton { text: window.mobile ? qsTr("Import") : qsTr("Open"); onClicked: window.backend.requestOpen() }
            ActionButton { text: window.mobile ? qsTr("Export") : qsTr("Save"); highlighted: true; onClicked: window.backend.save() }
            Item { Layout.fillWidth: true }
            ActionButton {
                objectName: "undoButton"
                text: qsTr("Undo")
                visible: !window.compact
                enabled: editor.canUndo
                onClicked: { editor.undo(); window.showEditor() }
            }
            ActionButton {
                objectName: "redoButton"
                text: qsTr("Redo")
                visible: !window.compact
                enabled: editor.canRedo
                onClicked: { editor.redo(); window.showEditor() }
            }
            ActionButton { objectName: "findButton"; text: qsTr("Find"); onClicked: window.showFind() }
        }

        RowLayout {
            Layout.fillWidth: true
            visible: window.compact
            enabled: !window.blocked

            ActionButton {
                Layout.fillWidth: true
                text: qsTr("Editor")
                checked: !window.reading
                onClicked: window.showEditor()
            }
            ActionButton {
                objectName: "previewButton"
                Layout.fillWidth: true
                text: qsTr("Preview")
                checked: window.reading
                onClicked: {
                    searchBar.visible = false
                    window.reading = true
                    preview.forceActiveFocus()
                }
            }
            ActionButton {
                text: qsTr("Undo")
                visible: window.inlineHistory
                enabled: editor.canUndo
                onClicked: { editor.undo(); window.showEditor() }
            }
            ActionButton {
                text: qsTr("Redo")
                visible: window.inlineHistory
                enabled: editor.canRedo
                onClicked: { editor.redo(); window.showEditor() }
            }
        }

        RowLayout {
            id: searchBar
            Layout.fillWidth: true
            visible: false
            enabled: !window.blocked

            TextField {
                id: query
                objectName: "findField"
                Layout.fillWidth: true
                Layout.minimumWidth: 68
                Layout.minimumHeight: window.theme.metrics.controlHeight
                placeholderText: qsTr("Find in source")
                Accessible.name: placeholderText
                onAccepted: window.findMatch(false)
                onTextChanged: searchStatus.text = ""
            }
            ActionButton { text: qsTr("Prev"); Accessible.name: qsTr("Previous match"); onClicked: window.findMatch(true) }
            ActionButton { text: qsTr("Next"); Accessible.name: qsTr("Next match"); onClicked: window.findMatch(false) }
            ActionButton { text: qsTr("Done"); Accessible.name: qsTr("Close find"); onClicked: window.hideFind() }
        }
        Label {
            id: searchStatus
            visible: searchBar.visible && text.length > 0
            color: window.theme.colors.mutedForeground
        }
        Label {
            objectName: "fileError"
            Layout.fillWidth: true
            visible: text.length > 0
            wrapMode: Text.Wrap
            textFormat: Text.PlainText
            color: window.theme.colors.error
            text: window.backend.error
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: window.theme.metrics.spaceMd

            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.preferredWidth: 1
                visible: !window.compact || !window.reading

                Label {
                    visible: !window.compact
                    text: qsTr("MARKDOWN SOURCE")
                    font.pixelSize: window.theme.secondarySize
                    font.weight: Font.DemiBold
                    color: window.theme.colors.mutedForeground
                }
                ScrollView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    contentWidth: availableWidth
                    clip: true

                    TextArea {
                        id: editor
                        objectName: "editor"
                        focus: true
                        readOnly: window.backend.opening
                        textFormat: TextEdit.PlainText
                        wrapMode: TextEdit.Wrap
                        persistentSelection: true
                        selectByMouse: true
                        // On touch systems the edit menu can open on a tap. Close it on typing,
                        // or it covers the text and swallows the next tap.
                        onTextChanged: if (window.mobile) ContextMenu.menu?.close()
                        font.family: "monospace"
                        padding: window.theme.metrics.spaceMd
                        placeholderText: qsTr("Start writing Markdown…")
                        Accessible.name: qsTr("Markdown source")
                        Component.onCompleted: {
                            window.backend.attach(textDocument)
                            forceActiveFocus()
                        }
                        background: Rectangle {
                            color: window.theme.colors.surface
                            border.color: editor.activeFocus ? window.theme.colors.focus : window.theme.colors.border
                            radius: window.theme.metrics.radius
                        }
                    }
                }
            }
            ColumnLayout {
                id: previewPane
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.preferredWidth: 1
                visible: !window.compact || window.reading
                onVisibleChanged: if (visible) window.updatePreview()

                Label {
                    visible: !window.compact
                    text: qsTr("PREVIEW")
                    font.pixelSize: window.theme.secondarySize
                    font.weight: Font.DemiBold
                    color: window.theme.colors.mutedForeground
                }
                ScrollView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    contentWidth: availableWidth
                    clip: true

                    TextArea {
                        id: preview
                        objectName: "preview"
                        readOnly: true
                        textFormat: TextEdit.RichText
                        wrapMode: TextEdit.Wrap
                        selectByMouse: true
                        padding: window.theme.metrics.spaceLg
                        placeholderText: qsTr("Rendered Markdown appears here.")
                        Accessible.name: qsTr("Markdown preview")
                        background: Rectangle {
                            color: window.theme.colors.surface
                            border.color: preview.activeFocus ? window.theme.colors.focus : window.theme.colors.border
                            radius: window.theme.metrics.radius
                        }
                    }
                }
            }
        }
    }

    Dialog {
        id: dismissal
        objectName: "dismissal"
        anchors.centerIn: Overlay.overlay
        width: Math.min(window.width - 24, 460)
        modal: true
        focus: true
        closePolicy: Popup.CloseOnEscape
        title: qsTr("Unsaved changes")
        onOpened: keepEditing.forceActiveFocus(Qt.TabFocusReason)
        onRejected: window.backend.cancelDismissal()

        contentItem: ColumnLayout {
            spacing: window.theme.metrics.spaceMd
            Label {
                Layout.fillWidth: true
                text: (window.mobile ? qsTr("Export your changes to %1 before continuing?")
                                     : qsTr("Save your changes to %1 before continuing?")).arg(window.backend.name)
                textFormat: Text.PlainText
                wrapMode: Text.Wrap
                maximumLineCount: 4
                elide: Text.ElideRight
            }
            GridLayout {
                Layout.alignment: Qt.AlignRight
                columns: window.width < 375 && window.theme.bodySize >= 25 ? 2 : 3
                ActionButton {
                    id: keepEditing
                    objectName: "keepEditing"
                    text: qsTr("Cancel")
                    onClicked: dismissal.reject()
                }
                ActionButton {
                    objectName: "discardButton"
                    text: qsTr("Discard")
                    onClicked: { dismissal.close(); window.backend.discardAndContinue() }
                }
                ActionButton {
                    objectName: "saveBeforeDismissal"
                    text: window.mobile ? qsTr("Export") : qsTr("Save")
                    onClicked: { dismissal.close(); window.backend.saveAndContinue() }
                }
            }
        }
    }
}
