import QtQuick
import QtQuick.Controls
import CardHQ
import "../components"

Rectangle {
    id: toastRoot
    anchors.right: parent.right
    anchors.bottom: parent.bottom
    anchors.margins: 24

    width: 400
    height: 52
    radius: 10

    color: AppTheme.panelSurface
    border.color: AppTheme.borderDefault
    border.width: 1
    visible: ShellFacade.toastVisible

    Rectangle {
        id: iconRect
        anchors.left: parent.left
        anchors.leftMargin: 12
        anchors.verticalCenter: parent.verticalCenter
        width: 28
        height: 28
        radius: 6
        color: ShellFacade.toastKind === "error" ? AppTheme.dangerFill : Qt.rgba(16/255, 185/255, 129/255, 0.20)
        border.color: ShellFacade.toastKind === "error" ? AppTheme.dangerText : Qt.rgba(16/255, 185/255, 129/255, 0.50)
        border.width: 1

        Label {
            anchors.centerIn: parent
            text: ShellFacade.toastKind === "error" ? "!" : "\u2713"
            font.pixelSize: 14
            font.bold: true
            color: ShellFacade.toastKind === "error" ? AppTheme.dangerText : "#34d399"
        }
    }

    StyledButton {
        id: closeBtn
        anchors.right: parent.right
        anchors.rightMargin: 12
        anchors.verticalCenter: parent.verticalCenter
        text: "\u2715"
        implicitWidth: 32
        implicitHeight: 28
        onClicked: ShellFacade.dismissToast()
    }

    StyledButton {
        id: undoBtn
        visible: ShellFacade.toastUndoAvailable
        anchors.right: closeBtn.left
        anchors.rightMargin: 8
        anchors.verticalCenter: parent.verticalCenter
        text: ShellFacade.toastUndoLabel !== "" ? ShellFacade.toastUndoLabel : "Undo"
        implicitWidth: 60
        implicitHeight: 28
        onClicked: ShellFacade.undoLastAction()
    }

    Column {
        anchors.left: iconRect.right
        anchors.leftMargin: 12
        anchors.right: undoBtn.visible ? undoBtn.left : closeBtn.left
        anchors.rightMargin: 12
        anchors.verticalCenter: parent.verticalCenter
        spacing: 2

        Label {
            width: parent.width
            text: ShellFacade.toastTitle
            font.pixelSize: 14
            font.bold: true
            color: AppTheme.textPrimary
            elide: Text.ElideRight
        }

        Label {
            width: parent.width
            text: ShellFacade.toastSubtitle
            font.pixelSize: 12
            color: AppTheme.textSecondary
            visible: text.length > 0
            elide: Text.ElideRight
        }
    }
}
