#include "domain/shared/Group.h"

namespace cardhq {

QJsonObject Group::toJson() const
{
    return {
        {QStringLiteral("id"), id},
        {QStringLiteral("name"), name},
        {QStringLiteral("orderIndex"), orderIndex},
        {QStringLiteral("isDefault"), isDefault}
    };
}

Group Group::fromJson(const QJsonObject &obj)
{
    Group group;
    group.id = obj.value(QStringLiteral("id")).toString();
    group.name = obj.value(QStringLiteral("name")).toString();
    group.orderIndex = obj.value(QStringLiteral("orderIndex")).toInt();
    group.isDefault = obj.value(QStringLiteral("isDefault")).toBool(group.id == QStringLiteral("general"));
    return group;
}

}
