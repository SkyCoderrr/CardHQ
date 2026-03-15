#include "domain/snippets/SnippetCard.h"

namespace cardhq {

QJsonObject SnippetCard::toJson() const
{
    return {
        {QStringLiteral("id"), id},
        {QStringLiteral("alias"), alias},
        {QStringLiteral("content"), content},
        {QStringLiteral("groupId"), groupId},
        {QStringLiteral("accentColor"), accentColor},
        {QStringLiteral("orderIndex"), orderIndex},
        {QStringLiteral("createdAt"), createdAt.toString(Qt::ISODateWithMs)},
        {QStringLiteral("updatedAt"), updatedAt.toString(Qt::ISODateWithMs)},
        {QStringLiteral("lastUsedAt"), lastUsedAt.toString(Qt::ISODateWithMs)}
    };
}

SnippetCard SnippetCard::fromJson(const QJsonObject &obj)
{
    SnippetCard card;
    card.id = obj.value(QStringLiteral("id")).toString();
    card.alias = obj.value(QStringLiteral("alias")).toString();
    card.content = obj.value(QStringLiteral("content")).toString();
    card.groupId = obj.value(QStringLiteral("groupId")).toString();
    card.accentColor = obj.value(QStringLiteral("accentColor")).toString(QStringLiteral("#64748b"));
    card.orderIndex = obj.value(QStringLiteral("orderIndex")).toInt();
    card.createdAt = QDateTime::fromString(obj.value(QStringLiteral("createdAt")).toString(), Qt::ISODateWithMs);
    card.updatedAt = QDateTime::fromString(obj.value(QStringLiteral("updatedAt")).toString(), Qt::ISODateWithMs);
    card.lastUsedAt = QDateTime::fromString(obj.value(QStringLiteral("lastUsedAt")).toString(), Qt::ISODateWithMs);
    return card;
}

}
