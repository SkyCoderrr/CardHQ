#pragma once

#include "domain/paths/PathCard.h"
#include "domain/shared/CardOrderState.h"
#include "domain/shared/Group.h"
#include "domain/snippets/SnippetCard.h"
#include "infrastructure/storage/StoragePaths.h"

#include <QSqlDatabase>

namespace cardhq {

class SqliteStorage
{
public:
    explicit SqliteStorage(StoragePaths paths = {});
    ~SqliteStorage();

    QSqlDatabase database() const;
    bool ensureReady() const;

private:
    bool open() const;
    bool createSchema() const;
    bool migrateJsonIfNeeded() const;
    bool metaValueTrue(const QString &key) const;
    void setMetaValue(const QString &key, const QString &value) const;

    QString m_connectionName;
    StoragePaths m_paths;
};

}

