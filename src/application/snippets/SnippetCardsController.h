#pragma once

#include "presentation/UndoAction.h"
#include "application/snippets/SnippetActivationService.h"
#include "domain/shared/ValidationResult.h"
#include "domain/snippets/SnippetCard.h"
#include "presentation/view/EditorDraft.h"

#include <QObject>
#include <optional>

namespace cardhq {

class SnippetCardRepository;

class SnippetCardsController : public QObject
{
    Q_OBJECT
public:
    explicit SnippetCardsController(SnippetCardRepository *repo,
                                    SnippetActivationService *activation,
                                    QObject *parent = nullptr);

    const QVector<SnippetCard> &cards() const;
    std::optional<SnippetCard> findById(const QString &id) const;
    ValidationResult validateCreateOrUpdate(const QString &alias,
                                            const QString &content,
                                            const QString &groupId) const;
    SnippetCard createCard(const EditorDraft &draft);
    SnippetCard createCardFromConversion(const EditorDraft &draft,
                                         const QString &id,
                                         const QDateTime &createdAt,
                                         const QDateTime &lastUsedAt);
    bool updateCard(const EditorDraft &draft);
    bool deleteCard(const QString &id, UndoAction *undoOut);
    bool restoreCard(const UndoAction &undo);
    bool reorderCard(const QString &id, int newTypeLocalIndex);
    SnippetActivationResult activate(const QString &id,
                                     bool pasteMode,
                                     bool restoreClipboard);
    void reassignGroup(const QString &fromGroupId, const QString &toGroupId);
    void replaceAll(QVector<SnippetCard> cards);
    void reload();
    void persist();

private:
    void normalize();

    SnippetCardRepository *m_repo = nullptr;
    SnippetActivationService *m_activation = nullptr;
    QVector<SnippetCard> m_cards;
};

}

