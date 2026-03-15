#include "infrastructure/settings/WindowStateService.h"

#include <QSettings>

namespace cardhq {

WindowState WindowStateService::load() const
{
    QSettings store;
    WindowState state;
    state.width = store.value(QStringLiteral("window/width"), 1360).toInt();
    state.height = store.value(QStringLiteral("window/height"), 860).toInt();
    state.x = store.value(QStringLiteral("window/x"), -1).toInt();
    state.y = store.value(QStringLiteral("window/y"), -1).toInt();
    state.maximized = store.value(QStringLiteral("window/maximized"), false).toBool();
    return state;
}

void WindowStateService::save(const WindowState &state) const
{
    QSettings store;
    store.setValue(QStringLiteral("window/width"), state.width);
    store.setValue(QStringLiteral("window/height"), state.height);
    store.setValue(QStringLiteral("window/x"), state.x);
    store.setValue(QStringLiteral("window/y"), state.y);
    store.setValue(QStringLiteral("window/maximized"), state.maximized);
}

}

