#pragma once

#include "domain/paths/PathTargetTypes.h"

#include <QString>

namespace cardhq {

class ExplorerService;
class FileClipboardService;
class ShellOpenService;

struct PathActivationResult {
    bool success = false;
    QString toastTitle;
    QString toastSubtitle;
    QString errorCode;
};

class PathActivationService
{
public:
    PathActivationService(ExplorerService *explorer,
                          ShellOpenService *shellOpen,
                          FileClipboardService *fileClipboard);

    PathActivationResult open(const QString &normalizedPath, TargetKind kind) const;
    PathActivationResult pasteClipboardItems(const QString &normalizedPath) const;

private:
    ExplorerService *m_explorer = nullptr;
    ShellOpenService *m_shellOpen = nullptr;
    FileClipboardService *m_fileClipboard = nullptr;
};

}
