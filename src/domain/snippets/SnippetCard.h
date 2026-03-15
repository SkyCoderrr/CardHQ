#pragma once

#include <QDateTime>
#include <QJsonObject>
#include <QString>

namespace cardhq {

struct SnippetCard {
    QString id;
    QString alias;
    QString content;
    QString groupId;
    QString accentColor;
    int orderIndex = 0;
    QDateTime createdAt;
    QDateTime updatedAt;
    QDateTime lastUsedAt;

    QJsonObject toJson() const;
    static SnippetCard fromJson(const QJsonObject &obj);
};

}
