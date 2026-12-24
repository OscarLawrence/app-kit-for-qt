import QtQuick
import QtQuick.Dialogs

FileDialog {
    id: dialog
    required property Picker picker
    objectName: "qtFileDialog"

    title: fileMode === FileDialog.SaveFile ? qsTr("Save Markdown As") : qsTr("Open Markdown")
    defaultSuffix: "md"
    nameFilters: [qsTr("Markdown and text (*.md *.markdown *.txt)"), qsTr("All files (*)")]
    options: FileDialog.DontConfirmOverwrite
    onAccepted: picker.resolve(selectedFile)
    onRejected: picker.resolve()

    Connections {
        target: dialog.picker
        function onRequested(saving) {
            dialog.fileMode = saving ? FileDialog.SaveFile : FileDialog.OpenFile
            dialog.open()
            if (!dialog.visible)
                dialog.picker.unavailable()
        }
    }
}
