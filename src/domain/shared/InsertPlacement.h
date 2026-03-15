#pragma once

#include <QString>

namespace cardhq {

enum class InsertPlacement {
    Before,
    After,
    Prepend,
    Append
};

inline QString toString(InsertPlacement placement)
{
    switch (placement) {
    case InsertPlacement::Before:
        return QStringLiteral("before");
    case InsertPlacement::After:
        return QStringLiteral("after");
    case InsertPlacement::Prepend:
        return QStringLiteral("prepend");
    case InsertPlacement::Append:
    default:
        return QStringLiteral("append");
    }
}

inline InsertPlacement insertPlacementFromString(const QString &value)
{
    if (value.compare(QStringLiteral("before"), Qt::CaseInsensitive) == 0) {
        return InsertPlacement::Before;
    }
    if (value.compare(QStringLiteral("after"), Qt::CaseInsensitive) == 0) {
        return InsertPlacement::After;
    }
    if (value.compare(QStringLiteral("prepend"), Qt::CaseInsensitive) == 0) {
        return InsertPlacement::Prepend;
    }
    return InsertPlacement::Append;
}

}
