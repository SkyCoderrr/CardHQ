#include "application/paths/PathActivationService.h"

#include "infrastructure/system/ExplorerService.h"
#include "infrastructure/system/FileClipboardService.h"
#include "infrastructure/system/ShellOpenService.h"

namespace cardhq {

PathActivationService::PathActivationService(ExplorerService *explorer,
                                             ShellOpenService *shellOpen,
                                             FileClipboardService *fileClipboard)
    : m_explorer(explorer)
    , m_shellOpen(shellOpen)
    , m_fileClipboard(fileClipboard)
{
}

PathActivationResult PathActivationService::open(const QString &normalizedPath, TargetKind kind) const
{
    PathActivationResult result;

    if (kind == TargetKind::Directory) {
        result.success = m_explorer && m_explorer->openFolder(normalizedPath);
        if (result.success) {
            result.toastTitle = QStringLiteral("Opened");
            result.toastSubtitle = QStringLiteral("Folder opened in Explorer.");
        }
    } else if (kind == TargetKind::File) {
        const OpenResult openResult = m_shellOpen ? m_shellOpen->open(normalizedPath) : OpenResult{};
        result.success = openResult.success;
        if (result.success) {
            result.toastTitle = QStringLiteral("Opened");
            result.toastSubtitle = QStringLiteral("File opened.");
        }
    }

    if (!result.success) {
        result.errorCode = QStringLiteral("open_failed");
        result.toastTitle = QStringLiteral("Unable to open target");
        result.toastSubtitle = QStringLiteral("Target is unavailable.");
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

