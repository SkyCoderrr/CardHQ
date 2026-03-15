#include "infrastructure/system/InputSimulationService.h"

#ifdef Q_OS_WIN
#include <QThread>
#include <iterator>
#endif

namespace cardhq {

#ifdef Q_OS_WIN
namespace {
INPUT keyInput(WORD virtualKey, DWORD flags)
{
    INPUT input{};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = virtualKey;
    input.ki.dwFlags = flags;
    return input;
}
}

bool InputSimulationService::activateWindow(HWND hwnd) const
{
    if (!hwnd || !IsWindow(hwnd)) {
        return false;
    }

    const HWND currentForeground = GetForegroundWindow();
    const DWORD currentThreadId = GetCurrentThreadId();
    const DWORD foregroundThreadId = currentForeground ? GetWindowThreadProcessId(currentForeground, nullptr) : 0;
    const DWORD targetThreadId = GetWindowThreadProcessId(hwnd, nullptr);

    if (foregroundThreadId && foregroundThreadId != currentThreadId) {
        AttachThreadInput(foregroundThreadId, currentThreadId, TRUE);
    }
    if (targetThreadId != currentThreadId) {
        AttachThreadInput(targetThreadId, currentThreadId, TRUE);
    }

    ShowWindow(hwnd, SW_RESTORE);
    BringWindowToTop(hwnd);
    SetForegroundWindow(hwnd);
    SetFocus(hwnd);

    if (foregroundThreadId && foregroundThreadId != currentThreadId) {
        AttachThreadInput(foregroundThreadId, currentThreadId, FALSE);
    }
    if (targetThreadId != currentThreadId) {
        AttachThreadInput(targetThreadId, currentThreadId, FALSE);
    }

    QThread::msleep(50);
    return GetForegroundWindow() == hwnd;
}

bool InputSimulationService::sendCtrlV(HWND) const
{
    return sendChord('V');
}

bool InputSimulationService::sendCtrlZ(HWND) const
{
    return sendChord('Z');
}

bool InputSimulationService::sendChord(WORD key) const
{
    INPUT inputs[] = {
        keyInput(VK_CONTROL, 0),
        keyInput(key, 0),
        keyInput(key, KEYEVENTF_KEYUP),
        keyInput(VK_CONTROL, KEYEVENTF_KEYUP)
    };
    return SendInput(static_cast<UINT>(std::size(inputs)), inputs, sizeof(INPUT)) == std::size(inputs);
}
#else
bool InputSimulationService::activateWindow(void *) const { return false; }
bool InputSimulationService::sendCtrlV(void *) const { return false; }
bool InputSimulationService::sendCtrlZ(void *) const { return false; }
#endif

}

