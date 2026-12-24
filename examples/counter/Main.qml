import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import NativeAppKit.Controls

ThemedWindow {
    id: window

    required property Counter counter
    readonly property bool mobile: Qt.platform.os === "android" || Qt.platform.os === "ios"
    readonly property bool ios: Qt.platform.os === "ios"
    readonly property bool captureReady: mark.status === Image.Ready

    // iOS draws edge to edge under the status bar and home indicator; the
    // window background fills the surface and contentItem keeps safe-area padding.
    Binding {
        target: window
        property: "flags"
        when: window.ios
        value: Qt.Window | Qt.ExpandedClientAreaHint | Qt.NoTitleBarBackgroundHint
    }

    visibility: mobile ? Window.Maximized : Window.Windowed
    minimumWidth: mobile ? 0 : 320
    minimumHeight: mobile ? 0 : Math.max(336, Math.ceil(column.implicitHeight + 2 * theme.metrics.spaceXl))
    title: qsTr("Counter")

    Binding on width {
        when: !window.mobile
        value: 520
    }

    Binding on height {
        when: !window.mobile
        value: 416
    }

    ColumnLayout {
        id: column

        anchors.fill: parent
        anchors.margins: window.theme.metrics.spaceXl
        spacing: window.theme.metrics.spaceLg

        RowLayout {
            Layout.fillWidth: true
            spacing: window.theme.metrics.spaceMd

            Image {
                id: mark
                objectName: "counterMark"
                Layout.preferredWidth: window.theme.metrics.spaceXxl
                Layout.preferredHeight: window.theme.metrics.spaceXxl
                source: "counter.svg"
                sourceSize.width: 64
                sourceSize.height: 64
            }

            Label {
                objectName: "heading"
                Layout.fillWidth: true
                text: window.title
                wrapMode: Text.Wrap
                font.pixelSize: window.theme.titleSize
                font.weight: Font.DemiBold
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.minimumHeight: tally.implicitHeight + 2 * window.theme.metrics.spaceMd
            color: window.theme.colors.surface
            border.color: window.theme.colors.border
            radius: window.theme.metrics.radius

            ColumnLayout {
                id: tally

                anchors.centerIn: parent
                width: parent.width - window.theme.metrics.spaceXxl
                spacing: window.theme.metrics.spaceSm

                Label {
                    Layout.fillWidth: true
                    horizontalAlignment: Text.AlignHCenter
                    wrapMode: Text.Wrap
                    text: qsTr("Total count")
                    color: window.theme.colors.mutedForeground
                    font.pixelSize: window.theme.secondarySize
                }

                Label {
                    objectName: "countLabel"
                    Layout.fillWidth: true
                    Layout.preferredHeight: Math.ceil(font.pixelSize * 1.2)
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    text: Number(window.counter.count).toLocaleString(Qt.locale(), "f", 0)
                    Accessible.name: qsTr("Total count: %1").arg(text)
                    font.pixelSize: Math.round(76 * window.theme.textScale)
                    font.weight: Font.DemiBold
                    fontSizeMode: Text.Fit
                    minimumPixelSize: 16
                }
            }
        }

        Button {
            id: countButton
            objectName: "countButton"
            Layout.fillWidth: true
            Layout.minimumHeight: Math.max(window.mobile ? 48 : 0, window.theme.metrics.controlHeight, implicitHeight)
            focusPolicy: Qt.StrongFocus
            text: qsTr("Count")
            Accessible.name: qsTr("Count")
            font.pixelSize: window.theme.bodySize
            font.weight: Font.DemiBold
            scale: down ? 0.99 : 1
            onClicked: window.counter.increment()

            Rectangle {
                anchors.fill: parent
                anchors.margins: -window.theme.metrics.spaceXs
                visible: countButton.visualFocus
                color: "transparent"
                border.color: window.theme.colors.focus
                border.width: 2
                radius: window.theme.metrics.radiusSmall
            }
        }

        Label {
            objectName: "keyboardHint"
            visible: !window.mobile
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
            text: qsTr("Tab to focus · Space to count")
            color: window.theme.colors.mutedForeground
            font.pixelSize: window.theme.secondarySize
        }
    }
}
