import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import CardHQ
import "../components"

Rectangle {
    color: AppTheme.panelSurface

    Rectangle {
        width: parent.width
        height: 1
        anchors.bottom: parent.bottom
        color: AppTheme.borderDefault
    }

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 24
        anchors.rightMargin: 24
        spacing: 12

        StyledTextField {
            Layout.preferredWidth: 320
            Layout.fillWidth: true
            Layout.preferredHeight: 36
            placeholderText: "Search snippets & paths..."
            text: ShellFacade.searchQuery
            onTextEdited: ShellFacade.setSearchQuery(text)
        }

        Item { Layout.fillWidth: true }

        StyledButton {
            Layout.preferredWidth: 36
            Layout.preferredHeight: 36
            text: checked ? "\ud83d\udccd" : "\ud83d\udccc"
            font.pixelSize: 18
            checkable: true
            checked: ShellFacade.alwaysOnTop
            onClicked: ShellFacade.toggleAlwaysOnTop()
        }

        StyledButton {
            Layout.preferredHeight: 36
            text: "+ Add Card"
            isPrimary: true
            onClicked: ShellFacade.openCreateCardDialog("snippet")
        }

        StyledButton {
            Layout.preferredWidth: 36
            Layout.preferredHeight: 36
            text: "\u2699"
            font.pixelSize: 22
            onClicked: ShellFacade.openSetupDialog()
        }
    }
}
