#pragma once

#include <QStringList>

namespace cardhq {

struct ValidationResult {
    bool ok = true;
    QStringList errorCodes;
    QStringList errorMessages;

    static ValidationResult success()
    {
        return {};
    }

    static ValidationResult failure(const QString &code, const QString &message)
    {
        ValidationResult result;
        result.ok = false;
        result.errorCodes.append(code);
        result.errorMessages.append(message);
        return result;
    }
};

}
