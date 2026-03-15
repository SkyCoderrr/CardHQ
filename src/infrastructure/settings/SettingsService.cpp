#include "infrastructure/settings/SettingsService.h"

#include <QSettings>

namespace cardhq {

AppSettings SettingsService::load() const
{
    QSettings store;
    AppSettings settings;
    settings.themeMode = themeModeFromString(store.value(QStringLiteral("themeMode"), QStringLiteral("system")).toString());
    settings.alwaysOnTop = store.value(QStringLiteral("alwaysOnTop"), false).toBool();
    settings.closeToTray = store.value(QStringLiteral("closeToTray"), false).toBool();
    settings.minimizeToTray = store.value(QStringLiteral("minimizeToTray"), false).toBool();
    settings.snippetPasteMode = store.value(QStringLiteral("snippetPasteMode"), false).toBool();
    settings.restoreClipboard = store.value(QStringLiteral("restoreClipboard"), true).toBool();
    settings.showTooltips = store.value(QStringLiteral("showTooltips"), true).toBool();
    return settings;
}

void SettingsService::save(const AppSettings &settings) const
{
    QSettings store;
    store.setValue(QStringLiteral("themeMode"), toString(settings.themeMode));
    store.setValue(QStringLiteral("alwaysOnTop"), settings.alwaysOnTop);
    store.setValue(QStringLiteral("closeToTray"), settings.closeToTray);
    store.setValue(QStringLiteral("minimizeToTray"), settings.minimizeToTray);
    store.setValue(QStringLiteral("snippetPasteMode"), settings.snippetPasteMode);
    store.setValue(QStringLiteral("restoreClipboard"), settings.restoreClipboard);
    store.setValue(QStringLiteral("showTooltips"), settings.showTooltips);
}

}

