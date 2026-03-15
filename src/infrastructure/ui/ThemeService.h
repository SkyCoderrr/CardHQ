#pragma once

#include "domain/shared/ThemeMode.h"

#include <QObject>

namespace cardhq {

class ThemeService : public QObject
{
    Q_OBJECT
public:
    explicit ThemeService(QObject *parent = nullptr);

    void applyThemeMode(ThemeMode mode);
    bool isDarkEffective(ThemeMode mode) const;

signals:
    void themeChanged();

private:
    ThemeMode m_mode = ThemeMode::System;
};

}
