#pragma once

#include <QString>
#include <QStringList>

namespace cardhq {

struct EditorDraft {
    QString mode;
    QString cardId;
    QString cardType;
    QString originalCardType;
    QString alias;
    QString groupId;
    QString accentColor;
    QString snippetContent;
    QString pathValue;
    bool isValid = false;
    QStringList validationErrors;
    QStringList validationMessages;
    bool canSave = false;
};

}
