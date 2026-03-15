pragma Singleton
import QtQuick

QtObject {
    readonly property bool isDark: ShellFacade.themeMode === "dark" || ShellFacade.themeMode === "system"
    readonly property color bgTop: isDark ? "#0f172a" : "#cbd5e1"
    readonly property color bgBottom: isDark ? "#020617" : "#94a3b8"
    readonly property color panelSurface: isDark ? Qt.rgba(30/255, 41/255, 59/255, 0.95) : Qt.rgba(203/255, 213/255, 225/255, 0.95)
    readonly property color cardBg: isDark ? "#202B34" : "#ffffff"
    readonly property color cardHoverBg: isDark ? "#26333D" : "#F5F8FC"
    readonly property color textPrimary: isDark ? "#f8fafc" : "#0f172a"
    readonly property color textSecondary: isDark ? "#94a3b8" : "#475569"
    readonly property color borderDefault: isDark ? Qt.rgba(1, 1, 1, 0.10) : Qt.rgba(0, 0, 0, 0.15)
    readonly property color borderHover: isDark ? Qt.rgba(1, 1, 1, 0.28) : Qt.rgba(15/255, 23/255, 42/255, 0.26)
    readonly property color btnSecondaryFill: isDark ? Qt.rgba(51/255, 65/255, 85/255, 0.50) : Qt.rgba(1, 1, 1, 0.60)
    readonly property color btnSecondaryHover: isDark ? Qt.rgba(125/255, 145/255, 170/255, 0.50) : Qt.rgba(203/255, 208/255, 216/255, 0.85)
    readonly property color btnPrimaryFill: "#3b82f6"
    readonly property color btnPrimaryHover: "#3478ea"
    readonly property color accentBlue: "#3b82f6"
    readonly property color dangerFill: isDark ? Qt.rgba(239/255, 68/255, 68/255, 0.15) : Qt.rgba(220/255, 38/255, 38/255, 0.10)
    readonly property color dangerText: isDark ? "#fca5a5" : "#b91c1c"
}
