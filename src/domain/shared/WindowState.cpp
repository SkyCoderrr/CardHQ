#include "domain/shared/WindowState.h"

namespace cardhq {

QJsonObject WindowState::toJson() const
{
    return {
        {QStringLiteral("width"), width},
        {QStringLiteral("height"), height},
        {QStringLiteral("x"), x},
        {QStringLiteral("y"), y},
        {QStringLiteral("maximized"), maximized}
    };
}

WindowState WindowState::fromJson(const QJsonObject &obj)
{
    WindowState state;
    state.width = obj.value(QStringLiteral("width")).toInt(1360);
    state.height = obj.value(QStringLiteral("height")).toInt(860);
    state.x = obj.value(QStringLiteral("x")).toInt(-1);
    state.y = obj.value(QStringLiteral("y")).toInt(-1);
    state.maximized = obj.value(QStringLiteral("maximized")).toBool(false);
    return state;
}

}
