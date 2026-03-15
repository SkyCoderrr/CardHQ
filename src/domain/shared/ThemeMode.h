#pragma once

#include <QString>

namespace cardhq {

enum class ThemeMode {
    System,
    Dark,
    Light
};

inline QString toString(ThemeMode mode)
{
    switch (mode) {
    case ThemeMode::Dark:
        return QStringLiteral("dark");
    case ThemeMode::Light:
        return QStringLiteral("light");
    case ThemeMode::System:
    default:
        return QStringLiteral("system");
    }
}

inline ThemeMode themeModeFromString(const QString &value)
{
    if (value.compare(QStringLiteral("dark"), Qt::CaseInsensitive) == 0) {
        return ThemeMode::Dark;
    }
    if (value.compare(QStringLiteral("light"), Qt::CaseInsensitive) == 0) {
        return ThemeMode::Light;
    }
    return ThemeMode::System;
}

}
