#pragma once

#include "domain/shared/CardType.h"

#include <QString>

namespace cardhq {

struct CardRef {
    CardType type = CardType::Snippet;
    QString id;
};

inline bool operator==(const CardRef &left, const CardRef &right)
{
    return left.type == right.type && left.id == right.id;
}

inline bool operator!=(const CardRef &left, const CardRef &right)
{
    return !(left == right);
}

}
