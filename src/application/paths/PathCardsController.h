#pragma once

#include "application/paths/PathActivationService.h"
#include "presentation/UndoAction.h"
#include "domain/paths/PathCard.h"
#include "domain/shared/ValidationResult.h"
#include "presentation/view/EditorDraft.h"

#include <QObject>
#include <optional>

namespace cardhq {

class PathCardRepository;
class PathValidatorService;
class FileClipboardService;

class PathCardsController : public QObject
{
    Q_OBJECT
public:
    explicit PathCardsController(PathCardRepository *repo,
                                 PathValidatorService *validator,
                                 PathActivationService *activation,
                                 FileClipboardService *fileClipboard,
                                 QObject *parent = nullptr);

    const QVector<PathCard> &cards() const;
    std::optional<PathCard> findById(const QString &id) const;
    ValidationResult validateCreateOrUpdate(const QString &alias,
                                            const QString &path,
                                            const QString &groupId) const;
    PathCard createCard(const EditorDraft &draft);
    PathCard createCardFromConversion(const EditorDraft &draft,
                                      const QString &id,
                                      const QDateTime &createdAt,
                                      const QDateTime &lastUsedAt);
    bool updateCard(const EditorDraft &draft);
    bool deleteCard(const QString &id, UndoAction *undoOut);
    bool restoreCard(const UndoAction &undo);
    bool reorderCard(const QString &id, int newTypeLocalIndex);
    PathActivationResult open(const QString &id);
    PathActivationResult pasteClipboardItems(const QString &id);
    void reassignGroup(const QString &fromGroupId, const QString &toGroupId);
    void replaceAll(QVector<PathCard> cards);
    void reload();
    void persist();

private:
    void normalize();

    PathCardRepository *m_repo = nullptr;
    PathValidatorService *m_validator = nullptr;
    PathActivationService *m_activation = nullptr;
    FileClipboardService *m_fileClipboard = nullptr;
    QVector<PathCard> m_cards;
};

}

