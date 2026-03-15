#pragma once

#include <QDateTime>
#include <QJsonObject>
#include <QString>

namespace cardhq {

struct PathCard {
    QString id;
    QString alias;
    QString path;
    QString groupId;
    QString accentColor;
    int orderIndex = 0;
    QDateTime createdAt;
    QDateTime updatedAt;
    QDateTime lastUsedAt;

    QJsonObject toJson() const;
    static PathCard fromJson(const QJsonObject &obj);
};

}
