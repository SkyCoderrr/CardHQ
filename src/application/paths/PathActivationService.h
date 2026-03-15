#pragma once

#include <QString>

namespace cardhq {

class ExplorerService;
class FileClipboardService;

struct PathActivationResult {
    bool success = false;
    QString toastTitle;
    QString toastSubtitle;
    QString errorCode;
};

class PathActivationService
{
public:
    PathActivationService(ExplorerService *explorer, FileClipboardService *fileClipboard);

    PathActivationResult open(const QString &normalizedPath) const;
    PathActivationResult pasteClipboardItems(const QString &normalizedPath) const;

private:
    ExplorerService *m_explorer = nullptr;
    FileClipboardService *m_fileClipboard = nullptr;
};

}
