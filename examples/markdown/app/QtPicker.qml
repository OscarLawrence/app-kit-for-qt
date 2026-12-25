import QtQuick
import QtQuick.Dialogs

FileDialog {
    id: dialog
    required property Picker picker
    required property bool mobile
    required property string documentName
    objectName: "qtFileDialog"

    title: fileMode === FileDialog.SaveFile ? qsTr("Save Markdown As") : qsTr("Open Markdown")
    defaultSuffix: "md"
    // Mobile providers filter by MIME type, which Markdown often lacks.
    nameFilters: mobile ? [qsTr("All files (*)")]
        : [qsTr("Markdown and text (*.md *.markdown *.txt)"), qsTr("All files (*)")]
    options: FileDialog.DontConfirmOverwrite
    onAccepted: picker.resolve(selectedFile)
    onRejected: picker.resolve()

    Connections {
        target: dialog.picker
        function onRequested(saving) {
            dialog.fileMode = saving ? FileDialog.SaveFile : FileDialog.OpenFile
            // Android and iOS pre-fill the document name from the selected file.
            if (dialog.mobile && saving)
                dialog.selectedFile = "file:///" + encodeURIComponent(dialog.documentName)
            dialog.open()
            if (!dialog.visible)
                dialog.picker.unavailable()
        }
    }
}
