import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import CardHQ
import "../components"

Item {
    id: delegateRoot
    width: 210
    height: 110
    z: dragArea.drag.active ? 2 : 0

    property string cardId: ""
    property string cardType: ""
    property int visibleOrderIndex: -1
    property string aliasText: ""
    property string groupNameText: ""
    property string primaryTextContent: ""
    property color accentHex: "#64748b"
    property string pathTargetKind: "directory"
    property bool brokenTarget: false
    property string iconKey: ""
    property bool useShellIcon: false
    property bool hovered: mouseArea.containsMouse

    signal dragStarted(string cardId, string cardType, int visibleOrderIndex)
    signal dragMoved(real sceneX, real sceneY)
    signal dragReleased()

    Rectangle {
        id: cardRoot
        x: 0
        y: 0
        width: parent.width
        height: parent.height
        radius: 10
        color: mouseArea.containsMouse ? AppTheme.cardHoverBg : AppTheme.cardBg
        border.color: dragArea.drag.active ? AppTheme.accentBlue : AppTheme.borderDefault
        border.width: dragArea.drag.active ? 2 : 1
        opacity: dragArea.drag.active ? 0.7 : 1.0

        Drag.active: dragArea.drag.active
        Drag.source: cardRoot
        Drag.hotSpot.x: width / 2
        Drag.hotSpot.y: height / 2

        Behavior on scale { NumberAnimation { duration: 160; easing.type: Easing.OutBack } }
        scale: mouseArea.pressed ? 0.985 : (mouseArea.containsMouse ? 1.015 : 1.0)

        ToolTip {
            visible: mouseArea.containsMouse && delegateRoot.primaryTextContent.length > 0
            delay: 450

            contentItem: Text {
                text: delegateRoot.primaryTextContent
                color: AppTheme.textPrimary
                font.pixelSize: 12
            }

            background: Rectangle {
                color: AppTheme.panelSurface
                opacity: 0.85
                radius: 6
                border.color: AppTheme.borderDefault
                border.width: 1
            }
        }

        Rectangle {
            width: parent.width
            height: 5
            color: delegateRoot.accentHex
            anchors.top: parent.top
            radius: 10

            Rectangle {
                width: parent.width
                height: 5
                color: delegateRoot.accentHex
                anchors.bottom: parent.bottom
            }
        }

        MouseArea {
            id: mouseArea
            anchors.fill: parent
            hoverEnabled: true
            cursorShape: Qt.PointingHandCursor
            onClicked: ShellFacade.activateCard(delegateRoot.cardId, delegateRoot.cardType)
        }

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 12
            spacing: 0

            RowLayout {
                Layout.fillWidth: true
                spacing: 6

                Item {
                    Layout.preferredWidth: 34
                    Layout.preferredHeight: 34
                    Layout.alignment: Qt.AlignTop

                    Label {
                        anchors.centerIn: parent
                        visible: delegateRoot.cardType !== "path" || !delegateRoot.useShellIcon
                        text: delegateRoot.cardType === "path"
                            ? (delegateRoot.brokenTarget
                                ? "\u26a0"
                                : (delegateRoot.pathTargetKind === "file" ? "\ud83d\udcc4" : "\ud83d\udcc1"))
                            : "\ud83d\udcc4"
                        font.pixelSize: 34
                        color: delegateRoot.brokenTarget ? "#f59e0b" : AppTheme.textSecondary
                    }

                    Image {
                        anchors.fill: parent
                        visible: delegateRoot.cardType === "path" && delegateRoot.useShellIcon && delegateRoot.iconKey !== ""
                        source: visible ? "image://shellicons/" + delegateRoot.iconKey : ""
                        sourceSize.width: 32
                        sourceSize.height: 32
                        fillMode: Image.PreserveAspectFit
                        smooth: true
                    }
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4

                    Label {
                        Layout.fillWidth: true
                        text: delegateRoot.aliasText
                        font.pixelSize: 15
                        font.bold: true
                        color: AppTheme.textPrimary
                        elide: Text.ElideRight
                    }

                    Rectangle {
                        visible: delegateRoot.groupNameText !== ""
                            && delegateRoot.groupNameText !== "General"
                            && delegateRoot.groupNameText !== "All"
                        color: AppTheme.btnSecondaryFill
                        radius: 4
                        implicitWidth: groupLabel.implicitWidth + 12
                        implicitHeight: 20

                        Label {
                            id: groupLabel
                            anchors.centerIn: parent
                            text: delegateRoot.groupNameText === "General" ? "All" : delegateRoot.groupNameText
                            font.pixelSize: 10
                            color: AppTheme.textSecondary
                        }
                    }
                }
            }

            Item { Layout.fillHeight: true }

            RowLayout {
                Layout.fillWidth: true
                Layout.preferredHeight: 24

                Item {
                    width: 24
                    height: 24

                    Label {
                        anchors.centerIn: parent
                        text: "\u2630"
                        color: AppTheme.textSecondary
                    }

                    MouseArea {
                        id: dragArea
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: pressed ? Qt.ClosedHandCursor : Qt.OpenHandCursor
                        drag.target: cardRoot
                        onPressed: function(mouse) {
                            mouse.accepted = true
                            delegateRoot.dragStarted(delegateRoot.cardId, delegateRoot.cardType, delegateRoot.visibleOrderIndex)
                        }
                        onPositionChanged: function(mouse) {
                            if (!pressed) {
                                return
                            }

                            var point = dragArea.mapToItem(null, mouse.x, mouse.y)
                            delegateRoot.dragMoved(point.x, point.y)
                        }
                        onReleased: function(mouse) {
                            var point = dragArea.mapToItem(null, mouse.x, mouse.y)
                            delegateRoot.dragMoved(point.x, point.y)
                            delegateRoot.dragReleased()
                            cardRoot.x = 0
                            cardRoot.y = 0
                        }
                        onCanceled: {
                            delegateRoot.dragReleased()
                            cardRoot.x = 0
                            cardRoot.y = 0
                        }
                    }
                }

                Item { Layout.fillWidth: true }

                StyledButton {
                    text: "Edit"
                    font.pixelSize: 11
                    implicitWidth: 46
                    implicitHeight: 24
                    onClicked: ShellFacade.openEditCardDialog(delegateRoot.cardId, delegateRoot.cardType)
                }

                StyledButton {
                    text: "Delete"
                    isDanger: true
                    font.pixelSize: 11
                    implicitWidth: 50
                    implicitHeight: 24
                    onClicked: ShellFacade.deleteCard(delegateRoot.cardId, delegateRoot.cardType)
                }
            }
        }

    }
}
