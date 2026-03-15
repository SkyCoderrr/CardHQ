#pragma once

#include <QString>

namespace cardhq {

struct ToastState {
    bool visible = false;
    QString kind;
    QString title;
    QString subtitle;
    bool undoAvailable = false;
    QString undoLabel = QStringLiteral("Undo");
};

}
