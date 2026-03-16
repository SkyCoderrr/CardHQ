#include "infrastructure/system/PathValidatorService.h"

#include <QDateTime>
#include <QDir>
#include <QFileInfo>

namespace cardhq {

namespace {
QString validationCode(PathValidationErrorCode code)
{
    switch (code) {
    case PathValidationErrorCode::Empty:
        return QStringLiteral("path_required");
    case PathValidationErrorCode::Malformed:
        return QStringLiteral("path_invalid");
    case PathValidationErrorCode::Missing:
        return QStringLiteral("path_missing");
    case PathValidationErrorCode::Inaccessible:
        return QStringLiteral("path_inaccessible");
    case PathValidationErrorCode::UnsupportedType:
        return QStringLiteral("path_unsupported");
    case PathValidationErrorCode::None:
    default:
        return {};
    }
}
}

QString PathValidatorService::normalizePath(const QString &raw) const
{
    return QDir::cleanPath(raw.trimmed().remove('"'));
}

PathValidationResult PathValidatorService::validateTargetPath(const QString &path) const
{
    PathValidationResult result;
    if (path.trimmed().isEmpty()) {
        result.code = PathValidationErrorCode::Empty;
        result.message = QStringLiteral("Target is required");
        return result;
    }

    const QString normalized = normalizePath(path);
    if (normalized.isEmpty()) {
        result.code = PathValidationErrorCode::Malformed;
        result.message = QStringLiteral("Target path is invalid");
        return result;
    }

    const QFileInfo info(normalized);
    result.normalizedPath = normalized;

    if (!info.exists()) {
        result.kind = TargetKind::Missing;
        result.code = PathValidationErrorCode::Missing;
        result.message = QStringLiteral("Target does not exist");
        return result;
    }

    if (info.isDir()) {
        QDir dir(normalized);
        if (!dir.isReadable()) {
            result.kind = TargetKind::Inaccessible;
            result.code = PathValidationErrorCode::Inaccessible;
            result.message = QStringLiteral("Target is not accessible");
            return result;
        }

        result.isValid = true;
        result.kind = TargetKind::Directory;
        return result;
    }

    if (info.isFile()) {
        if (!info.isReadable()) {
            result.kind = TargetKind::Inaccessible;
            result.code = PathValidationErrorCode::Inaccessible;
            result.message = QStringLiteral("Target is not accessible");
            return result;
        }

        result.isValid = true;
        result.kind = TargetKind::File;
        return result;
    }

    result.kind = TargetKind::Invalid;
    result.code = PathValidationErrorCode::UnsupportedType;
    result.message = QStringLiteral("Target path is invalid");
    return result;
}

PathProbeResult PathValidatorService::probePath(const QString &path) const
{
    const PathValidationResult validation = validateTargetPath(path);
    PathProbeResult result;
    result.normalizedPath = validation.normalizedPath.isEmpty() ? normalizePath(path) : validation.normalizedPath;
    result.kind = validation.kind;
    result.exists = validation.kind == TargetKind::Directory || validation.kind == TargetKind::File;
    result.accessible = validation.isValid;
    result.generation = QDateTime::currentMSecsSinceEpoch();
    return result;
}

ValidationResult PathValidatorService::validateNewPathCard(const QString &alias, const QString &path) const
{
    if (alias.trimmed().isEmpty()) {
        return ValidationResult::failure(QStringLiteral("alias_required"), QStringLiteral("Name is required."));
    }

    const PathValidationResult validation = validateTargetPath(path);
    if (!validation.isValid) {
        return ValidationResult::failure(validationCode(validation.code), validation.message);
    }
    return {};
}

ValidationResult PathValidatorService::validateExecutionTarget(const QString &path) const
{
    const PathValidationResult validation = validateTargetPath(path);
    if (!validation.isValid) {
        return ValidationResult::failure(validationCode(validation.code), validation.message);
    }
    return {};
}

}

