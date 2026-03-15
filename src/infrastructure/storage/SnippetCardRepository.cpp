#include "infrastructure/storage/SnippetCardRepository.h"

#include <QDateTime>
#include <QSqlQuery>
#include <algorithm>

namespace cardhq {

SnippetCardRepository::SnippetCardRepository(StoragePaths paths)
    : m_paths(std::move(paths))
    , m_storage(std::make_unique<SqliteStorage>(m_paths))
{
}

QVector<SnippetCard> SnippetCardRepository::loadAll() const
{
    if (!m_storage->ensureReady()) {
        return {};
    }

    QSqlQuery query(m_storage->database());
    if (!query.exec(QStringLiteral("SELECT id, alias, content, group_id, accent_color, order_index, created_at, updated_at, last_used_at "
                                   "FROM snippet_cards ORDER BY order_index ASC"))) {
        return {};
    }

    QVector<SnippetCard> cards;
    while (query.next()) {
        SnippetCard card;
        card.id = query.value(0).toString();
        card.alias = query.value(1).toString();
        card.content = query.value(2).toString();
        card.groupId = query.value(3).toString();
        card.accentColor = query.value(4).toString();
        card.orderIndex = query.value(5).toInt();
        card.createdAt = QDateTime::fromString(query.value(6).toString(), Qt::ISODateWithMs);
        card.updatedAt = QDateTime::fromString(query.value(7).toString(), Qt::ISODateWithMs);
        card.lastUsedAt = QDateTime::fromString(query.value(8).toString(), Qt::ISODateWithMs);

        if (card.groupId.isEmpty() || card.groupId.compare(QStringLiteral("all"), Qt::CaseInsensitive) == 0) {
            card.groupId = QStringLiteral("general");
        }
        if (card.accentColor.isEmpty()) {
            card.accentColor = QStringLiteral("#64748b");
        }
        if (!card.createdAt.isValid()) {
            card.createdAt = QDateTime::currentDateTimeUtc();
        }
        if (!card.updatedAt.isValid()) {
            card.updatedAt = card.createdAt;
        }
        cards.append(card);
    }

    for (int i = 0; i < cards.size(); ++i) {
        cards[i].orderIndex = i;
    }
    return cards;
}

void SnippetCardRepository::saveAll(const QVector<SnippetCard> &cards) const
{
    if (!m_storage->ensureReady()) {
        return;
    }

    QSqlDatabase db = m_storage->database();
    db.transaction();

    QSqlQuery clear(db);
    if (!clear.exec(QStringLiteral("DELETE FROM snippet_cards"))) {
        db.rollback();
        return;
    }

    QSqlQuery insert(db);
    insert.prepare(QStringLiteral("INSERT INTO snippet_cards "
                                  "(id, alias, content, group_id, accent_color, order_index, created_at, updated_at, last_used_at) "
                                  "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)"));

    for (const SnippetCard &card : cards) {
        insert.addBindValue(card.id);
        insert.addBindValue(card.alias);
        insert.addBindValue(card.content);
        insert.addBindValue(card.groupId);
        insert.addBindValue(card.accentColor);
        insert.addBindValue(card.orderIndex);
        insert.addBindValue(card.createdAt.toString(Qt::ISODateWithMs));
        insert.addBindValue(card.updatedAt.toString(Qt::ISODateWithMs));
        insert.addBindValue(card.lastUsedAt.toString(Qt::ISODateWithMs));
        if (!insert.exec()) {
            db.rollback();
            return;
        }
    }

    db.commit();
}

}

