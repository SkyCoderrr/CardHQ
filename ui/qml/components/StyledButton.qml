import QtQuick
import QtQuick.Controls
import CardHQ

Button {
    id: control

    property bool isPrimary: false
    property bool isDanger: false
    property color checkedFillColor: Qt.rgba(AppTheme.accentBlue.r, AppTheme.accentBlue.g, AppTheme.accentBlue.b, 0.15)
    property color defaultTextColor: control.checked ? AppTheme.accentBlue : (control.isPrimary ? "#ffffff" : (control.isDanger ? AppTheme.dangerText : AppTheme.textPrimary))
    property color defaultFillColor: control.isDanger ? AppTheme.dangerFill : (control.isPrimary ? AppTheme.btnPrimaryFill : AppTheme.btnSecondaryFill)
    property color hoverFillColor: control.isDanger ? Qt.darker(AppTheme.dangerFill, 1.1) : (control.isPrimary ? AppTheme.btnPrimaryHover : AppTheme.btnSecondaryHover)
    property color pressedFillColor: control.isDanger ? Qt.darker(AppTheme.dangerFill, 1.2) : (control.isPrimary ? AppTheme.accentBlue : AppTheme.btnSecondaryHover)
    property color defaultBorderColor: control.checked ? AppTheme.accentBlue : (control.isDanger ? AppTheme.dangerText : (control.isPrimary ? AppTheme.accentBlue : AppTheme.borderDefault))

    hoverEnabled: true

    contentItem: Text {
        text: control.text
        font: control.font
        color: control.enabled ? control.defaultTextColor : AppTheme.textSecondary
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideNone
    }

    background: Rectangle {
        radius: 6
        color: !control.enabled ? AppTheme.btnSecondaryFill
            : control.pressed ? control.pressedFillColor
            : control.hovered ? control.hoverFillColor
            : control.checked ? control.checkedFillColor
            : control.defaultFillColor
        border.color: control.defaultBorderColor
        border.width: 1

        Behavior on color { ColorAnimation { duration: 150 } }
        Behavior on border.color { ColorAnimation { duration: 150 } }
    }

    scale: control.pressed ? 0.95 : 1.0
    Behavior on scale { NumberAnimation { duration: 100; easing.type: Easing.OutCubic } }
}
