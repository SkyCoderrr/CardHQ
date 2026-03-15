#pragma once

#include <QObject>

#ifdef Q_OS_WIN
#include <qt_windows.h>
#endif

namespace cardhq {

class ForegroundWindowService : public QObject
{
    Q_OBJECT
public:
    explicit ForegroundWindowService(QObject *parent = nullptr);

    void startTracking();
#ifdef Q_OS_WIN
    HWND lastNonAppWindow() const;
#else
    void *lastNonAppWindow() const;
#endif

private:
#ifdef Q_OS_WIN
    void updateLastExternalWindow();
    bool isAppWindow(HWND hwnd) const;
    bool isValidTarget(HWND hwnd) const;

    HWND m_lastExternalWindow = nullptr;
    DWORD m_appProcessId = 0;
#endif
};

}
