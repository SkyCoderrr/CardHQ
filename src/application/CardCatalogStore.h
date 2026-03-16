#pragma once

#include "presentation/UndoAction.h"
#include "domain/shared/AppSettings.h"
#include "domain/shared/CardRef.h"
#include "domain/shared/CardOrderState.h"
#include "domain/shared/InsertPlacement.h"
#include "domain/shared/OrderScope.h"
#include "domain/paths/PathCard.h"
#include "domain/snippets/SnippetCard.h"
#include "presentation/view/EditorDraft.h"

#include <optional>

namespace cardhq {

class SnippetCardsController;
class PathCardsController;
class CardOrderingController;
class NativeFileDialogService;

struct CommandFeedback {
    bool success = false;
    bool readModelsChanged = false;
    QString toastKind;
    QString toastTitle;
    QString toastSubtitle;
    bool toastUndo = false;
};

struct SaveDraftResult : CommandFeedback {
    bool dialogShouldClose = false;
    std::optional<CardRef> createdRef;
};

struct DeleteCardResult : CommandFeedback {
    std::optional<UndoAction> undo;
};

class CardCatalogStore
{
public:
    CardCatalogStore(SnippetCardsController *snippets,
                     PathCardsController *paths,
                     CardOrderingController *ordering,
                     NativeFileDialogService *fileDialogs);

    void initialize();
    const EditorDraft &editorDraft() const;
    int cardCountTotal() const;
    QVector<CardRef> liveCardRefs() const;
    const QVector<SnippetCard> &snippetCards() const;
    const QVector<PathCard> &pathCards() const;
    QVector<CardRef> orderedRefs(OrderScope scope) const;
    const CardOrderState &orderState() const;

    QString browseForFile(void *windowHandle);
    QString browseForFolder(void *windowHandle);
    void openCreateDraft(const QString &selectedGroupId, const QString &type);
    bool openEditDraft(const QString &id, const QString &type);
    void updateEditorDraftField(const QString &field, const QVariant &value);
    SaveDraftResult saveEditorDraft();
    bool reorderCard(const CardRef &moving,
                     OrderScope scope,
                     std::optional<CardRef> anchor,
                     InsertPlacement placement);
    CommandFeedback activateCard(const QString &id,
                                 const QString &type,
                                 bool snippetPasteMode,
                                 bool restoreClipboard);
    CommandFeedback pasteIntoPathCard(const QString &id);
    DeleteCardResult deleteCard(const QString &id, const QString &type);
    bool restoreCard(const UndoAction &undo,
                     std::optional<int> allIndex,
                     std::optional<int> snippetIndex,
                     std::optional<int> pathIndex);
    void replaceAll(QVector<SnippetCard> snippets,
                    QVector<PathCard> paths,
                    const std::optional<CardOrderState> &orderState);

private:
    void validateEditorDraft();

    SnippetCardsController *m_snippets = nullptr;
    PathCardsController *m_paths = nullptr;
    CardOrderingController *m_ordering = nullptr;
    NativeFileDialogService *m_fileDialogs = nullptr;
    EditorDraft m_editorDraft;
};

}

