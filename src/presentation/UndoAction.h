#pragma once

#include <QByteArray>
#include <QHash>
#include <QString>

namespace cardhq {

enum class UndoEntityType {
    SnippetCard,
    PathCard,
    Group
};

struct UndoAction {
    UndoEntityType entityType = UndoEntityType::SnippetCard;
    QByteArray serializedEntityJson;
    int originalIndex = -1;
    QString auxiliaryId;
    QHash<QString, QString> extraMap;
};

}
