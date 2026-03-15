#pragma once

#include "infrastructure/storage/StoragePaths.h"

namespace cardhq {

class LegacyDataMigrationService
{
public:
    explicit LegacyDataMigrationService(StoragePaths paths = {});

    void runOnce() const;

private:
    StoragePaths m_paths;
};

}

