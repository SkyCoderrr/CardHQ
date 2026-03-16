#pragma once

#include "domain/paths/PathTargetTypes.h"
#include "domain/shared/ValidationResult.h"

#include <QString>

namespace cardhq {

class PathValidatorService
{
public:
    QString normalizePath(const QString &raw) const;
    PathValidationResult validateTargetPath(const QString &path) const;
    PathProbeResult probePath(const QString &path) const;
    ValidationResult validateNewPathCard(const QString &alias, const QString &path) const;
    ValidationResult validateExecutionTarget(const QString &path) const;
};

}
