#include "application/paths/PathActivationService.h"

#include "infrastructure/system/ExplorerService.h"
#include "infrastructure/system/FileClipboardService.h"

namespace cardhq {

PathActivationService::PathActivationService(ExplorerService *explorer, FileClipboardService *fileClipboard)
    : m_explorer(explorer)
    , m_fileClipboard(fileClipboard)
{
}

PathActivationResult PathActivationService::open(const QString &normalizedPath) const
{
    PathActivationResult result;
    result.success = m_explorer->openFolder(normalizedPath);
    if (result.success) {
        result.toastTitle = QStringLiteral("Opened");
        result.toastSubtitle = QStringLiteral("Folder opened in Explorer.");
    } else {
        result.errorCode = QStringLiteral("open_failed");
        result.toastTitle = QStringLiteral("Open failed");
        result.toastSubtitle = QStringLiteral("Folder is unavailable.");
    }
    return result;
}

PathActivationResult PathActivationService::pasteClipboardItems(const QString &normalizedPath) const
{
    Q_UNUSED(normalizedPath)
    PathActivationResult result;
    if (!m_fileClipboard->clipboardContainsFilePaths()) {
        result.errorCode = QStringLiteral("clipboard_empty");
        result.toastTitle = QStringLiteral("Paste failed");
        result.toastSubtitle = QStringLiteral("Clipboard does not contain files or folders.");
        return result;
    }
    result.errorCode = QStringLiteral("not_implemented");
    result.toastTitle = QStringLiteral("Paste unavailable");
    result.toastSubtitle = QStringLiteral("Clipboard file paste is not implemented yet.");
    return result;
}

}

