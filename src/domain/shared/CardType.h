#pragma once

#include <QString>

namespace cardhq {

enum class CardType {
    Snippet,
    Path
};

inline QString toString(CardType type)
{
    return type == CardType::Snippet ? QStringLiteral("snippet") : QStringLiteral("path");
}

inline CardType cardTypeFromString(const QString &value)
{
    return value.compare(QStringLiteral("path"), Qt::CaseInsensitive) == 0
        ? CardType::Path
        : CardType::Snippet;
}

}
