import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import CardHQ
import "../components"

Dialog {
    id: setupDialog
    width: 480
    height: 520
    modal: true
    visible: ShellFacade.settingsDialogOpen
    anchors.centerIn: Overlay.overlay
    onClosed: ShellFacade.closeSetupDialog()

    background: Rectangle {
        radius: 16
        color: AppTheme.panelSurface
        border.color: AppTheme.borderDefault
        border.width: 1
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 20

        Label {
            text: "Settings"
            font.pixelSize: 18
            font.bold: true
            color: AppTheme.textPrimary
            Layout.fillWidth: true
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 12

            Label {
                text: "DATA MANAGEMENT"
                font.pixelSize: 11
                color: AppTheme.textSecondary
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 12

                StyledButton {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 32
                    text: "\u2398 Export Data"
                    onClicked: ShellFacade.exportData()
                }

                StyledButton {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 32
                    text: "\u2913 Import Data"
                    onClicked: ShellFacade.importData()
                }
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 12

            Label {
                text: "WINDOW BEHAVIOR"
                font.pixelSize: 11
                color: AppTheme.textSecondary
            }

            CheckBox {
                text: "Always on top"
                checked: ShellFacade.settingsDraft.alwaysOnTop !== undefined ? ShellFacade.settingsDraft.alwaysOnTop : false
                onToggled: ShellFacade.setSettingsDraftField("alwaysOnTop", checked)

                contentItem: Label {
                    text: parent.text
                    color: AppTheme.textPrimary
                    leftPadding: parent.indicator.width + parent.spacing
                }

                indicator: Rectangle {
                    implicitWidth: 20
                    implicitHeight: 20
                    radius: 6
                    x: parent.leftPadding
                    y: parent.height / 2 - height / 2
                    border.color: parent.activeFocus ? AppTheme.accentBlue : AppTheme.borderDefault
                    border.width: 1
                    color: parent.checked ? AppTheme.accentBlue : AppTheme.cardBg

                    Behavior on color { ColorAnimation { duration: 150 } }
                    Behavior on border.color { ColorAnimation { duration: 150 } }

                    Text {
                        text: "\u2713"
                        visible: parent.parent.checked
                        color: "#ffffff"
                        anchors.centerIn: parent
                        font.bold: true
                    }
                }
            }

            CheckBox {
                text: "Close to system tray"
                checked: ShellFacade.settingsDraft.closeToTray !== undefined ? ShellFacade.settingsDraft.closeToTray : true
                onToggled: ShellFacade.setSettingsDraftField("closeToTray", checked)

                contentItem: Label {
                    text: parent.text
                    color: AppTheme.textPrimary
                    leftPadding: parent.indicator.width + parent.spacing
                }

                indicator: Rectangle {
                    implicitWidth: 20
                    implicitHeight: 20
                    radius: 6
                    x: parent.leftPadding
                    y: parent.height / 2 - height / 2
                    border.color: parent.activeFocus ? AppTheme.accentBlue : AppTheme.borderDefault
                    border.width: 1
                    color: parent.checked ? AppTheme.accentBlue : AppTheme.cardBg

                    Behavior on color { ColorAnimation { duration: 150 } }
                    Behavior on border.color { ColorAnimation { duration: 150 } }

                    Text {
                        text: "\u2713"
                        visible: parent.parent.checked
                        color: "#ffffff"
                        anchors.centerIn: parent
                        font.bold: true
                    }
                }
            }

            CheckBox {
                text: "Minimize to system tray"
                checked: ShellFacade.settingsDraft.minimizeToTray !== undefined ? ShellFacade.settingsDraft.minimizeToTray : false
                onToggled: ShellFacade.setSettingsDraftField("minimizeToTray", checked)

                contentItem: Label {
                    text: parent.text
                    color: AppTheme.textPrimary
                    leftPadding: parent.indicator.width + parent.spacing
                }

                indicator: Rectangle {
                    implicitWidth: 20
                    implicitHeight: 20
                    radius: 6
                    x: parent.leftPadding
                    y: parent.height / 2 - height / 2
                    border.color: parent.activeFocus ? AppTheme.accentBlue : AppTheme.borderDefault
                    border.width: 1
                    color: parent.checked ? AppTheme.accentBlue : AppTheme.cardBg

                    Behavior on color { ColorAnimation { duration: 150 } }
                    Behavior on border.color { ColorAnimation { duration: 150 } }

                    Text {
                        text: "\u2713"
                        visible: parent.parent.checked
                        color: "#ffffff"
                        anchors.centerIn: parent
                        font.bold: true
                    }
                }
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 12

            Label {
                text: "APPEARANCE"
                font.pixelSize: 11
                color: AppTheme.textSecondary
            }

            ComboBox {
                id: themeCombo
                Layout.preferredWidth: 180
                Layout.preferredHeight: 32
                model: ["system", "dark", "light"]
                currentIndex: model.indexOf(ShellFacade.settingsDraft.themeMode !== undefined ? ShellFacade.settingsDraft.themeMode : "system")
                onActivated: function(index) { ShellFacade.setSettingsDraftField("themeMode", model[index]) }

                background: Rectangle {
                    radius: 6
                    color: AppTheme.cardBg
                    border.color: themeCombo.activeFocus ? AppTheme.accentBlue : AppTheme.borderDefault
                    border.width: 1

                    Behavior on border.color { ColorAnimation { duration: 150 } }
                    Behavior on color { ColorAnimation { duration: 150 } }
                }

                contentItem: Text {
                    leftPadding: 12
                    rightPadding: themeCombo.indicator.width + themeCombo.spacing
                    text: themeCombo.displayText
                    color: AppTheme.textPrimary
                    verticalAlignment: Text.AlignVCenter
                    elide: Text.ElideRight
                }

                indicator: Canvas {
                    x: themeCombo.width - width - 12
                    y: themeCombo.topPadding + (themeCombo.availableHeight - height) / 2
                    width: 12
                    height: 8
                    contextType: "2d"

                    onPaint: {
                        context.reset()
                        context.moveTo(0, 0)
                        context.lineTo(width, 0)
                        context.lineTo(width / 2, height)
                        context.closePath()
                        context.fillStyle = AppTheme.textSecondary
                        context.fill()
                    }
                }

                popup: Popup {
                    y: themeCombo.height + 4
                    width: themeCombo.width
                    implicitHeight: contentItem.implicitHeight + 8
                    padding: 4

                    background: Rectangle {
                        radius: 6
                        color: AppTheme.panelSurface
                        border.color: AppTheme.borderDefault
                        border.width: 1
                    }

                    contentItem: ListView {
                        clip: true
                        implicitHeight: contentHeight
                        model: themeCombo.popup.visible ? themeCombo.delegateModel : null
                        currentIndex: themeCombo.highlightedIndex
                    }
                }

                delegate: ItemDelegate {
                    width: themeCombo.width
                    text: modelData
                    highlighted: themeCombo.highlightedIndex === index

                    contentItem: Text {
                        text: parent.text
                        color: AppTheme.textPrimary
                        verticalAlignment: Text.AlignVCenter
                        elide: Text.ElideRight
                    }

                    background: Rectangle {
                        radius: 6
                        color: parent.hovered || parent.highlighted ? AppTheme.btnSecondaryHover : "transparent"

                        Behavior on color { ColorAnimation { duration: 150 } }
                    }
                }
            }
        }

        Item { Layout.fillHeight: true }

        RowLayout {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignRight
            Item { Layout.fillWidth: true }

            StyledButton {
                text: "Cancel"
                implicitWidth: 84
                implicitHeight: 32
                onClicked: ShellFacade.closeSetupDialog()
            }

            StyledButton {
                text: "Save"
                isPrimary: true
                implicitWidth: 84
                implicitHeight: 32
                onClicked: ShellFacade.saveSettings()
            }
        }
    }
}
