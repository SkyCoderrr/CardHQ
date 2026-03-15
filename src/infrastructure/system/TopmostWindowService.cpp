#include "infrastructure/system/TopmostWindowService.h"

#include <QWindow>

#ifdef Q_OS_WIN
#include <qt_windows.h>
#endif

namespace cardhq {

void TopmostWindowService::apply(bool enabled, QWindow *window) const
{
    if (!window) {
        return;
    }

    window->setFlag(Qt::WindowStaysOnTopHint, enabled);
    apply(enabled, reinterpret_cast<void *>(window->winId()));
}

void TopmostWindowService::apply(bool enabled, void *windowHandle) const
{
#ifdef Q_OS_WIN
    const HWND hwnd = reinterpret_cast<HWND>(windowHandle);
    if (!hwnd) {
        return;
    }
    SetWindowPos(
        hwnd,
        enabled ? HWND_TOPMOST : HWND_NOTOPMOST,
        0, 0, 0, 0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
#else
    (void)enabled;
    (void)windowHandle;
#endif
}

}

