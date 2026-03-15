#pragma once

#include <QString>

namespace cardhq {

enum class OrderScope {
    All,
    Snippet,
    Path
};

inline QString toString(OrderScope scope)
{
    switch (scope) {
    case OrderScope::Snippet:
        return QStringLiteral("snippet");
    case OrderScope::Path:
        return QStringLiteral("path");
    case OrderScope::All:
    default:
        return QStringLiteral("all");
    }
}

inline OrderScope orderScopeFromString(const QString &value)
{
    if (value.compare(QStringLiteral("snippet"), Qt::CaseInsensitive) == 0) {
        return OrderScope::Snippet;
    }
    if (value.compare(QStringLiteral("path"), Qt::CaseInsensitive) == 0) {
        return OrderScope::Path;
    }
    return OrderScope::All;
}

}
