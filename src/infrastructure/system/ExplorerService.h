#pragma once

#include <QString>

namespace cardhq {

class ExplorerService
{
public:
    bool openFolder(const QString &normalizedPath) const;
};

}
