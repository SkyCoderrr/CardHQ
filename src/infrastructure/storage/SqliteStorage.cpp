#include "infrastructure/storage/SqliteStorage.h"

#include "infrastructure/storage/JsonUtil.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSqlError>
#include <QSqlQuery>
#include <QUuid>

namespace cardhq {

namespace {
QSqlQuery prepareQuery(const QSqlDatabase &db, const QString &sql)
{
    QSqlQuery query(db);
    query.prepare(sql);
    return query;
}

QVector<CardRef> refsFromJson(const QJsonArray &array)
{
    QVector<CardRef> refs;
    refs.reserve(array.size());
    for (const QJsonValue &value : array) {
        if (!value.isObject()) {
            continue;
        }
        CardRef ref;
        const QJsonObject object = value.toObject();
        ref.type = cardTypeFromString(object.value(QStringLiteral("type")).toString());
        ref.id = object.value(QStringLiteral("id")).toString();
        if (!ref.id.isEmpty()) {
            refs.append(ref);
        }
    }
    return refs;
}

CardOrderState loadOrderStateFromJson(const QString &path)
{
    QFile file(path);
    if (!file.exists() || !file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return {};
    }
    const QJsonDocument document = QJsonDocument::fromJson(file.readAll());
    if (!document.isObject()) {
        return {};
    }
    const QJsonObject root = document.object();
    CardOrderState state;
    state.version = root.value(QStringLiteral("version")).toInt(1);
    state.allOrder = refsFromJson(root.value(QStringLiteral("all")).toArray());
    state.snippetOrder = refsFromJson(root.value(QStringLiteral("snippet")).toArray());
    state.pathOrder = refsFromJson(root.value(QStringLiteral("path")).toArray());
    return state;
}

bool execSql(QSqlQuery &query)
{
    return query.exec();
}
}

SqliteStorage::SqliteStorage(StoragePaths paths)
    : m_connectionName(QStringLiteral("cardhq-storage-%1").arg(QUuid::createUuid().toString(QUuid::WithoutBraces)))
    , m_paths(std::move(paths))
{
}

SqliteStorage::~SqliteStorage()
{
    if (QSqlDatabase::contains(m_connectionName)) {
        QSqlDatabase db = QSqlDatabase::database(m_connectionName);
        db.close();
        QSqlDatabase::removeDatabase(m_connectionName);
    }
}

QSqlDatabase SqliteStorage::database() const
{
    if (QSqlDatabase::contains(m_connectionName)) {
        return QSqlDatabase::database(m_connectionName);
    }

    QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), m_connectionName);
    db.setDatabaseName(m_paths.databasePath());
    return db;
}

bool SqliteStorage::ensureReady() const
{
    return open() && createSchema() && migrateJsonIfNeeded();
}

bool SqliteStorage::open() const
{
    QDir().mkpath(m_paths.dataDirectory());
    QSqlDatabase db = database();
    return db.isOpen() || db.open();
}

bool SqliteStorage::createSchema() const
{
    QSqlDatabase db = database();
    QSqlQuery query(db);
    return query.exec(QStringLiteral("CREATE TABLE IF NOT EXISTS meta (key TEXT PRIMARY KEY, value TEXT NOT NULL)"))
        && query.exec(QStringLiteral("CREATE TABLE IF NOT EXISTS snippet_cards ("
                                     "id TEXT PRIMARY KEY,"
                                     "alias TEXT NOT NULL,"
                                     "content TEXT NOT NULL,"
                                     "group_id TEXT NOT NULL,"
                                     "accent_color TEXT NOT NULL,"
                                     "order_index INTEGER NOT NULL,"
                                     "created_at TEXT,"
                                     "updated_at TEXT,"
                                     "last_used_at TEXT)"))
        && query.exec(QStringLiteral("CREATE TABLE IF NOT EXISTS path_cards ("
                                     "id TEXT PRIMARY KEY,"
                                     "alias TEXT NOT NULL,"
                                     "path TEXT NOT NULL,"
                                     "group_id TEXT NOT NULL,"
                                     "accent_color TEXT NOT NULL,"
                                     "order_index INTEGER NOT NULL,"
                                     "created_at TEXT,"
                                     "updated_at TEXT,"
                                     "last_used_at TEXT)"))
        && query.exec(QStringLiteral("CREATE TABLE IF NOT EXISTS groups ("
                                     "id TEXT PRIMARY KEY,"
                                     "name TEXT NOT NULL,"
                                     "order_index INTEGER NOT NULL,"
                                     "is_default INTEGER NOT NULL)"))
        && query.exec(QStringLiteral("CREATE TABLE IF NOT EXISTS card_order ("
                                     "scope TEXT NOT NULL,"
                                     "position INTEGER NOT NULL,"
                                     "card_type TEXT NOT NULL,"
                                     "card_id TEXT NOT NULL,"
                                     "PRIMARY KEY(scope, position))"));
}

bool SqliteStorage::migrateJsonIfNeeded() const
{
    if (metaValueTrue(QStringLiteral("json_import_complete"))) {
        return true;
    }

    QSqlDatabase db = database();
    QSqlQuery countQuery(db);
    if (!countQuery.exec(QStringLiteral("SELECT "
                                        "(SELECT COUNT(*) FROM snippet_cards) + "
                                        "(SELECT COUNT(*) FROM path_cards) + "
                                        "(SELECT COUNT(*) FROM groups) + "
                                        "(SELECT COUNT(*) FROM card_order)"))) {
        return false;
    }
    if (countQuery.next() && countQuery.value(0).toInt() > 0) {
        setMetaValue(QStringLiteral("json_import_complete"), QStringLiteral("true"));
        return true;
    }

    const QVector<SnippetCard> snippets = JsonUtil::readArrayFile<SnippetCard>(m_paths.snippetCardsPath());
    const QVector<PathCard> paths = JsonUtil::readArrayFile<PathCard>(m_paths.pathCardsPath());
    const QVector<Group> groups = JsonUtil::readArrayFile<Group>(m_paths.groupsPath());
    const CardOrderState orderState = loadOrderStateFromJson(m_paths.cardOrderStatePath());

    db.transaction();

    {
        QSqlQuery query(db);
        query.exec(QStringLiteral("DELETE FROM snippet_cards"));
        query.exec(QStringLiteral("DELETE FROM path_cards"));
        query.exec(QStringLiteral("DELETE FROM groups"));
        query.exec(QStringLiteral("DELETE FROM card_order"));
    }

    QSqlQuery snippetInsert = prepareQuery(db, QStringLiteral(
        "INSERT INTO snippet_cards "
        "(id, alias, content, group_id, accent_color, order_index, created_at, updated_at, last_used_at) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)"));
    for (const SnippetCard &card : snippets) {
        snippetInsert.addBindValue(card.id);
        snippetInsert.addBindValue(card.alias);
        snippetInsert.addBindValue(card.content);
        snippetInsert.addBindValue(card.groupId);
        snippetInsert.addBindValue(card.accentColor);
        snippetInsert.addBindValue(card.orderIndex);
        snippetInsert.addBindValue(card.createdAt.toString(Qt::ISODateWithMs));
        snippetInsert.addBindValue(card.updatedAt.toString(Qt::ISODateWithMs));
        snippetInsert.addBindValue(card.lastUsedAt.toString(Qt::ISODateWithMs));
        if (!execSql(snippetInsert)) {
            db.rollback();
            return false;
        }
    }

    QSqlQuery pathInsert = prepareQuery(db, QStringLiteral(
        "INSERT INTO path_cards "
        "(id, alias, path, group_id, accent_color, order_index, created_at, updated_at, last_used_at) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)"));
    for (const PathCard &card : paths) {
        pathInsert.addBindValue(card.id);
        pathInsert.addBindValue(card.alias);
        pathInsert.addBindValue(card.path);
        pathInsert.addBindValue(card.groupId);
        pathInsert.addBindValue(card.accentColor);
        pathInsert.addBindValue(card.orderIndex);
        pathInsert.addBindValue(card.createdAt.toString(Qt::ISODateWithMs));
        pathInsert.addBindValue(card.updatedAt.toString(Qt::ISODateWithMs));
        pathInsert.addBindValue(card.lastUsedAt.toString(Qt::ISODateWithMs));
        if (!execSql(pathInsert)) {
            db.rollback();
            return false;
        }
    }

    QSqlQuery groupInsert = prepareQuery(db, QStringLiteral(
        "INSERT INTO groups (id, name, order_index, is_default) VALUES (?, ?, ?, ?)"));
    for (const Group &group : groups) {
        groupInsert.addBindValue(group.id);
        groupInsert.addBindValue(group.name);
        groupInsert.addBindValue(group.orderIndex);
        groupInsert.addBindValue(group.isDefault ? 1 : 0);
        if (!execSql(groupInsert)) {
            db.rollback();
            return false;
        }
    }

    auto insertOrderScope = [&db](const QString &scope, const QVector<CardRef> &refs) -> bool {
        QSqlQuery query = prepareQuery(db, QStringLiteral(
            "INSERT INTO card_order (scope, position, card_type, card_id) VALUES (?, ?, ?, ?)"));
        for (int i = 0; i < refs.size(); ++i) {
            query.addBindValue(scope);
            query.addBindValue(i);
            query.addBindValue(toString(refs.at(i).type));
            query.addBindValue(refs.at(i).id);
            if (!execSql(query)) {
                return false;
            }
        }
        return true;
    };
    if (!insertOrderScope(QStringLiteral("all"), orderState.allOrder)
        || !insertOrderScope(QStringLiteral("snippet"), orderState.snippetOrder)
        || !insertOrderScope(QStringLiteral("path"), orderState.pathOrder)) {
        db.rollback();
        return false;
    }

    setMetaValue(QStringLiteral("json_import_complete"), QStringLiteral("true"));
    return db.commit();
}

bool SqliteStorage::metaValueTrue(const QString &key) const
{
    QSqlQuery query = prepareQuery(database(), QStringLiteral("SELECT value FROM meta WHERE key = ?"));
    query.addBindValue(key);
    if (!execSql(query) || !query.next()) {
        return false;
    }
    return query.value(0).toString() == QStringLiteral("true");
}

void SqliteStorage::setMetaValue(const QString &key, const QString &value) const
{
    QSqlQuery query = prepareQuery(database(), QStringLiteral(
        "INSERT INTO meta(key, value) VALUES(?, ?) "
        "ON CONFLICT(key) DO UPDATE SET value = excluded.value"));
    query.addBindValue(key);
    query.addBindValue(value);
    query.exec();
}

}

