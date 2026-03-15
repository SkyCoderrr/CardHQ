#pragma once

#include "domain/shared/AppSettings.h"
#include "domain/shared/CardOrderState.h"
#include "domain/shared/Group.h"
#include "domain/shared/WindowState.h"
#include "domain/snippets/SnippetCard.h"
#include "domain/paths/PathCard.h"

#include <QString>
#include <QVector>

namespace cardhq {

class ImportExportService
{
public:
    bool exportSnapshot(const QString &filePath,
                        const AppSettings &settings,
                        const WindowState &windowState,
                        const QVector<Group> &groups,
                        const QVector<SnippetCard> &snippetCards,
                        const QVector<PathCard> &pathCards,
                        const CardOrderState &orderState,
                        QString *errorOut = nullptr) const;

    bool importSnapshot(const QString &filePath,
                        AppSettings *settingsOut,
                        WindowState *windowStateOut,
                        QVector<Group> *groupsOut,
                        QVector<SnippetCard> *snippetCardsOut,
                        QVector<PathCard> *pathCardsOut,
                        CardOrderState *orderStateOut,
                        bool *hasOrderStateOut = nullptr,
                        QString *errorOut = nullptr) const;
};

}
