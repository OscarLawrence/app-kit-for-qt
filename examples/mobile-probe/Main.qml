pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Dialogs
import QtQuick.Layouts
import NativeAppKit.Controls

ThemedWindow {
    id: window

    required property Probe probe
    readonly property bool captureReady: true
    readonly property string statusText: {
        switch (probe.status) {
        case Probe.Status.DraftSaved: return qsTr("Draft saved")
        case Probe.Status.Imported: return qsTr("Imported")
        case Probe.Status.Exported: return qsTr("Exported")
        case Probe.Status.Cancelled: return qsTr("Cancelled")
        case Probe.Status.ReminderPending: return qsTr("Waiting for permission")
        case Probe.Status.ReminderScheduled: return qsTr("Reminder scheduled")
        case Probe.Status.ReminderDenied: return qsTr("Notifications are off. Your note is unaffected.")
        case Probe.Status.ReminderCancelled: return qsTr("Reminder cancelled")
        }
        return ""
    }

    minimumWidth: mobile ? 0 : 320
    minimumHeight: mobile ? 0 : 360
    title: qsTr("Probe")

    Binding on width {
        when: !window.mobile
        value: 720
    }
    Binding on height {
        when: !window.mobile
        value: 480
    }

    // The system Back action arrives as a close request.
    onClosing: close => close.accepted = !panes.back()

    component ActionButton: Button {
        id: action
        Layout.fillWidth: true
        Layout.minimumHeight: Math.max(window.theme.metrics.touchTarget, implicitHeight)
        focusPolicy: Qt.StrongFocus
        opacity: enabled ? 1 : 0.5
        Accessible.name: text

        Rectangle {
            anchors.fill: parent
            anchors.margins: -window.theme.metrics.spaceXs
            visible: action.visualFocus
            color: "transparent"
            border.color: window.theme.colors.focus
            border.width: 2
            radius: window.theme.metrics.radiusSmall
        }
    }

    component Notice: Label {
        Layout.fillWidth: true
        // Qt's iOS accessibility tree does not pick up a label that only gains
        // text later; showing it then does.
        visible: text.length > 0
        wrapMode: Text.Wrap
        textFormat: Text.PlainText
        horizontalAlignment: Text.AlignLeft
    }

    function exportNote() {
        // Android pre-fills the document name from the selected file's name.
        if (Qt.platform.os === "android")
            exportDialog.selectedFile = "file:///note.txt"
        exportDialog.open()
    }

    Shortcut { sequences: [StandardKey.Open]; enabled: !window.probe.busy; onActivated: importButton.clicked() }
    Shortcut { sequences: [StandardKey.SaveAs, StandardKey.Save]; enabled: !window.probe.busy; onActivated: window.exportNote() }

    FileDialog {
        id: importDialog
        fileMode: FileDialog.OpenFile
        nameFilters: [qsTr("Text files (*.txt)")]
        onAccepted: window.probe.importDocument(selectedFile)
        onRejected: window.probe.cancelled()
    }

    FileDialog {
        id: exportDialog
        fileMode: FileDialog.SaveFile
        nameFilters: [qsTr("Text files (*.txt)")]
        defaultSuffix: "txt"
        onAccepted: window.probe.exportDocument(selectedFile)
        onRejected: window.probe.cancelled()
    }

    Dialog {
        id: replaceDialog
        objectName: "replaceDialog"
        anchors.centerIn: Overlay.overlay
        width: Math.min(window.width - 32, 420)
        modal: true
        title: qsTr("Replace the note?")
        onAccepted: importDialog.open()
        footer: RowLayout {
            spacing: window.theme.metrics.spaceSm

            ActionButton {
                Layout.margins: window.theme.metrics.spaceMd
                text: qsTr("Cancel")
                onClicked: replaceDialog.reject()
            }
            ActionButton {
                objectName: "replaceButton"
                Layout.margins: window.theme.metrics.spaceMd
                text: qsTr("Replace")
                onClicked: replaceDialog.accept()
            }
        }

        contentItem: ColumnLayout {
            Notice {
                text: qsTr("Importing replaces text that has not been exported.")
            }
        }
    }

    AdaptivePanes {
        id: panes
        objectName: "panes"
        anchors.fill: parent
        theme: window.theme
        firstTitle: qsTr("Note")
        secondTitle: qsTr("Services")

        first: AdaptivePage {
            objectName: "notePage"
            theme: window.theme
            Layout.fillWidth: true
            Layout.fillHeight: true

            Label {
                text: window.title
                font.pixelSize: window.theme.titleSize
                font.weight: Font.DemiBold
            }
            TextArea {
                id: editor
                objectName: "editor"
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.minimumHeight: Math.max(120, implicitHeight)
                text: window.probe.note
                readOnly: window.probe.busy
                textFormat: TextEdit.PlainText
                wrapMode: TextEdit.Wrap
                padding: window.theme.metrics.spaceMd
                placeholderText: qsTr("Write a note…")
                Accessible.name: qsTr("Note text")
                onTextChanged: window.probe.note = text
                background: Rectangle {
                    color: window.theme.colors.surface
                    border.color: editor.activeFocus ? window.theme.colors.focus : window.theme.colors.border
                    radius: window.theme.metrics.radius
                }

                Connections {
                    target: window.probe
                    function onNoteChanged() {
                        if (editor.text !== window.probe.note)
                            editor.text = window.probe.note
                    }
                }
            }
            Notice {
                objectName: "noteStatus"
                text: window.probe.error.length > 0 ? window.probe.error : window.statusText
                color: window.probe.error.length > 0 ? window.theme.colors.error
                                                     : window.theme.colors.mutedForeground
                font.pixelSize: window.theme.secondarySize
            }
        }

        second: AdaptivePage {
            objectName: "servicesPage"
            theme: window.theme
            Layout.fillWidth: true
            Layout.fillHeight: true

            Notice {
                text: window.probe.unexported ? qsTr("This note has not been exported.")
                                              : qsTr("Nothing to export.")
            }
            ActionButton {
                id: importButton
                objectName: "importButton"
                text: qsTr("Import…")
                enabled: !window.probe.busy
                onClicked: {
                    if (window.probe.unexported)
                        replaceDialog.open()
                    else
                        importDialog.open()
                }
            }
            ActionButton {
                objectName: "exportButton"
                text: qsTr("Export…")
                enabled: !window.probe.busy
                onClicked: window.exportNote()
            }
            ActionButton {
                objectName: "remindButton"
                text: qsTr("Remind me shortly")
                enabled: window.probe.remindersAvailable
                onClicked: window.probe.remind(10, qsTr("Probe"), qsTr("Your note is waiting."))
            }
            ActionButton {
                objectName: "cancelReminderButton"
                text: qsTr("Cancel reminder")
                enabled: window.probe.remindersAvailable
                onClicked: window.probe.cancelReminder()
            }
            Notice {
                visible: !window.probe.remindersAvailable
                text: qsTr("Reminders are not available on this platform.")
                color: window.theme.colors.mutedForeground
            }
            Notice {
                objectName: "serviceStatus"
                text: window.probe.error.length > 0 ? window.probe.error : window.statusText
                color: window.probe.error.length > 0 ? window.theme.colors.error
                                                     : window.theme.colors.mutedForeground
            }
            Item { Layout.fillHeight: true }
        }
    }
}
