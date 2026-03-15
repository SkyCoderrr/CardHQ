#pragma once

#include <QString>

namespace cardhq {

struct GroupListItem {
    QString id;
    QString name;
    int orderIndex = 0;
    bool isDefault = false;
    bool isSelected = false;
    int itemCountVisible = 0;
    int itemCountTotal = 0;
    int snippetCount = 0;
    int pathCount = 0;
};

}
