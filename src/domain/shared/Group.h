#pragma once

#include <QJsonObject>
#include <QString>

namespace cardhq {

struct Group {
    QString id;
    QString name;
    int orderIndex = 0;
    bool isDefault = false;

    QJsonObject toJson() const;
    static Group fromJson(const QJsonObject &obj);
};

}
