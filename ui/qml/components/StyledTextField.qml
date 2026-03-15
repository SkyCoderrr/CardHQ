import QtQuick
import QtQuick.Controls
import CardHQ

TextField {
    id: control

    color: AppTheme.textPrimary
    placeholderTextColor: AppTheme.textSecondary
    selectedTextColor: "#ffffff"
    selectionColor: AppTheme.accentBlue

    background: Rectangle {
        radius: 6
        color: AppTheme.cardBg
        border.color: control.activeFocus ? AppTheme.accentBlue : AppTheme.borderDefault
        border.width: 1

        Behavior on border.color { ColorAnimation { duration: 150 } }
        Behavior on color { ColorAnimation { duration: 150 } }
    }
}
