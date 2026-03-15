#pragma once

#include "domain/snippets/SnippetCard.h"
#include "infrastructure/storage/SqliteStorage.h"
#include "infrastructure/storage/StoragePaths.h"

#include <memory>
#include <QVector>

namespace cardhq {

class SnippetCardRepository
{
public:
    explicit SnippetCardRepository(StoragePaths paths = {});

    QVector<SnippetCard> loadAll() const;
    void saveAll(const QVector<SnippetCard> &cards) const;

private:
    StoragePaths m_paths;
    mutable std::unique_ptr<SqliteStorage> m_storage;
};

}

