#pragma once

#include "domain/snippets/SnippetCard.h"

#include <QString>

namespace cardhq {

class ClipboardService;
class ForegroundWindowService;
class InputSimulationService;

struct SnippetActivationResult {
    bool success = false;
    bool pasted = false;
    QString toastTitle;
    QString toastSubtitle;
    QString errorCode;
};

class SnippetActivationService
{
public:
    SnippetActivationService(ClipboardService *clipboard,
                             ForegroundWindowService *foreground,
                             InputSimulationService *input);

    SnippetActivationResult activate(const SnippetCard &card,
                                     bool pasteMode,
                                     bool restoreClipboard);

private:
    ClipboardService *m_clipboard = nullptr;
    ForegroundWindowService *m_foreground = nullptr;
    InputSimulationService *m_input = nullptr;
};

}
