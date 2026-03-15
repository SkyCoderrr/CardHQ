#include "infrastructure/system/ForegroundWindowService.h"

#ifdef Q_OS_WIN
#include <QTimer>
#endif

namespace cardhq {

ForegroundWindowService::ForegroundWindowService(QObject *parent)
    : QObject(parent)
{
#ifdef Q_OS_WIN
    m_appProcessId = GetCurrentProcessId();
#endif
}

void ForegroundWindowService::startTracking()
{
#ifdef Q_OS_WIN
    auto *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [this] { updateLastExternalWindow(); });
    timer->start(250);
#endif
}

#ifdef Q_OS_WIN
HWND ForegroundWindowService::lastNonAppWindow() const
{
    return isValidTarget(m_lastExternalWindow) ? m_lastExternalWindow : nullptr;
}

void ForegroundWindowService::updateLastExternalWindow()
{
    const HWND foreground = GetForegroundWindow();
    if (isValidTarget(foreground) && !isAppWindow(foreground)) {
        m_lastExternalWindow = foreground;
    }
}

bool ForegroundWindowService::isAppWindow(HWND hwnd) const
{
    if (!hwnd) {
        return false;
    }
    DWORD processId = 0;
    GetWindowThreadProcessId(hwnd, &processId);
    return processId == m_appProcessId;
}

bool ForegroundWindowService::isValidTarget(HWND hwnd) const
{
    return hwnd && IsWindow(hwnd) && IsWindowVisible(hwnd);
}
#else
void *ForegroundWindowService::lastNonAppWindow() const
{
    return nullptr;
}
#endif

}

