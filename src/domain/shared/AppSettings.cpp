#include "domain/shared/AppSettings.h"

namespace cardhq {

QJsonObject AppSettings::toJson() const
{
    return {
        {QStringLiteral("themeMode"), toString(themeMode)},
        {QStringLiteral("alwaysOnTop"), alwaysOnTop},
        {QStringLiteral("closeToTray"), closeToTray},
        {QStringLiteral("minimizeToTray"), minimizeToTray},
        {QStringLiteral("snippetPasteMode"), snippetPasteMode},
        {QStringLiteral("restoreClipboard"), restoreClipboard},
        {QStringLiteral("showTooltips"), showTooltips}
    };
}

AppSettings AppSettings::fromJson(const QJsonObject &obj)
{
    AppSettings settings;
    settings.themeMode = themeModeFromString(obj.value(QStringLiteral("themeMode")).toString(QStringLiteral("system")));
    settings.alwaysOnTop = obj.value(QStringLiteral("alwaysOnTop")).toBool(false);
    settings.closeToTray = obj.value(QStringLiteral("closeToTray")).toBool(false);
    settings.minimizeToTray = obj.value(QStringLiteral("minimizeToTray")).toBool(false);
    settings.snippetPasteMode = obj.value(QStringLiteral("snippetPasteMode")).toBool(false);
    settings.restoreClipboard = obj.value(QStringLiteral("restoreClipboard")).toBool(true);
    settings.showTooltips = obj.value(QStringLiteral("showTooltips")).toBool(true);
    return settings;
}

}
