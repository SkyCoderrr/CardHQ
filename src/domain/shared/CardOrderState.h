#pragma once

#include "domain/shared/CardRef.h"

#include <QVector>

namespace cardhq {

struct CardOrderState {
    int version = 1;
    QVector<CardRef> allOrder;
    QVector<CardRef> snippetOrder;
    QVector<CardRef> pathOrder;
};

}
