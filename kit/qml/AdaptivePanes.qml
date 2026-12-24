pragma ComponentBehavior: Bound
import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

// Two views side by side when wide, or one at a time behind tabs when compact.
// Both stay loaded, so their state survives rotation and resizing.
ColumnLayout {
    id: panes

    required property Theme theme
    required property string firstTitle
    required property string secondTitle
    property alias first: firstSlot.data
    property alias second: secondSlot.data
    property int currentPane: 0
    property real compactWidth: theme.bodySize * 40
    readonly property bool compact: width < compactWidth

    // For the system Back action: true if it returned to the first pane.
    function back(): bool {
        if (!compact || currentPane === 0)
            return false
        currentPane = 0
        return true
    }

    component PaneTab: AbstractButton {
        id: tab

        required property int pane

        Layout.fillWidth: true
        Layout.preferredWidth: 1
        Layout.minimumHeight: Math.max(panes.theme.metrics.touchTarget, implicitHeight)
        focusPolicy: Qt.StrongFocus
        checked: panes.currentPane === pane
        Accessible.role: Accessible.PageTab
        Accessible.name: text
        onClicked: panes.currentPane = pane

        contentItem: Label {
            text: tab.text
            color: tab.checked ? panes.theme.colors.foreground : panes.theme.colors.mutedForeground
            font.weight: tab.checked ? Font.DemiBold : Font.Normal
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            wrapMode: Text.Wrap
        }
        background: Rectangle {
            color: "transparent"
            border.color: panes.theme.colors.focus
            border.width: tab.visualFocus ? 2 : 0

            Rectangle {
                anchors.bottom: parent.bottom
                width: parent.width
                height: tab.checked ? 3 : 1
                color: tab.checked ? panes.theme.colors.accent : panes.theme.colors.border
            }
        }
    }

    spacing: 0

    RowLayout {
        Layout.fillWidth: true
        visible: panes.compact
        spacing: 0

        PaneTab { objectName: "firstTab"; pane: 0; text: panes.firstTitle }
        PaneTab { objectName: "secondTab"; pane: 1; text: panes.secondTitle }
    }

    RowLayout {
        Layout.fillWidth: true
        Layout.fillHeight: true
        spacing: 0

        ColumnLayout {
            id: firstSlot
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredWidth: 1
            visible: !panes.compact || panes.currentPane === 0
        }
        ColumnLayout {
            id: secondSlot
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredWidth: 1
            visible: !panes.compact || panes.currentPane === 1
        }
    }
}
