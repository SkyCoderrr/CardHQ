#include "infrastructure/ui/ThemeService.h"

#include <QGuiApplication>
#include <QStyleHints>

namespace cardhq {

ThemeService::ThemeService(QObject *parent)
    : QObject(parent)
{
}

void ThemeService::applyThemeMode(ThemeMode mode)
{
    if (m_mode == mode) {
        return;
    }
    m_mode = mode;
    emit themeChanged();
}

bool ThemeService::isDarkEffective(ThemeMode mode) const
{
    if (mode == ThemeMode::Dark) {
        return true;
    }
    if (mode == ThemeMode::Light) {
        return false;
    }
    return QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark;
}

}

