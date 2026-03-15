#pragma once

#include "domain/shared/ValidationResult.h"

#include <QString>

namespace cardhq {

class PathValidatorService
{
public:
    QString normalizePath(const QString &raw) const;
    bool isExistingDirectory(const QString &path) const;
    bool isAccessibleDirectory(const QString &path) const;
    ValidationResult validateNewPathCard(const QString &alias, const QString &path) const;
    ValidationResult validateExecutionTarget(const QString &path) const;
};

}
