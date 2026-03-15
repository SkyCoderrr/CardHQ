#pragma once

#include <QJsonObject>

namespace cardhq {

struct WindowState {
    int width = 1360;
    int height = 860;
    int x = -1;
    int y = -1;
    bool maximized = false;

    QJsonObject toJson() const;
    static WindowState fromJson(const QJsonObject &obj);
};

}
