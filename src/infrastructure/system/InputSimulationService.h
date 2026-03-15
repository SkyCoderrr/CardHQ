#pragma once

#include <QtCore/qglobal.h>

#ifdef Q_OS_WIN
#include <qt_windows.h>
#endif

namespace cardhq {

class InputSimulationService
{
public:
#ifdef Q_OS_WIN
    bool activateWindow(HWND hwnd) const;
    bool sendCtrlV(HWND hwnd) const;
    bool sendCtrlZ(HWND hwnd) const;
#else
    bool activateWindow(void *hwnd) const;
    bool sendCtrlV(void *hwnd) const;
    bool sendCtrlZ(void *hwnd) const;
#endif

private:
#ifdef Q_OS_WIN
    bool sendChord(WORD key) const;
#endif
};

}
