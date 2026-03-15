#pragma once

#include "domain/paths/PathCard.h"
#include "infrastructure/storage/SqliteStorage.h"
#include "infrastructure/storage/StoragePaths.h"

#include <memory>
#include <QVector>

namespace cardhq {

class PathCardRepository
{
public:
    explicit PathCardRepository(StoragePaths paths = {});

    QVector<PathCard> loadAll() const;
    void saveAll(const QVector<PathCard> &cards) const;

private:
    StoragePaths m_paths;
    mutable std::unique_ptr<SqliteStorage> m_storage;
};

}

