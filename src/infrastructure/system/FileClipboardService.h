#pragma once

#include <QStringList>

namespace cardhq {

class FileClipboardService
{
public:
    bool clipboardContainsFilePaths() const;
    QStringList getClipboardFilePaths() const;
    QStringList parseTextPaths(const QString &rawText) const;
};

}
