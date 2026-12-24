import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

ApplicationWindow {
    id: window

    required property Counter counter

    visible: true
    width: 520
    height: 416
    minimumWidth: 320
    minimumHeight: 336
    title: qsTr("Counter")

    palette.window: "#111820"
    palette.windowText: "#f2f6fa"
    palette.button: "#8de1eb"
    palette.buttonText: "#101c24"
    palette.mid: "#b3eef5"
    palette.highlight: "#ffce75"

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 16

        RowLayout {
            spacing: 12

            Image {
                objectName: "counterMark"
                Layout.preferredWidth: 32
                Layout.preferredHeight: 32
                source: "counter.svg"
                sourceSize.width: 64
                sourceSize.height: 64
            }

            Label {
                text: window.title
                font.pixelSize: 20
                font.weight: Font.DemiBold
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "#1b2632"
            border.color: "#435566"
            radius: 8

            ColumnLayout {
                anchors.centerIn: parent
                width: parent.width - 32
                spacing: 8

                Label {
                    Layout.fillWidth: true
                    horizontalAlignment: Text.AlignHCenter
                    text: qsTr("Total count")
                    color: "#b9cad8"
                    font.pixelSize: 14
                }

                Label {
                    objectName: "countLabel"
                    Layout.fillWidth: true
                    Layout.preferredHeight: Math.ceil(font.pixelSize * 1.2)
                    verticalAlignment: Text.AlignVCenter
                    horizontalAlignment: Text.AlignHCenter
                    text: Number(window.counter.count).toLocaleString(Qt.locale(), "f", 0)
                    Accessible.name: qsTr("Total count: %1").arg(text)
                    font.pixelSize: 76
                    font.weight: Font.DemiBold
                    fontSizeMode: Text.Fit
                    minimumPixelSize: 16
                }
            }
        }

        Button {
            objectName: "countButton"
            Layout.fillWidth: true
            Layout.minimumHeight: 44
            focusPolicy: Qt.StrongFocus
            text: qsTr("Count")
            font.pixelSize: 16
            font.weight: Font.DemiBold
            onClicked: window.counter.increment()
        }

        Label {
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            text: qsTr("Tab to focus · Space to count")
            color: "#b9cad8"
            font.pixelSize: 13
        }
    }
}
