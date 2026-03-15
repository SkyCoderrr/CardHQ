#pragma once

#include "domain/shared/AppSettings.h"
#include "domain/shared/WindowState.h"
#include "presentation/view/SettingsDraft.h"

#include <QPointer>

class QWindow;

namespace cardhq {

class SettingsService;
class WindowStateService;
class WindowStatePersistenceCoordinator;
class TopmostWindowService;
class ThemeService;

class SettingsStore
{
public:
    SettingsStore(SettingsService *settingsService,
                  WindowStateService *windowStateService,
                  WindowStatePersistenceCoordinator *windowStatePersistence,
                  TopmostWindowService *topmost,
                  ThemeService *theme);

    void initialize();
    const AppSettings &settings() const;
    const SettingsDraft &settingsDraft() const;
    const WindowState &windowState() const;

    void populateSettingsDraft();
    void updateSettingsDraftField(const QString &field, const QVariant &value);
    bool saveSettingsDraft();
    bool toggleAlwaysOnTop();

    void replaceState(const AppSettings &settings, const WindowState &windowState);
    void saveState();
    void onWindowGeometryChanged(int x, int y, int width, int height, bool maximized);
    bool shouldInterceptCloseToTray() const;
    bool shouldInterceptMinimizeToTray() const;
    void applyTopmostToWindow(QWindow *window);
    void applyTopmostToWindow(void *windowHandle);

private:
    void applySettingsToRuntime();

    SettingsService *m_settingsService = nullptr;
    WindowStateService *m_windowStateService = nullptr;
    WindowStatePersistenceCoordinator *m_windowStatePersistence = nullptr;
    TopmostWindowService *m_topmost = nullptr;
    ThemeService *m_theme = nullptr;

    AppSettings m_settings;
    SettingsDraft m_settingsDraft;
    WindowState m_windowState;
    QPointer<QWindow> m_window;
    void *m_windowHandle = nullptr;
};

}

