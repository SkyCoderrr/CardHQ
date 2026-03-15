#include "infrastructure/system/PathValidatorService.h"

#include <QDir>
#include <QFileInfo>

namespace cardhq {

QString PathValidatorService::normalizePath(const QString &raw) const
{
    return QDir::cleanPath(raw.trimmed().remove('"'));
}

bool PathValidatorService::isExistingDirectory(const QString &path) const
{
    const QFileInfo info(path);
    return info.exists() && info.isDir();
}

bool PathValidatorService::isAccessibleDirectory(const QString &path) const
{
    QDir dir(path);
    return dir.exists() && dir.isReadable();
}

ValidationResult PathValidatorService::validateNewPathCard(const QString &alias, const QString &path) const
{
    if (alias.trimmed().isEmpty()) {
        return ValidationResult::failure(QStringLiteral("alias_required"), QStringLiteral("Alias is required."));
    }
    if (path.trimmed().isEmpty()) {
        return ValidationResult::failure(QStringLiteral("path_required"), QStringLiteral("Path is required."));
    }
    const QString normalized = normalizePath(path);
    if (!isExistingDirectory(normalized)) {
        return ValidationResult::failure(QStringLiteral("path_missing"), QStringLiteral("Path must be an existing directory."));
    }
    if (!isAccessibleDirectory(normalized)) {
        return ValidationResult::failure(QStringLiteral("path_inaccessible"), QStringLiteral("Destination folder is unavailable."));
    }
    return {};
}

ValidationResult PathValidatorService::validateExecutionTarget(const QString &path) const
{
    const QString normalized = normalizePath(path);
    if (!isExistingDirectory(normalized) || !isAccessibleDirectory(normalized)) {
        return ValidationResult::failure(QStringLiteral("path_unavailable"), QStringLiteral("Destination folder is unavailable."));
    }
    return {};
}

}

