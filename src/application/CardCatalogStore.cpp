#include "application/CardCatalogStore.h"

#include "application/paths/PathCardsController.h"
#include "application/CardOrderingController.h"
#include "application/snippets/SnippetCardsController.h"
#include "domain/paths/PathCard.h"
#include "domain/shared/ValidationResult.h"
#include "domain/snippets/SnippetCard.h"
#include "infrastructure/system/NativeFileDialogService.h"

#include <QJsonDocument>

namespace cardhq {

namespace {
QString safeAccent(const QString &value)
{
    return value.isEmpty() ? QStringLiteral("#64748b") : value;
}
}

CardCatalogStore::CardCatalogStore(SnippetCardsController *snippets,
                                   PathCardsController *paths,
                                   CardOrderingController *ordering,
                                   NativeFileDialogService *fileDialogs)
    : m_snippets(snippets)
    , m_paths(paths)
    , m_ordering(ordering)
    , m_fileDialogs(fileDialogs)
{
}

void CardCatalogStore::initialize()
{
    m_snippets->reload();
    m_paths->reload();
    m_ordering->load(liveCardRefs());
}

const EditorDraft &CardCatalogStore::editorDraft() const
{
    return m_editorDraft;
}

const QVector<SnippetCard> &CardCatalogStore::snippetCards() const
{
    return m_snippets->cards();
}

const QVector<PathCard> &CardCatalogStore::pathCards() const
{
    return m_paths->cards();
}

QVector<CardRef> CardCatalogStore::orderedRefs(OrderScope scope) const
{
    return m_ordering->orderedRefs(scope);
}

const CardOrderState &CardCatalogStore::orderState() const
{
    return m_ordering->state();
}

int CardCatalogStore::cardCountTotal() const
{
    return m_snippets->cards().size() + m_paths->cards().size();
}

QVector<CardRef> CardCatalogStore::liveCardRefs() const
{
    QVector<CardRef> refs;
    refs.reserve(m_snippets->cards().size() + m_paths->cards().size());
    for (const SnippetCard &card : m_snippets->cards()) {
        refs.append({CardType::Snippet, card.id});
    }
    for (const PathCard &card : m_paths->cards()) {
        refs.append({CardType::Path, card.id});
    }
    return refs;
}

QString CardCatalogStore::browseForFile(void *windowHandle)
{
    const QString path = m_fileDialogs ? m_fileDialogs->browseForFile(windowHandle) : QString();
    if (!path.isEmpty()) {
        m_editorDraft.pathValue = path;
        validateEditorDraft();
    }
    return path;
}

QString CardCatalogStore::browseForFolder(void *windowHandle)
{
    const QString path = m_fileDialogs ? m_fileDialogs->browseForFolder(windowHandle) : QString();
    if (!path.isEmpty()) {
        m_editorDraft.pathValue = path;
        validateEditorDraft();
    }
    return path;
}

void CardCatalogStore::openCreateDraft(const QString &selectedGroupId, const QString &type)
{
    m_editorDraft = {};
    m_editorDraft.mode = QStringLiteral("create");
    m_editorDraft.cardType = type == QStringLiteral("path") ? QStringLiteral("path") : QStringLiteral("snippet");
    m_editorDraft.groupId = selectedGroupId;
    m_editorDraft.accentColor = QStringLiteral("#64748b");
    validateEditorDraft();
}

bool CardCatalogStore::openEditDraft(const QString &id, const QString &type)
{
    m_editorDraft = {};
    m_editorDraft.mode = QStringLiteral("edit");
    m_editorDraft.cardId = id;
    m_editorDraft.cardType = type;
    m_editorDraft.originalCardType = type;

    if (type == QStringLiteral("path")) {
        const auto card = m_paths->findById(id);
        if (!card.has_value()) {
            return false;
        }
        m_editorDraft.alias = card->alias;
        m_editorDraft.groupId = card->groupId;
        m_editorDraft.accentColor = safeAccent(card->accentColor);
        m_editorDraft.pathValue = card->path;
    } else {
        const auto card = m_snippets->findById(id);
        if (!card.has_value()) {
            return false;
        }
        m_editorDraft.cardType = QStringLiteral("snippet");
        m_editorDraft.alias = card->alias;
        m_editorDraft.groupId = card->groupId;
        m_editorDraft.accentColor = safeAccent(card->accentColor);
        m_editorDraft.snippetContent = card->content;
    }

    validateEditorDraft();
    return true;
}

void CardCatalogStore::updateEditorDraftField(const QString &field, const QVariant &value)
{
    if (field == QStringLiteral("cardType")) m_editorDraft.cardType = value.toString();
    else if (field == QStringLiteral("alias")) m_editorDraft.alias = value.toString();
    else if (field == QStringLiteral("groupId")) m_editorDraft.groupId = value.toString();
    else if (field == QStringLiteral("accentColor")) m_editorDraft.accentColor = value.toString();
    else if (field == QStringLiteral("snippetContent")) m_editorDraft.snippetContent = value.toString();
    else if (field == QStringLiteral("pathValue")) m_editorDraft.pathValue = value.toString();
    validateEditorDraft();
}

SaveDraftResult CardCatalogStore::saveEditorDraft()
{
    validateEditorDraft();

    SaveDraftResult result;
    if (!m_editorDraft.canSave) {
        result.toastKind = QStringLiteral("error");
        result.toastTitle = QStringLiteral("Save failed");
        result.toastSubtitle = m_editorDraft.validationMessages.value(0);
        return result;
    }

    if (m_editorDraft.mode == QStringLiteral("edit")) {
        if (m_editorDraft.originalCardType != m_editorDraft.cardType) {
            const CardRef oldRef{cardTypeFromString(m_editorDraft.originalCardType), m_editorDraft.cardId};
            const CardRef newRef{cardTypeFromString(m_editorDraft.cardType), m_editorDraft.cardId};

            if (m_editorDraft.originalCardType == QStringLiteral("path")
                && m_editorDraft.cardType == QStringLiteral("snippet")) {
                const auto existing = m_paths->findById(m_editorDraft.cardId);
                if (existing.has_value()) {
                    m_snippets->createCardFromConversion(m_editorDraft,
                                                         existing->id,
                                                         existing->createdAt,
                                                         existing->lastUsedAt);
                    result.success = m_paths->deleteCard(m_editorDraft.cardId, nullptr);
                }
            } else if (m_editorDraft.originalCardType == QStringLiteral("snippet")
                       && m_editorDraft.cardType == QStringLiteral("path")) {
                const auto existing = m_snippets->findById(m_editorDraft.cardId);
                if (existing.has_value()) {
                    m_paths->createCardFromConversion(m_editorDraft,
                                                      existing->id,
                                                      existing->createdAt,
                                                      existing->lastUsedAt);
                    result.success = m_snippets->deleteCard(m_editorDraft.cardId, nullptr);
                }
            }

            if (result.success) {
                m_ordering->replaceCard(oldRef, newRef);
            }
        } else {
            result.success = m_editorDraft.cardType == QStringLiteral("path")
                ? m_paths->updateCard(m_editorDraft)
                : m_snippets->updateCard(m_editorDraft);
        }
    } else {
        if (m_editorDraft.cardType == QStringLiteral("path")) {
            const PathCard card = m_paths->createCard(m_editorDraft);
            result.createdRef = CardRef{CardType::Path, card.id};
        } else {
            const SnippetCard card = m_snippets->createCard(m_editorDraft);
            result.createdRef = CardRef{CardType::Snippet, card.id};
        }
        result.success = true;
    }

    if (result.success) {
        if (result.createdRef.has_value()) {
            m_ordering->onCardCreated(*result.createdRef);
        }
        result.readModelsChanged = true;
        result.dialogShouldClose = true;
        result.toastKind = QStringLiteral("success");
        result.toastTitle = QStringLiteral("Saved");
        result.toastSubtitle = QStringLiteral("Card updated.");
    }

    return result;
}

bool CardCatalogStore::reorderCard(const CardRef &moving,
                                   OrderScope scope,
                                   std::optional<CardRef> anchor,
                                   InsertPlacement placement)
{
    return m_ordering->reorder(scope, moving, anchor, placement);
}

CommandFeedback CardCatalogStore::activateCard(const QString &id,
                                               const QString &type,
                                               bool snippetPasteMode,
                                               bool restoreClipboard)
{
    CommandFeedback feedback;

    if (type == QStringLiteral("path")) {
        const auto result = m_paths->open(id);
        feedback.success = result.success;
        feedback.readModelsChanged = true;
        feedback.toastKind = result.success ? QStringLiteral("success") : QStringLiteral("error");
        feedback.toastTitle = result.toastTitle;
        feedback.toastSubtitle = result.toastSubtitle;
        return feedback;
    }

    const auto result = m_snippets->activate(id, snippetPasteMode, restoreClipboard);
    feedback.success = result.success;
    feedback.readModelsChanged = true;
    feedback.toastKind = result.success ? QStringLiteral("success") : QStringLiteral("error");
    feedback.toastTitle = result.toastTitle;
    feedback.toastSubtitle = result.toastSubtitle;
    return feedback;
}

CommandFeedback CardCatalogStore::pasteIntoPathCard(const QString &id)
{
    const auto result = m_paths->pasteClipboardItems(id);

    CommandFeedback feedback;
    feedback.success = result.success;
    feedback.toastKind = result.success ? QStringLiteral("success") : QStringLiteral("error");
    feedback.toastTitle = result.toastTitle;
    feedback.toastSubtitle = result.toastSubtitle;
    return feedback;
}

DeleteCardResult CardCatalogStore::deleteCard(const QString &id, const QString &type)
{
    DeleteCardResult result;

    UndoAction undo;
    const CardRef ref{cardTypeFromString(type), id};
    const int allIndex = m_ordering->indexInScope(OrderScope::All, ref);
    const int snippetIndex = m_ordering->indexInScope(OrderScope::Snippet, ref);
    const int pathIndex = m_ordering->indexInScope(OrderScope::Path, ref);
    result.success = type == QStringLiteral("path") ? m_paths->deleteCard(id, &undo) : m_snippets->deleteCard(id, &undo);
    if (!result.success) {
        return result;
    }

    if (allIndex >= 0) undo.extraMap.insert(QStringLiteral("allIndex"), QString::number(allIndex));
    if (snippetIndex >= 0) undo.extraMap.insert(QStringLiteral("snippetIndex"), QString::number(snippetIndex));
    if (pathIndex >= 0) undo.extraMap.insert(QStringLiteral("pathIndex"), QString::number(pathIndex));
    m_ordering->onCardDeleted(ref);

    result.undo = undo;
    result.readModelsChanged = true;
    result.toastKind = QStringLiteral("undoable");
    result.toastTitle = QStringLiteral("Deleted");
    result.toastSubtitle = QStringLiteral("Card removed.");
    result.toastUndo = true;
    return result;
}

bool CardCatalogStore::restoreCard(const UndoAction &undo,
                                   std::optional<int> allIndex,
                                   std::optional<int> snippetIndex,
                                   std::optional<int> pathIndex)
{
    bool success = false;
    if (undo.entityType == UndoEntityType::SnippetCard) {
        success = m_snippets->restoreCard(undo);
    } else if (undo.entityType == UndoEntityType::PathCard) {
        success = m_paths->restoreCard(undo);
    }
    if (!success) {
        return false;
    }

    const QJsonDocument document = QJsonDocument::fromJson(undo.serializedEntityJson);
    if (!document.isObject()) {
        return false;
    }

    const QString id = document.object().value(QStringLiteral("id")).toString();
    const CardRef ref{
        undo.entityType == UndoEntityType::PathCard ? CardType::Path : CardType::Snippet,
        id
    };
    m_ordering->onCardRestored(ref, allIndex, snippetIndex, pathIndex);
    return true;
}

void CardCatalogStore::replaceAll(QVector<SnippetCard> snippets,
                                  QVector<PathCard> paths,
                                  const std::optional<CardOrderState> &orderState)
{
    m_snippets->replaceAll(std::move(snippets));
    m_paths->replaceAll(std::move(paths));
    if (orderState.has_value()) {
        m_ordering->replaceState(*orderState, liveCardRefs());
    } else {
        m_ordering->normalizeAgainst(liveCardRefs());
    }
}

void CardCatalogStore::validateEditorDraft()
{
    const ValidationResult validation = m_editorDraft.cardType == QStringLiteral("path")
        ? m_paths->validateCreateOrUpdate(m_editorDraft.alias, m_editorDraft.pathValue, m_editorDraft.groupId)
        : m_snippets->validateCreateOrUpdate(m_editorDraft.alias, m_editorDraft.snippetContent, m_editorDraft.groupId);
    m_editorDraft.isValid = validation.ok;
    m_editorDraft.validationErrors = validation.errorCodes;
    m_editorDraft.validationMessages = validation.errorMessages;
    m_editorDraft.canSave = validation.ok;
}

}

