pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Dialogs
import QtQuick.Layouts
import NativeAppKit.Controls

ThemedWindow {
    id: window

    required property Backend backend
    readonly property bool compact: width < 480
    property bool previewPage: false
    readonly property bool captureReady: mark.status === Image.Ready
        && (previewImage.source.toString().length === 0
            || previewImage.status === Image.Ready
            || previewImage.status === Image.Error)

    width: 960
    height: 640
    minimumWidth: 320
    minimumHeight: 300
    visible: true
    title: qsTr("Image Converter")

    function statusText(status: string): string {
        if (status === "converting")
            return qsTr("Converting…")
        if (status === "done")
            return qsTr("Done")
        if (status === "failed")
            return qsTr("Failed")
        if (status === "skipped")
            return qsTr("Cancelled")
        return qsTr("Ready")
    }

    component OptionSpinBox: SpinBox {
        id: spin

        width: window.compact ? 108 : implicitWidth
        palette.disabled.button: window.theme.colors.surface
        palette.disabled.text: window.theme.colors.mutedForeground
        palette.disabled.mid: window.theme.colors.border

        Binding {
            target: spin.up.indicator
            property: "width"
            value: 24
            when: window.compact
        }
        Binding {
            target: spin.down.indicator
            property: "width"
            value: 24
            when: window.compact
        }
    }

    function statusColor(status: string): color {
        if (status === "done")
            return window.theme.colors.success
        if (status === "failed")
            return window.theme.colors.error
        if (status === "skipped")
            return window.theme.colors.warning
        if (status === "converting")
            return window.theme.colors.accent
        return window.theme.colors.mutedForeground
    }

    component ActionButton: Button {
        id: action
        focusPolicy: Qt.StrongFocus
        horizontalPadding: window.compact ? 4 : 12
        implicitWidth: Math.max(44, implicitContentWidth + leftPadding + rightPadding)
        Layout.minimumHeight: Math.max(window.theme.metrics.controlHeight, implicitHeight)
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

    Shortcut { sequences: [StandardKey.Open]; enabled: !window.backend.busy; onActivated: openDialog.open() }

    FileDialog {
        id: openDialog
        objectName: "openDialog"
        title: qsTr("Open Images")
        fileMode: FileDialog.OpenFiles
        nameFilters: [qsTr("Images (*.png *.jpg *.jpeg *.webp *.bmp *.gif *.tif *.tiff)"), qsTr("All files (*)")]
        onAccepted: window.backend.addUrls(selectedFiles)
    }

    FolderDialog {
        id: folderDialog
        objectName: "folderDialog"
        title: qsTr("Choose Output Folder")
        onAccepted: window.backend.setOutputDirectory(selectedFolder)
    }

    DropArea {
        anchors.fill: parent
        onDropped: drop => {
            window.backend.addUrls(drop.urls)
            drop.accept()
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: window.theme.metrics.spaceMd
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
                text: window.title
                textFormat: Text.PlainText
                elide: Text.ElideRight
                font.pixelSize: window.theme.titleSize
                font.weight: Font.DemiBold
            }
            Label {
                objectName: "progressLabel"
                text: window.backend.busy ? window.backend.progressText : ""
                visible: window.backend.busy
                textFormat: Text.PlainText
                color: window.theme.colors.mutedForeground
                font.pixelSize: window.theme.secondarySize
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: window.theme.metrics.spaceSm

            ActionButton {
                objectName: "openButton"
                text: qsTr("Open")
                enabled: !window.backend.busy
                Accessible.name: qsTr("Open images")
                onClicked: openDialog.open()
            }
            ActionButton {
                objectName: "convertButton"
                text: window.backend.actionText
                highlighted: true
                enabled: window.backend.canConvert
                onClicked: window.backend.start()
            }
            ActionButton {
                objectName: "cancelButton"
                text: qsTr("Cancel")
                visible: window.backend.busy
                enabled: window.backend.busy
                onClicked: window.backend.cancel()
            }
            Item {
                Layout.fillWidth: true
                Layout.minimumWidth: 0
            }
            ProgressBar {
                id: progressBar
                objectName: "progressBar"
                Layout.fillWidth: true
                Layout.minimumWidth: 48
                Layout.maximumWidth: 160
                Layout.preferredHeight: window.theme.metrics.spaceSm
                visible: window.backend.busy
                from: 0
                to: 1
                value: window.backend.progress
                Accessible.name: qsTr("Conversion progress")
                background: Rectangle {
                    color: window.theme.colors.surface
                    border.color: window.theme.colors.border
                    radius: window.theme.metrics.radiusSmall
                }
                contentItem: Item {
                    Rectangle {
                        width: progressBar.visualPosition * parent.width
                        height: parent.height
                        color: window.theme.colors.accent
                        radius: window.theme.metrics.radiusSmall
                    }
                }
            }
        }

        Flow {
            Layout.fillWidth: true
            spacing: window.compact ? window.theme.metrics.spaceXs : window.theme.metrics.spaceSm
            enabled: !window.backend.busy

            Row {
                spacing: window.theme.metrics.spaceXs
                Label {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Format")
                    color: window.theme.colors.mutedForeground
                }
                ComboBox {
                    id: formatCombo
                    objectName: "formatCombo"
                    width: window.compact ? 76 : Math.max(96, implicitWidth)
                    model: window.backend.formats
                    currentIndex: window.backend.formats.indexOf(window.backend.format)
                    palette.disabled.button: window.theme.colors.surface
                    palette.disabled.buttonText: window.theme.colors.mutedForeground
                    Accessible.name: qsTr("Output format")
                    onActivated: window.backend.format = window.backend.formats[currentIndex]
                }
            }

            Row {
                spacing: window.theme.metrics.spaceXs
                Label {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Quality")
                    color: window.theme.colors.mutedForeground
                }
                OptionSpinBox {
                    id: qualitySpin
                    objectName: "qualitySpin"
                    from: 1
                    to: 100
                    value: window.backend.quality
                    Accessible.name: qsTr("Quality")
                    onValueModified: window.backend.quality = value
                }
            }

            Row {
                spacing: window.theme.metrics.spaceXs
                Label {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Max size")
                    color: window.theme.colors.mutedForeground
                }
                OptionSpinBox {
                    id: widthSpin
                    objectName: "maxWidthSpin"
                    from: 0
                    to: 20000
                    stepSize: 100
                    value: window.backend.maxWidth
                    Accessible.name: qsTr("Maximum width")
                    onValueModified: window.backend.maxWidth = value
                }
                Label {
                    anchors.verticalCenter: parent.verticalCenter
                    text: "×"
                    color: window.theme.colors.mutedForeground
                }
                OptionSpinBox {
                    id: heightSpin
                    objectName: "maxHeightSpin"
                    from: 0
                    to: 20000
                    stepSize: 100
                    value: window.backend.maxHeight
                    Accessible.name: qsTr("Maximum height")
                    onValueModified: window.backend.maxHeight = value
                }
            }

            Row {
                spacing: window.theme.metrics.spaceXs
                ActionButton {
                    objectName: "outputButton"
                    text: qsTr("Output: %1").arg(window.backend.outputLabel)
                    Accessible.name: qsTr("Choose output folder")
                    onClicked: folderDialog.open()
                }
                ActionButton {
                    objectName: "sourceOutputButton"
                    visible: window.backend.outputDir.length > 0
                    text: qsTr("Use source")
                    Accessible.name: qsTr("Write next to each source file")
                    onClicked: window.backend.clearOutputDirectory()
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            visible: window.compact
            enabled: !window.backend.busy

            ActionButton {
                objectName: "filesToggle"
                Layout.fillWidth: true
                text: qsTr("Files")
                checked: !window.previewPage
                onClicked: window.previewPage = false
            }
            ActionButton {
                objectName: "previewToggle"
                Layout.fillWidth: true
                text: qsTr("Preview")
                checked: window.previewPage
                onClicked: window.previewPage = true
            }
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

        Label {
            objectName: "summary"
            Layout.fillWidth: true
            visible: text.length > 0
            wrapMode: Text.Wrap
            maximumLineCount: 2
            elide: Text.ElideRight
            textFormat: Text.PlainText
            color: window.theme.colors.mutedForeground
            text: window.backend.summary
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: window.theme.metrics.spaceMd

            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.preferredWidth: 3
                visible: !window.compact || !window.previewPage

                ListView {
                    id: inputsList
                    objectName: "inputsList"
                    anchors.fill: parent
                    visible: window.backend.inputs.length > 0
                    clip: true
                    activeFocusOnTab: true
                    keyNavigationEnabled: true
                    Accessible.role: Accessible.List
                    Accessible.name: qsTr("Input files")
                    spacing: window.theme.metrics.spaceXs
                    model: window.backend.inputs
                    delegate: Rectangle {
                        id: inputRow
                        required property var modelData
                        width: inputsList.width
                        height: layout.implicitHeight + 2 * window.theme.metrics.spaceXs
                        color: window.theme.colors.surface
                        readonly property bool keyboardCurrent: inputsList.activeFocus && ListView.isCurrentItem
                        border.width: keyboardCurrent ? 2 : 1
                        border.color: keyboardCurrent || inputRow.modelData.status === "converting"
                                      ? window.theme.colors.focus : window.theme.colors.border
                        radius: window.theme.metrics.radiusSmall

                        ColumnLayout {
                            id: layout
                            anchors.fill: parent
                            anchors.margins: window.theme.metrics.spaceXs
                            spacing: 2

                            RowLayout {
                                Layout.fillWidth: true
                                spacing: window.theme.metrics.spaceXs

                                Label {
                                    Layout.fillWidth: true
                                    Layout.minimumWidth: 0
                                    text: inputRow.modelData.name
                                    textFormat: Text.PlainText
                                    elide: Text.ElideMiddle
                                }
                                Label {
                                    text: window.statusText(inputRow.modelData.status)
                                    color: window.statusColor(inputRow.modelData.status)
                                    font.pixelSize: window.theme.secondarySize
                                }
                            }
                            Label {
                                Layout.fillWidth: true
                                visible: text.length > 0
                                text: inputRow.modelData.detail
                                textFormat: Text.PlainText
                                wrapMode: Text.Wrap
                                maximumLineCount: 2
                                elide: Text.ElideRight
                                color: inputRow.modelData.status === "failed"
                                       ? window.theme.colors.error : window.theme.colors.mutedForeground
                                font.pixelSize: window.theme.secondarySize
                            }
                        }
                    }
                }

                Label {
                    objectName: "emptyHint"
                    anchors.centerIn: parent
                    width: Math.min(parent.width, 360)
                    visible: window.backend.inputs.length === 0
                    horizontalAlignment: Text.AlignHCenter
                    wrapMode: Text.Wrap
                    text: qsTr("Drop images here, or choose Open.")
                    color: window.theme.colors.mutedForeground
                }
            }

            ColumnLayout {
                id: previewPane
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.preferredWidth: 2
                visible: !window.compact || window.previewPage
                spacing: window.theme.metrics.spaceXs

                Label {
                    text: qsTr("PREVIEW")
                    font.pixelSize: window.theme.secondarySize
                    font.weight: Font.DemiBold
                    color: window.theme.colors.mutedForeground
                }
                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    color: window.theme.colors.surface
                    border.color: window.theme.colors.border
                    radius: window.theme.metrics.radius

                    Image {
                        id: previewImage
                        objectName: "previewImage"
                        anchors.fill: parent
                        anchors.margins: window.theme.metrics.spaceSm
                        source: window.backend.previewUrl
                        sourceSize.width: 1024
                        sourceSize.height: 1024
                        fillMode: Image.PreserveAspectFit
                        asynchronous: true
                        Accessible.name: qsTr("Image preview")
                    }
                    Label {
                        anchors.centerIn: parent
                        visible: previewImage.source.toString().length === 0 || previewImage.status === Image.Error
                        text: qsTr("No preview")
                        color: window.theme.colors.mutedForeground
                    }
                }
                Label {
                    objectName: "previewInfo"
                    Layout.fillWidth: true
                    text: window.backend.previewInfo
                    textFormat: Text.PlainText
                    elide: Text.ElideMiddle
                    color: window.theme.colors.mutedForeground
                    font.pixelSize: window.theme.secondarySize
                }
            }
        }
    }
}
