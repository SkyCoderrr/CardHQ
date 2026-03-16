#pragma once

#include <QString>

namespace cardhq {

class ExplorerService
{
public:
    virtual ~ExplorerService() = default;

    virtual bool openFolder(const QString &normalizedPath) const;
};

}
