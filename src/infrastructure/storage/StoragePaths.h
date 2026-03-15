#pragma once

#include <QString>

namespace cardhq {

class StoragePaths
{
public:
    QString dataDirectory() const;
    QString snippetCardsPath() const;
    QString pathCardsPath() const;
    QString groupsPath() const;
    QString cardOrderStatePath() const;
    QString databasePath() const;
};

}
