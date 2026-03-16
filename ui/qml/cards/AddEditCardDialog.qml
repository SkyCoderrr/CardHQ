import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import CardHQ
import "../components"

Dialog {
    id: editorDialog
    width: 600
    height: 600
    modal: true
    visible: ShellFacade.editorDialogOpen
    anchors.centerIn: Overlay.overlay
    onClosed: ShellFacade.closeEditorDialog()

    background: Rectangle {
        radius: 16
        color: AppTheme.panelSurface
        border.color: AppTheme.borderDefault
        border.width: 1
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 16

        Label {
            text: ShellFacade.editorDraft.mode === "create" ? "Add Card" : "Edit Card"
            font.pixelSize: 18
            font.bold: true
            color: AppTheme.textPrimary
        }

        Rectangle {
            Layout.alignment: Qt.AlignHCenter
            Layout.preferredWidth: 260
            Layout.preferredHeight: 36
            radius: 6
            color: AppTheme.btnSecondaryFill
            border.color: AppTheme.borderDefault
            border.width: 1

            Rectangle {
                width: 124
                height: 30
                y: 3
                x: ShellFacade.editorDraft.cardType === "snippet" ? 3 : 133
                radius: 4
                color: AppTheme.panelSurface
                border.color: AppTheme.borderDefault
                border.width: 1

                Behavior on x { NumberAnimation { duration: 150; easing.type: Easing.OutCubic } }
            }

            RowLayout {
                anchors.fill: parent
                spacing: 0

                MouseArea {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    hoverEnabled: true
                    onClicked: ShellFacade.setEditorDraftField("cardType", "snippet")

                    Label {
                        anchors.centerIn: parent
                        text: "Snippet Card"
                        font.pixelSize: 13
                        color: ShellFacade.editorDraft.cardType === "snippet" ? AppTheme.textPrimary : AppTheme.textSecondary
                    }
                }

                MouseArea {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    hoverEnabled: true
                    onClicked: ShellFacade.setEditorDraftField("cardType", "path")

                    Label {
                        anchors.centerIn: parent
                        text: "Path Card"
                        font.pixelSize: 13
                        color: ShellFacade.editorDraft.cardType === "path" ? AppTheme.textPrimary : AppTheme.textSecondary
                    }
                }
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 4

            Label {
                text: "Name"
                color: AppTheme.textPrimary
                font.pixelSize: 12
            }

            StyledTextField {
                Layout.fillWidth: true
                text: ShellFacade.editorDraft.alias !== undefined ? ShellFacade.editorDraft.alias : ""
                onTextEdited: ShellFacade.setEditorDraftField("alias", text)
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 4

            Label {
                text: "Group"
                color: AppTheme.textPrimary
                font.pixelSize: 12
            }

            ScrollView {
                id: groupScrollView
                Layout.fillWidth: true
                Layout.preferredHeight: Math.min(110, groupFlow.implicitHeight)
                Layout.maximumHeight: 110
                clip: true

                Flow {
                    id: groupFlow
                    width: groupScrollView.availableWidth
                    spacing: 8

                    Repeater {
                        model: ShellFacade.groupsModel

                        delegate: Rectangle {
                            width: Math.max(60, groupLabel.implicitWidth + 24)
                            height: 28
                            radius: 14
                            color: ShellFacade.editorDraft.groupId === model.id ? AppTheme.accentBlue : AppTheme.btnSecondaryFill
                            border.color: AppTheme.borderDefault
                            border.width: 1

                            Label {
                                id: groupLabel
                                anchors.centerIn: parent
                                text: model.name === "General" ? "All" : model.name
                                font.pixelSize: 12
                                color: ShellFacade.editorDraft.groupId === model.id ? "#ffffff" : AppTheme.textPrimary
                            }

                            MouseArea {
                                anchors.fill: parent
                                cursorShape: Qt.PointingHandCursor
                                onClicked: ShellFacade.setEditorDraftField("groupId", model.id)
                            }
                        }
                    }
                }
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 4

            Label {
                text: ShellFacade.editorDraft.cardType === "snippet" ? "Snippet Content" : "Target"
                color: AppTheme.textPrimary
                font.pixelSize: 12
            }

            Loader {
                Layout.fillWidth: true
                Layout.preferredHeight: ShellFacade.editorDraft.cardType === "snippet" ? 120 : 84
                sourceComponent: ShellFacade.editorDraft.cardType === "snippet" ? snippetInput : pathInput
            }
        }

        Label {
            visible: ShellFacade.editorDraft.validationMessages.length > 0
            text: ShellFacade.editorDraft.validationMessages.length > 0 ? ShellFacade.editorDraft.validationMessages[0] : ""
            color: "#ef4444"
            font.pixelSize: 12
            wrapMode: Text.WordWrap
            Layout.fillWidth: true
        }

        Item { Layout.fillHeight: true }

        RowLayout {
            Layout.fillWidth: true
            Repeater {
                model: ["#64748b", "#3b82f6", "#10b981", "#f59e0b", "#f43f5e", "#8b5cf6"]
                delegate: Rectangle {
                    width: 32
                    height: 32
                    radius: 16
                    color: modelData
                    border.width: ShellFacade.editorDraft.accentColor === modelData ? 2 : 1
                    border.color: ShellFacade.editorDraft.accentColor === modelData ? AppTheme.textPrimary : AppTheme.borderDefault
                    scale: colorMouse.pressed ? 0.95 : 1.0

                    Behavior on scale { NumberAnimation { duration: 100; easing.type: Easing.OutCubic } }

                    MouseArea {
                        id: colorMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: ShellFacade.setEditorDraftField("accentColor", modelData)
                    }
                }
            }
            Item { Layout.fillWidth: true }
            StyledButton {
                text: "Cancel"
                Layout.preferredHeight: 36
                implicitWidth: 80
                onClicked: ShellFacade.closeEditorDialog()
            }
            StyledButton {
                text: "Save Card"
                isPrimary: true
                Layout.preferredHeight: 36
                implicitWidth: 100
                onClicked: ShellFacade.saveCard()
            }
        }
    }

    Component {
        id: snippetInput
        StyledTextArea {
            text: ShellFacade.editorDraft.snippetContent !== undefined ? ShellFacade.editorDraft.snippetContent : ""
            placeholderText: "Paste or write your snippet..."

            Connections {
                target: textAreaItem

                function onTextChanged() {
                    ShellFacade.setEditorDraftField("snippetContent", textAreaItem.text)
                }
            }
        }
    }

    Component {
        id: pathInput
        ColumnLayout {
            spacing: 8

            StyledTextField {
                Layout.fillWidth: true
                Layout.preferredHeight: 36
                text: ShellFacade.editorDraft.pathValue !== undefined ? ShellFacade.editorDraft.pathValue : ""
                onTextEdited: ShellFacade.setEditorDraftField("pathValue", text)
            }

            RowLayout {
                Layout.fillWidth: true

                StyledButton {
                    text: "Browse File"
                    Layout.preferredHeight: 36
                    implicitWidth: 100
                    onClicked: ShellFacade.browseForFile()
                }

                StyledButton {
                    text: "Browse Folder"
                    Layout.preferredHeight: 36
                    implicitWidth: 110
                    onClicked: ShellFacade.browseForFolder()
                }
            }
        }
    }
}
