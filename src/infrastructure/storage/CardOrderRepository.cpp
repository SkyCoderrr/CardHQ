#include "infrastructure/storage/CardOrderRepository.h"

#include <QSqlQuery>
#include <algorithm>

namespace cardhq {

namespace {
bool isAllowedType(const CardRef &ref, bool allowSnippet, bool allowPath)
{
    return (allowSnippet && ref.type == CardType::Snippet)
        || (allowPath && ref.type == CardType::Path);
}

QVector<CardRef> loadScopeRefs(const QSqlDatabase &db, const QString &scope)
{
    QSqlQuery query(db);
    query.prepare(QStringLiteral("SELECT card_type, card_id FROM card_order WHERE scope = ? ORDER BY position ASC"));
    query.addBindValue(scope);
    if (!query.exec()) {
        return {};
    }

    QVector<CardRef> refs;
    while (query.next()) {
        refs.append({cardTypeFromString(query.value(0).toString()), query.value(1).toString()});
    }
    return refs;
}
}

CardOrderRepository::CardOrderRepository(StoragePaths paths)
    : m_paths(std::move(paths))
    , m_storage(std::make_unique<SqliteStorage>(m_paths))
{
}

CardOrderState CardOrderRepository::load(const QVector<CardRef> &liveCards) const
{
    if (!m_storage->ensureReady()) {
        return normalize({}, liveCards);
    }

    CardOrderState state;
    state.version = 1;
    QSqlDatabase db = m_storage->database();
    state.allOrder = loadScopeRefs(db, QStringLiteral("all"));
    state.snippetOrder = loadScopeRefs(db, QStringLiteral("snippet"));
    state.pathOrder = loadScopeRefs(db, QStringLiteral("path"));
    return normalize(state, liveCards);
}

void CardOrderRepository::save(const CardOrderState &state) const
{
    if (!m_storage->ensureReady()) {
        return;
    }

    QSqlDatabase db = m_storage->database();
    db.transaction();

    QSqlQuery clear(db);
    if (!clear.exec(QStringLiteral("DELETE FROM card_order"))) {
        db.rollback();
        return;
    }

    auto saveScope = [&db](const QString &scope, const QVector<CardRef> &refs) -> bool {
        QSqlQuery insert(db);
        insert.prepare(QStringLiteral("INSERT INTO card_order (scope, position, card_type, card_id) VALUES (?, ?, ?, ?)"));
        for (int i = 0; i < refs.size(); ++i) {
            insert.addBindValue(scope);
            insert.addBindValue(i);
            insert.addBindValue(toString(refs.at(i).type));
            insert.addBindValue(refs.at(i).id);
            if (!insert.exec()) {
                return false;
            }
        }
        return true;
    };

    if (!saveScope(QStringLiteral("all"), state.allOrder)
        || !saveScope(QStringLiteral("snippet"), state.snippetOrder)
        || !saveScope(QStringLiteral("path"), state.pathOrder)) {
        db.rollback();
        return;
    }

    db.commit();
}

CardOrderState CardOrderRepository::normalize(const CardOrderState &state, const QVector<CardRef> &liveCards) const
{
    CardOrderState normalized = state;
    normalized.version = 1;
    normalized.allOrder = normalizeScope(state.allOrder, liveCards, true, true);
    normalized.snippetOrder = normalizeScope(state.snippetOrder, liveCards, true, false);
    normalized.pathOrder = normalizeScope(state.pathOrder, liveCards, false, true);
    return normalized;
}

QVector<CardRef> CardOrderRepository::normalizeScope(const QVector<CardRef> &stored,
                                                     const QVector<CardRef> &liveCards,
                                                     bool allowSnippet,
                                                     bool allowPath)
{
    QVector<CardRef> normalized;

    auto containsRef = [&normalized](const CardRef &candidate) {
        for (const CardRef &existing : normalized) {
            if (existing == candidate) {
                return true;
            }
        }
        return false;
    };

    auto existsInLive = [&liveCards](const CardRef &candidate) {
        for (const CardRef &live : liveCards) {
            if (live == candidate) {
                return true;
            }
        }
        return false;
    };

    for (const CardRef &ref : stored) {
        if (ref.id.isEmpty() || !isAllowedType(ref, allowSnippet, allowPath)) {
            continue;
        }
        if (!existsInLive(ref) || containsRef(ref)) {
            continue;
        }
        normalized.append(ref);
    }

    for (const CardRef &ref : liveCards) {
        if (!isAllowedType(ref, allowSnippet, allowPath) || containsRef(ref)) {
            continue;
        }
        normalized.append(ref);
    }

    return normalized;
}

}

