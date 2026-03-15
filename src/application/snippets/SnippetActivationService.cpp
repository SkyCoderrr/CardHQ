#include "application/snippets/SnippetActivationService.h"

#include "infrastructure/system/ClipboardService.h"
#include "infrastructure/system/ForegroundWindowService.h"
#include "infrastructure/system/InputSimulationService.h"

#include <QTimer>

namespace cardhq {

SnippetActivationService::SnippetActivationService(ClipboardService *clipboard,
                                                   ForegroundWindowService *foreground,
                                                   InputSimulationService *input)
    : m_clipboard(clipboard)
    , m_foreground(foreground)
    , m_input(input)
{
}

SnippetActivationResult SnippetActivationService::activate(const SnippetCard &card,
                                                           bool pasteMode,
                                                           bool restoreClipboard)
{
    auto snapshot = restoreClipboard ? m_clipboard->cloneCurrentMimeData() : nullptr;
    m_clipboard->setPlainText(card.content);

    SnippetActivationResult result;
    result.success = true;

#ifdef Q_OS_WIN
    if (pasteMode) {
        const HWND target = m_foreground->lastNonAppWindow();
        if (target && m_input->activateWindow(target) && m_input->sendCtrlV(target)) {
            result.pasted = true;
            result.toastTitle = QStringLiteral("Pasted");
            result.toastSubtitle = QStringLiteral("Snippet inserted into the last active app.");
            if (restoreClipboard) {
                QMimeData *snapshotRaw = snapshot.release();
                QTimer::singleShot(250, [this, snapshotRaw] {
                    m_clipboard->restoreMimeData(std::unique_ptr<QMimeData>(snapshotRaw));
                });
            }
            return result;
        }
    }
#else
    Q_UNUSED(pasteMode)
#endif

    result.toastTitle = QStringLiteral("Copied");
    result.toastSubtitle = pasteMode
        ? QStringLiteral("Paste target unavailable, snippet kept on the clipboard.")
        : QStringLiteral("Snippet copied to the clipboard.");
    return result;
}

}

