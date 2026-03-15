#include "infrastructure/storage/StoragePaths.h"

#include <QStandardPaths>

namespace cardhq {

QString StoragePaths::dataDirectory() const
{
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
}

QString StoragePaths::snippetCardsPath() const
{
    return dataDirectory() + QStringLiteral("/snippet_cards.json");
}

QString StoragePaths::pathCardsPath() const
{
    return dataDirectory() + QStringLiteral("/path_cards.json");
}

QString StoragePaths::groupsPath() const
{
    return dataDirectory() + QStringLiteral("/groups.json");
}

QString StoragePaths::cardOrderStatePath() const
{
    return dataDirectory() + QStringLiteral("/card_order_state.json");
}

QString StoragePaths::databasePath() const
{
    return dataDirectory() + QStringLiteral("/cardhq.db");
}

}

