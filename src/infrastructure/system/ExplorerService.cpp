#include "infrastructure/system/ExplorerService.h"

#include <QDir>
#include <QProcess>

namespace cardhq {

bool ExplorerService::openFolder(const QString &normalizedPath) const
{
    if (!QDir(normalizedPath).exists()) {
        return false;
    }
#ifdef Q_OS_WIN
    return QProcess::startDetached(QStringLiteral("explorer.exe"), {QDir::toNativeSeparators(normalizedPath)});
#else
    return false;
#endif
}

}

