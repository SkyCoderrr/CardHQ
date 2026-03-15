#pragma once

#include "domain/shared/CardOrderState.h"
#include "infrastructure/storage/SqliteStorage.h"
#include "infrastructure/storage/StoragePaths.h"

#include <memory>
#include <QVector>

namespace cardhq {

class CardOrderRepository
{
public:
    explicit CardOrderRepository(StoragePaths paths = {});

    CardOrderState load(const QVector<CardRef> &liveCards) const;
    void save(const CardOrderState &state) const;
    CardOrderState normalize(const CardOrderState &state, const QVector<CardRef> &liveCards) const;

private:
    static QVector<CardRef> normalizeScope(const QVector<CardRef> &stored,
                                           const QVector<CardRef> &liveCards,
                                           bool allowSnippet,
                                           bool allowPath);

    StoragePaths m_paths;
    mutable std::unique_ptr<SqliteStorage> m_storage;
};

}

