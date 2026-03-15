#pragma once

#include "domain/shared/ThemeMode.h"

namespace cardhq {

struct SettingsDraft {
    ThemeMode originalThemeMode = ThemeMode::System;
    bool originalCloseToTray = false;
    bool originalMinimizeToTray = false;
    bool originalAlwaysOnTop = false;
    bool originalSnippetPasteMode = false;
    bool originalRestoreClipboard = true;

    ThemeMode themeMode = ThemeMode::System;
    bool closeToTray = false;
    bool minimizeToTray = false;
    bool alwaysOnTop = false;
    bool snippetPasteMode = false;
    bool restoreClipboard = true;

    bool isDirty = false;
    bool canSave = true;
};

}
