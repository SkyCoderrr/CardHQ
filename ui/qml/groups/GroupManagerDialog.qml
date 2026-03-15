import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import CardHQ
import "../components"

Dialog {
    id: groupManagerDialog
    width: 520
    height: 560
    modal: true
    visible: ShellFacade.groupManagerDialogOpen
    anchors.centerIn: Overlay.overlay
    onClosed: ShellFacade.closeGroupManagerDialog()
    property string dragGroupId: ""
    property int dragGroupFromIndex: -1
    property int dragGroupInsertionIndex: -1

    function beginGroupDrag(groupId, index) {
        dragGroupId = groupId
        dragGroupFromIndex = index
        dragGroupInsertionIndex = index
    }

    function updateGroupDragInsertion(index) {
        if (dragGroupFromIndex < 0) {
            return
        }

        dragGroupInsertionIndex = index
    }

    function updateGroupDragInsertionFromPoint(sceneX, sceneY) {
        if (dragGroupFromIndex < 0 || groupsList.count === 0) {
            return
        }

        var nearestDistance = Number.MAX_VALUE
        var nearestItem = null
        for (var i = 0; i < groupsList.count; ++i) {
            var item = groupsList.itemAtIndex(i)
            if (!item) {
                continue
            }

            var center = item.mapToItem(null, item.width / 2, item.height / 2)
            var dy = center.y - sceneY
            var distance = dy * dy
            if (distance < nearestDistance) {
                nearestDistance = distance
                nearestItem = item
            }
        }

        if (!nearestItem) {
            return
        }

        var point = nearestItem.mapToItem(null, 0, 0)
        var midpoint = point.y + nearestItem.height / 2
        updateGroupDragInsertion(sceneY < midpoint ? nearestItem.delegateIndex : nearestItem.delegateIndex + 1)
    }

    function previewIndexFor(index) {
        if (dragGroupFromIndex < 0 || dragGroupInsertionIndex < 0) {
            return index
        }

        var targetIndex = dragGroupInsertionIndex
        if (targetIndex > dragGroupFromIndex) {
            targetIndex -= 1
        }

        if (dragGroupFromIndex === index) {
            return index
        }

        if (targetIndex < dragGroupFromIndex && index >= targetIndex && index < dragGroupFromIndex) {
            return index + 1
        }

        if (targetIndex > dragGroupFromIndex && index > dragGroupFromIndex && index <= targetIndex) {
            return index - 1
        }

        return index
    }

    function previewOffsetY(index, rowHeight, spacing) {
        var previewIndex = previewIndexFor(index)
        return (previewIndex - index) * (rowHeight + spacing)
    }

    function finishGroupDrag() {
        if (dragGroupId !== "") {
            var targetIndex = dragGroupInsertionIndex
            if (targetIndex > dragGroupFromIndex) {
                targetIndex -= 1
            }

            if (targetIndex !== dragGroupFromIndex) {
                ShellFacade.reorderGroup(dragGroupId, targetIndex)
            }
        }

        cancelGroupDrag()
    }

    function cancelGroupDrag() {
        dragGroupId = ""
        dragGroupFromIndex = -1
        dragGroupInsertionIndex = -1
    }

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

        RowLayout {
            Layout.fillWidth: true

            Label {
                text: "Manage Groups"
                font.pixelSize: 18
                font.bold: true
                color: AppTheme.textPrimary
            }

            Item { Layout.fillWidth: true }

            StyledButton {
                text: "\u2715"
                implicitWidth: 32
                implicitHeight: 32
                onClicked: ShellFacade.closeGroupManagerDialog()
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            StyledTextField {
                Layout.fillWidth: true
                Layout.preferredHeight: 36
                placeholderText: "Group name..."
                text: ShellFacade.groupManagerState.createName !== undefined ? ShellFacade.groupManagerState.createName : ""
                onTextEdited: ShellFacade.setGroupManagerCreateName(text)
                onAccepted: ShellFacade.createGroup(text)
            }

            StyledButton {
                text: "Add"
                implicitWidth: 80
                implicitHeight: 36
                isPrimary: true
                onClicked: ShellFacade.createGroup(ShellFacade.groupManagerState.createName)
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 1
            color: AppTheme.borderDefault
        }

        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true

            ListView {
                id: groupsList
                width: parent.width
                spacing: 12
                model: ShellFacade.groupsModel
                delegate: Item {
                    id: groupDelegateRoot
                    width: groupsList.width
                    height: 52

                    property int delegateIndex: index
                    property bool isEditing: ShellFacade.groupManagerState.editingGroupId === model.id
                    property string groupId: model.id
                    transform: Translate {
                        y: groupDelegateRoot.previewOffsetValue
                    }

                    property real previewOffsetValue: groupManagerDialog.previewOffsetY(groupDelegateRoot.delegateIndex, groupDelegateRoot.height, groupsList.spacing)

                    Behavior on previewOffsetValue {
                        NumberAnimation { duration: 140; easing.type: Easing.OutCubic }
                    }

                    Rectangle {
                        id: groupRowRect
                        x: 0
                        y: 0
                        width: parent.width
                        height: parent.height
                        radius: 10
                        color: dragGroupInsertionIndex === groupDelegateRoot.delegateIndex && dragGroupFromIndex !== groupDelegateRoot.delegateIndex
                               ? AppTheme.btnSecondaryHover
                               : AppTheme.cardHoverBg
                        border.color: groupDelegateRoot.isEditing ? AppTheme.accentBlue : (groupDragArea.drag.active ? AppTheme.accentBlue : AppTheme.borderDefault)
                        border.width: groupDragArea.drag.active ? 2 : 1
                        opacity: groupDragArea.drag.active ? 0.7 : 1.0

                        Drag.active: groupDragArea.drag.active
                        Drag.source: groupDelegateRoot
                        Drag.hotSpot.x: width / 2
                        Drag.hotSpot.y: height / 2

                        onXChanged: {
                            if (groupDragArea.drag.active) {
                                var point = groupRowRect.mapToItem(null, groupRowRect.width / 2, groupRowRect.height / 2)
                                groupManagerDialog.updateGroupDragInsertionFromPoint(point.x, point.y)
                            }
                        }

                        onYChanged: {
                            if (groupDragArea.drag.active) {
                                var point = groupRowRect.mapToItem(null, groupRowRect.width / 2, groupRowRect.height / 2)
                                groupManagerDialog.updateGroupDragInsertionFromPoint(point.x, point.y)
                            }
                        }

                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 12
                            spacing: 12

                            Item {
                                visible: !groupDelegateRoot.isEditing && !model.isDefault
                                width: 24
                                height: 24

                                Label {
                                    anchors.centerIn: parent
                                    text: "\u2630"
                                    color: AppTheme.textSecondary
                                }

                                MouseArea {
                                    id: groupDragArea
                                    anchors.fill: parent
                                    hoverEnabled: true
                                    cursorShape: pressed ? Qt.ClosedHandCursor : Qt.OpenHandCursor
                                    drag.target: groupRowRect
                                    onPressed: function(mouse) {
                                        mouse.accepted = true
                                        groupManagerDialog.beginGroupDrag(groupDelegateRoot.groupId, groupDelegateRoot.delegateIndex)
                                    }
                                    onReleased: {
                                        var point = groupRowRect.mapToItem(null, groupRowRect.width / 2, groupRowRect.height / 2)
                                        groupManagerDialog.updateGroupDragInsertionFromPoint(point.x, point.y)
                                        groupManagerDialog.finishGroupDrag()
                                        groupRowRect.x = 0
                                        groupRowRect.y = 0
                                    }
                                    onCanceled: {
                                        groupManagerDialog.cancelGroupDrag()
                                        groupRowRect.x = 0
                                        groupRowRect.y = 0
                                    }
                                }
                            }

                            Label {
                                visible: !groupDelegateRoot.isEditing
                                Layout.fillWidth: true
                                text: model.name === "General" ? "All" : model.name
                                font.pixelSize: 14
                                color: AppTheme.textPrimary
                            }

                            StyledButton {
                                visible: !groupDelegateRoot.isEditing && !model.isDefault
                                text: "Rename"
                                implicitHeight: 28
                                implicitWidth: 70
                                onClicked: ShellFacade.setGroupManagerEditing(model.id)
                            }

                            StyledButton {
                                visible: !groupDelegateRoot.isEditing && !model.isDefault
                                text: "Delete"
                                implicitHeight: 28
                                implicitWidth: 70
                                isDanger: true
                                onClicked: ShellFacade.deleteGroup(model.id)
                            }

                            StyledTextField {
                                visible: groupDelegateRoot.isEditing
                                Layout.fillWidth: true
                                Layout.preferredHeight: 28
                                text: groupDelegateRoot.isEditing ? ShellFacade.groupManagerState.editingName : ""
                                onTextEdited: ShellFacade.setGroupManagerEditingName(text)
                                onAccepted: ShellFacade.renameGroup(model.id, text)
                            }

                            StyledButton {
                                visible: groupDelegateRoot.isEditing
                                text: "Save"
                                implicitHeight: 28
                                implicitWidth: 60
                                isPrimary: true
                                onClicked: ShellFacade.renameGroup(model.id, ShellFacade.groupManagerState.editingName)
                            }

                            StyledButton {
                                visible: groupDelegateRoot.isEditing
                                text: "Cancel"
                                implicitHeight: 28
                                implicitWidth: 60
                                onClicked: ShellFacade.cancelGroupRename()
                            }
                        }
                    }
                }
            }
        }
    }
}
