#include "infrastructure/system/ShellOpenService.h"

#ifdef Q_OS_WIN
#include <qt_windows.h>
#include <shellapi.h>
#endif

namespace cardhq {

OpenResult ShellOpenService::open(const QString &targetPath) const
{
    OpenResult result;

#ifdef Q_OS_WIN
    const auto nativePath = reinterpret_cast<LPCWSTR>(targetPath.utf16());
    const HINSTANCE nativeResult = ShellExecuteW(nullptr, L"open", nativePath, nullptr, nullptr, SW_SHOWNORMAL);
    const intptr_t status = reinterpret_cast<intptr_t>(nativeResult);
    result.success = status > 32;
    result.nativeErrorCode = result.success ? 0 : static_cast<int>(status);
    if (!result.success) {
        result.message = QStringLiteral("Unable to open target");
    }
#else
    Q_UNUSED(targetPath)
    result.message = QStringLiteral("Unable to open target");
#endif

    return result;
}

}
