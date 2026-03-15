import QtQuick
import QtQuick.Controls
import CardHQ

ScrollView {
    id: controlScrollView

    property alias text: textArea.text
    property alias placeholderText: textArea.placeholderText
    property alias textAreaItem: textArea

    clip: true

    background: Rectangle {
        radius: 6
        color: AppTheme.cardBg
        border.color: textArea.activeFocus ? AppTheme.accentBlue : AppTheme.borderDefault
        border.width: 1

        Behavior on border.color { ColorAnimation { duration: 150 } }
        Behavior on color { ColorAnimation { duration: 150 } }
    }

    TextArea {
        id: textArea
        color: AppTheme.textPrimary
        placeholderTextColor: AppTheme.textSecondary
        selectedTextColor: "#ffffff"
        selectionColor: AppTheme.accentBlue
        wrapMode: Text.Wrap
        background: null
    }
}
