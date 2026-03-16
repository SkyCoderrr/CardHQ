import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import CardHQ

ApplicationWindow {
    id: root
    visible: true
    width: 1410
    height: 860
    minimumWidth: 900
    minimumHeight: 600
    title: ShellFacade.windowTitle
    color: AppTheme.bgTop
    property bool suppressNextMinimizeIntercept: false
    onXChanged: ShellFacade.notifyWindowGeometry(x, y, width, height, visibility === Window.Maximized)
    onYChanged: ShellFacade.notifyWindowGeometry(x, y, width, height, visibility === Window.Maximized)
    onWidthChanged: ShellFacade.notifyWindowGeometry(x, y, width, height, visibility === Window.Maximized)
    onHeightChanged: ShellFacade.notifyWindowGeometry(x, y, width, height, visibility === Window.Maximized)
    onClosing: function(close) {
        if (!ShellFacade.requestClose()) {
            return
        }

        close.accepted = false
        ShellFacade.sendToTray()
    }
    onVisibilityChanged: {
        if (visibility !== Window.Minimized) {
            suppressNextMinimizeIntercept = false
            return
        }

        if (suppressNextMinimizeIntercept || !ShellFacade.requestMinimize()) {
            suppressNextMinimizeIntercept = false
            return
        }

        suppressNextMinimizeIntercept = true
        ShellFacade.sendToTray()
    }
    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            GradientStop { position: 0.0; color: AppTheme.bgTop }
            GradientStop { position: 1.0; color: AppTheme.bgBottom }
        }
    }

    CardGridDragController {
        id: cardDragController
        view: cardGridView
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        Sidebar {
            Layout.preferredWidth: 240
            Layout.fillHeight: true
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0

            HeaderBar {
                Layout.fillWidth: true
                Layout.preferredHeight: 64
            }

            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.margins: 24

                clip: true

                GridView {
                    id: cardGridView
                    anchors.fill: parent
                    model: ShellFacade.visibleItemsModel
                    cellWidth: 224
                    cellHeight: 124
                    boundsBehavior: Flickable.StopAtBounds
                    cacheBuffer: 512

                    move: Transition {
                        NumberAnimation { properties: "x,y"; duration: 140; easing.type: Easing.OutCubic }
                    }

                    moveDisplaced: Transition {
                        NumberAnimation { properties: "x,y"; duration: 140; easing.type: Easing.OutCubic }
                    }

                    add: Transition {
                        NumberAnimation { properties: "opacity"; from: 0; to: 1; duration: 120 }
                    }

                    remove: Transition {
                        NumberAnimation { properties: "opacity"; from: 1; to: 0; duration: 100 }
                    }

                    delegate: Item {
                        id: cardCell
                        width: cardGridView.cellWidth
                        height: cardGridView.cellHeight
                        property string cardId: model.id
                        property string cardType: model.type
                        property real previewOffsetX: cardDragController.previewOffsetX(index)
                        property real previewOffsetY: cardDragController.previewOffsetY(index)

                        transform: Translate {
                            x: cardCell.previewOffsetX
                            y: cardCell.previewOffsetY
                        }

                        Behavior on previewOffsetX {
                            NumberAnimation { duration: 140; easing.type: Easing.OutCubic }
                        }

                        Behavior on previewOffsetY {
                            NumberAnimation { duration: 140; easing.type: Easing.OutCubic }
                        }

                        CardTile {
                            id: tile
                            anchors.left: parent.left
                            anchors.top: parent.top
                            cardId: model.id
                            cardType: model.type
                            visibleOrderIndex: model.visibleOrderIndex
                            aliasText: model.alias
                            groupNameText: model.groupName
                            primaryTextContent: model.primaryText
                            accentHex: model.accentColor
                            pathTargetKind: model.pathTargetKind
                            brokenTarget: model.brokenTarget
                            iconKey: model.iconKey
                            useShellIcon: model.useShellIcon
                            onDragStarted: function(cardId, cardType, visibleOrderIndex) {
                                cardDragController.beginCardDrag(cardId, cardType, visibleOrderIndex, ShellFacade.activeView)
                            }
                            onDragMoved: function(sceneX, sceneY) {
                                cardDragController.updateCardDragInsertionFromScene(sceneX, sceneY)
                            }
                            onDragReleased: cardDragController.finishCardDrag(ShellFacade)
                        }
                    }
                }
            }

            Label {
                Layout.leftMargin: 24
                Layout.bottomMargin: 12
                text: ShellFacade.cardCountVisible + " items | Total: " + ShellFacade.cardCountTotal
                color: AppTheme.textSecondary
                font.pixelSize: 12
            }
        }
    }

    AddEditCardDialog {}
    GroupManagerDialog {}
    SetupDialog {}
    UndoToast {}
}
