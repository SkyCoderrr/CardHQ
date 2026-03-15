import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import CardHQ
import "../components"

Rectangle {
    color: AppTheme.panelSurface

    Rectangle {
        width: 1
        height: parent.height
        anchors.right: parent.right
        color: AppTheme.borderDefault
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 4

        Label {
            text: "CardHQ"
            font.pixelSize: 18
            font.bold: true
            color: AppTheme.textPrimary
            Layout.bottomMargin: 24
        }

        Repeater {
            model: ["all", "snippet", "path"]
            delegate: Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 36
                radius: 6
                color: ShellFacade.activeView === modelData ? Qt.rgba(59/255, 130/255, 246/255, 0.15) : (viewMouse.containsMouse ? AppTheme.btnSecondaryHover : "transparent")
                scale: viewMouse.pressed ? 0.97 : 1.0

                Behavior on color { ColorAnimation { duration: 150 } }
                Behavior on scale { NumberAnimation { duration: 100; easing.type: Easing.OutCubic } }

                Label {
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.left: parent.left
                    anchors.leftMargin: 12
                    text: modelData === "all" ? "All Items" : (modelData === "snippet" ? "Snippet Cards" : "Path Cards")
                    color: ShellFacade.activeView === modelData ? AppTheme.accentBlue : AppTheme.textPrimary
                }
                MouseArea {
                    id: viewMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    onClicked: ShellFacade.setActiveView(modelData)
                }
            }
        }

        Label {
            text: "GROUPS"
            font.pixelSize: 11
            color: AppTheme.textSecondary
            Layout.topMargin: 24
            Layout.bottomMargin: 8
        }

        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true

            ColumnLayout {
                width: parent.width
                spacing: 4

                Repeater {
                    model: ShellFacade.groupsModel
                    delegate: Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 32
                        radius: 6
                        color: ShellFacade.selectedGroupId === model.id ? Qt.rgba(59/255, 130/255, 246/255, 0.15) : (groupMouse.containsMouse ? AppTheme.btnSecondaryHover : "transparent")
                        scale: groupMouse.pressed ? 0.97 : 1.0

                        Behavior on color { ColorAnimation { duration: 150 } }
                        Behavior on scale { NumberAnimation { duration: 100; easing.type: Easing.OutCubic } }

                        Label {
                            anchors.verticalCenter: parent.verticalCenter
                            anchors.left: parent.left
                            anchors.leftMargin: 12
                            text: model.name === "General" ? "All" : model.name
                            color: ShellFacade.selectedGroupId === model.id ? AppTheme.accentBlue : AppTheme.textPrimary
                        }
                        MouseArea {
                            id: groupMouse
                            anchors.fill: parent
                            hoverEnabled: true
                            onClicked: ShellFacade.setSelectedGroupId(model.id)
                        }
                    }
                }
            }
        }

        StyledButton {
            Layout.fillWidth: true
            Layout.preferredHeight: 36
            text: "Group Manager"
            onClicked: ShellFacade.openGroupManagerDialog()
        }
    }
}
