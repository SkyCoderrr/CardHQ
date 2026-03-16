#pragma once

#include "domain/paths/PathTargetTypes.h"
#include "domain/shared/CardType.h"

#include <QDateTime>
#include <QString>

namespace cardhq {

struct CardListItem {
    QString id;
    CardType type = CardType::Snippet;
    QString alias;
    QString groupId;
    QString groupName;
    QString accentColor;
    int orderIndex = 0;
    int visibleOrderIndex = 0;
    QDateTime createdAt;
    QDateTime updatedAt;
    QDateTime lastUsedAt;
    QString primaryText;
    QString secondaryText;
    bool isAccessible = true;
    TargetKind pathTargetKind = TargetKind::Directory;
    bool pathAccessible = true;
    bool brokenTarget = false;
    QString pathStatusText;
    QString iconKey;
    bool useShellIcon = false;
    bool supportsCopy = false;
    bool supportsOpen = false;
    bool supportsPasteInto = false;
    bool hasWarning = false;
    QString warningCode;
    QString warningText;
};

}
