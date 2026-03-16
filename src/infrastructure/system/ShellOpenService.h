#pragma once

#include "domain/paths/PathTargetTypes.h"

#include <QString>

namespace cardhq {

class ShellOpenService
{
public:
    virtual ~ShellOpenService() = default;

    virtual OpenResult open(const QString &targetPath) const;
};

}
