#pragma once

#include "domain/shared/ThemeMode.h"

#include <QJsonObject>

namespace cardhq {

struct AppSettings {
    ThemeMode themeMode = ThemeMode::System;
    bool alwaysOnTop = false;
    bool closeToTray = false;
    bool minimizeToTray = false;
    bool snippetPasteMode = false;
    bool restoreClipboard = true;
    bool showTooltips = true;

    QJsonObject toJson() const;
    static AppSettings fromJson(const QJsonObject &obj);
};

}
