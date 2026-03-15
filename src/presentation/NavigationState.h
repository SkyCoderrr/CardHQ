#pragma once

#include <QString>

namespace cardhq {

struct NavigationState {
    QString activeView = QStringLiteral("all");
    QString selectedGroupId = QStringLiteral("general");
    QString searchQuery;
};

}
