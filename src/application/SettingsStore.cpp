#include "application/SettingsStore.h"

#include "infrastructure/settings/SettingsService.h"
#include "infrastructure/settings/WindowStatePersistenceCoordinator.h"
#include "infrastructure/settings/WindowStateService.h"
#include "infrastructure/system/TopmostWindowService.h"
#include "infrastructure/ui/ThemeService.h"

#include <QWindow>

namespace cardhq {

SettingsStore::SettingsStore(SettingsService *settingsService,
                             WindowStateService *windowStateService,
                             WindowStatePersistenceCoordinator *windowStatePersistence,
                             TopmostWindowService *topmost,
                             ThemeService *theme)
    : m_settingsService(settingsService)
    , m_windowStateService(windowStateService)
    , m_windowStatePersistence(windowStatePersistence)
    , m_topmost(topmost)
    , m_theme(theme)
{
}

void SettingsStore::initialize()
{
    m_settings = m_settingsService->load();
    m_windowState = m_windowStateService->load();
    populateSettingsDraft();
    applySettingsToRuntime();
}

const AppSettings &SettingsStore::settings() const
{
    return m_settings;
}

const SettingsDraft &SettingsStore::settingsDraft() const
{
    return m_settingsDraft;
}

const WindowState &SettingsStore::windowState() const
{
    return m_windowState;
}

void SettingsStore::populateSettingsDraft()
{
    m_settingsDraft = {};
    m_settingsDraft.originalThemeMode = m_settings.themeMode;
    m_settingsDraft.originalCloseToTray = m_settings.closeToTray;
    m_settingsDraft.originalMinimizeToTray = m_settings.minimizeToTray;
    m_settingsDraft.originalAlwaysOnTop = m_settings.alwaysOnTop;
    m_settingsDraft.originalSnippetPasteMode = m_settings.snippetPasteMode;
    m_settingsDraft.originalRestoreClipboard = m_settings.restoreClipboard;
    m_settingsDraft.themeMode = m_settings.themeMode;
    m_settingsDraft.closeToTray = m_settings.closeToTray;
    m_settingsDraft.minimizeToTray = m_settings.minimizeToTray;
    m_settingsDraft.alwaysOnTop = m_settings.alwaysOnTop;
    m_settingsDraft.snippetPasteMode = m_settings.snippetPasteMode;
    m_settingsDraft.restoreClipboard = m_settings.restoreClipboard;
}

void SettingsStore::updateSettingsDraftField(const QString &field, const QVariant &value)
{
    if (field == QStringLiteral("themeMode")) m_settingsDraft.themeMode = themeModeFromString(value.toString());
    else if (field == QStringLiteral("closeToTray")) m_settingsDraft.closeToTray = value.toBool();
    else if (field == QStringLiteral("minimizeToTray")) m_settingsDraft.minimizeToTray = value.toBool();
    else if (field == QStringLiteral("alwaysOnTop")) m_settingsDraft.alwaysOnTop = value.toBool();
    else if (field == QStringLiteral("snippetPasteMode")) m_settingsDraft.snippetPasteMode = value.toBool();
    else if (field == QStringLiteral("restoreClipboard")) m_settingsDraft.restoreClipboard = value.toBool();

    m_settingsDraft.isDirty =
        m_settingsDraft.themeMode != m_settingsDraft.originalThemeMode
        || m_settingsDraft.closeToTray != m_settingsDraft.originalCloseToTray
        || m_settingsDraft.minimizeToTray != m_settingsDraft.originalMinimizeToTray
        || m_settingsDraft.alwaysOnTop != m_settingsDraft.originalAlwaysOnTop
        || m_settingsDraft.snippetPasteMode != m_settingsDraft.originalSnippetPasteMode
        || m_settingsDraft.restoreClipboard != m_settingsDraft.originalRestoreClipboard;
}

bool SettingsStore::saveSettingsDraft()
{
    m_settings.themeMode = m_settingsDraft.themeMode;
    m_settings.closeToTray = m_settingsDraft.closeToTray;
    m_settings.minimizeToTray = m_settingsDraft.minimizeToTray;
    m_settings.alwaysOnTop = m_settingsDraft.alwaysOnTop;
    m_settings.snippetPasteMode = m_settingsDraft.snippetPasteMode;
    m_settings.restoreClipboard = m_settingsDraft.restoreClipboard;
    m_settingsService->save(m_settings);
    applySettingsToRuntime();
    populateSettingsDraft();
    return true;
}

bool SettingsStore::toggleAlwaysOnTop()
{
    m_settings.alwaysOnTop = !m_settings.alwaysOnTop;
    m_settingsService->save(m_settings);
    applySettingsToRuntime();
    populateSettingsDraft();
    return true;
}

void SettingsStore::replaceState(const AppSettings &settings, const WindowState &windowState)
{
    m_settings = settings;
    m_windowState = windowState;
    saveState();
    populateSettingsDraft();
    applySettingsToRuntime();
}

void SettingsStore::saveState()
{
    m_settingsService->save(m_settings);
    m_windowStateService->save(m_windowState);
}

void SettingsStore::onWindowGeometryChanged(int x, int y, int width, int height, bool maximized)
{
    m_windowState.x = x;
    m_windowState.y = y;
    m_windowState.width = width;
    m_windowState.height = height;
    m_windowState.maximized = maximized;
    if (m_windowStatePersistence) {
        m_windowStatePersistence->scheduleSave(m_windowState);
        return;
    }
    m_windowStateService->save(m_windowState);
}

bool SettingsStore::shouldInterceptCloseToTray() const
{
    return m_settings.closeToTray;
}

bool SettingsStore::shouldInterceptMinimizeToTray() const
{
    return m_settings.minimizeToTray;
}

void SettingsStore::applyTopmostToWindow(void *windowHandle)
{
    m_windowHandle = windowHandle;
    m_topmost->apply(m_settings.alwaysOnTop, m_windowHandle);
}

void SettingsStore::applyTopmostToWindow(QWindow *window)
{
    m_window = window;
    m_windowHandle = window ? reinterpret_cast<void *>(window->winId()) : nullptr;
    m_topmost->apply(m_settings.alwaysOnTop, m_window);
}

void SettingsStore::applySettingsToRuntime()
{
    m_theme->applyThemeMode(m_settings.themeMode);
    if (m_window) {
        m_topmost->apply(m_settings.alwaysOnTop, m_window);
    } else if (m_windowHandle) {
        m_topmost->apply(m_settings.alwaysOnTop, m_windowHandle);
    }
}

}

