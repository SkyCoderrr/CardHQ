#include "infrastructure/system/FileClipboardService.h"

#include <QClipboard>
#include <QGuiApplication>
#include <QMimeData>
#include <QFileInfo>
#include <QRegularExpression>
#include <QUrl>

namespace cardhq {

bool FileClipboardService::clipboardContainsFilePaths() const
{
    return !getClipboardFilePaths().isEmpty();
}

QStringList FileClipboardService::getClipboardFilePaths() const
{
    const QMimeData *mime = QGuiApplication::clipboard()->mimeData();
    if (!mime) {
        return {};
    }

    QStringList result;
    if (mime->hasUrls()) {
        for (const QUrl &url : mime->urls()) {
            if (url.isLocalFile()) {
                const QString path = url.toLocalFile();
                if (QFileInfo::exists(path)) {
                    result.append(path);
                }
            }
        }
    } else if (mime->hasText()) {
        result = parseTextPaths(mime->text());
    }
    result.removeDuplicates();
    return result;
}

QStringList FileClipboardService::parseTextPaths(const QString &rawText) const
{
    QStringList result;
    const QStringList lines = rawText.split(QRegularExpression(QStringLiteral("[\r\n]+")), Qt::SkipEmptyParts);
    for (QString line : lines) {
        line = line.trimmed().remove('"');
        const QFileInfo info(line);
        if (info.isAbsolute() && info.exists()) {
            result.append(info.absoluteFilePath());
        }
    }
    return result;
}

}

