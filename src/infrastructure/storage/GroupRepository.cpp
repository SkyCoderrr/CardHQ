#include "infrastructure/storage/GroupRepository.h"

#include <QSqlQuery>
#include <algorithm>

namespace cardhq {

namespace {
Group defaultGroup()
{
    Group group;
    group.id = QStringLiteral("general");
    group.name = QStringLiteral("General");
    group.orderIndex = 0;
    group.isDefault = true;
    return group;
}
}

GroupRepository::GroupRepository(StoragePaths paths)
    : m_paths(std::move(paths))
    , m_storage(std::make_unique<SqliteStorage>(m_paths))
{
}

QVector<Group> GroupRepository::loadAll() const
{
    if (!m_storage->ensureReady()) {
        return {defaultGroup()};
    }

    QSqlQuery query(m_storage->database());
    if (!query.exec(QStringLiteral("SELECT id, name, order_index, is_default FROM groups ORDER BY order_index ASC"))) {
        return {defaultGroup()};
    }

    QVector<Group> groups;
    while (query.next()) {
        Group group;
        group.id = query.value(0).toString();
        group.name = query.value(1).toString();
        group.orderIndex = query.value(2).toInt();
        group.isDefault = query.value(3).toInt() != 0 || group.id == QStringLiteral("general");

        if (group.id.compare(QStringLiteral("all"), Qt::CaseInsensitive) == 0) {
            group.id = QStringLiteral("general");
            if (group.name.compare(QStringLiteral("All"), Qt::CaseInsensitive) == 0) {
                group.name = QStringLiteral("General");
            }
        }
        groups.append(group);
    }

    const auto it = std::find_if(groups.begin(), groups.end(), [](const Group &group) {
        return group.id == QStringLiteral("general");
    });
    if (it == groups.end()) {
        groups.prepend(defaultGroup());
    }

    std::sort(groups.begin(), groups.end(), [](const Group &left, const Group &right) {
        return left.orderIndex < right.orderIndex;
    });
    for (int i = 0; i < groups.size(); ++i) {
        groups[i].orderIndex = i;
        groups[i].isDefault = groups[i].id == QStringLiteral("general");
        if (groups[i].isDefault) {
            groups[i].name = QStringLiteral("General");
        }
    }
    return groups;
}

void GroupRepository::saveAll(const QVector<Group> &groups) const
{
    if (!m_storage->ensureReady()) {
        return;
    }

    QSqlDatabase db = m_storage->database();
    db.transaction();

    QSqlQuery clear(db);
    if (!clear.exec(QStringLiteral("DELETE FROM groups"))) {
        db.rollback();
        return;
    }

    QSqlQuery insert(db);
    insert.prepare(QStringLiteral("INSERT INTO groups (id, name, order_index, is_default) VALUES (?, ?, ?, ?)"));

    for (const Group &group : groups) {
        insert.addBindValue(group.id);
        insert.addBindValue(group.name);
        insert.addBindValue(group.orderIndex);
        insert.addBindValue(group.isDefault ? 1 : 0);
        if (!insert.exec()) {
            db.rollback();
            return;
        }
    }

    db.commit();
}

}

