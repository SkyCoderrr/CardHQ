#pragma once

#include "domain/shared/Group.h"
#include "infrastructure/storage/SqliteStorage.h"
#include "infrastructure/storage/StoragePaths.h"

#include <memory>
#include <QVector>

namespace cardhq {

class GroupRepository
{
public:
    explicit GroupRepository(StoragePaths paths = {});

    QVector<Group> loadAll() const;
    void saveAll(const QVector<Group> &groups) const;

private:
    StoragePaths m_paths;
    mutable std::unique_ptr<SqliteStorage> m_storage;
};

}

