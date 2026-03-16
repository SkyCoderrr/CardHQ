#include "application/snippets/SnippetCardsController.h"

#include "infrastructure/storage/SnippetCardRepository.h"

#include <QDateTime>
#include <QJsonDocument>
#include <QUuid>
#include <algorithm>

namespace cardhq {

SnippetCardsController::SnippetCardsController(SnippetCardRepository *repo,
                                               SnippetActivationService *activation,
                                               QObject *parent)
    : QObject(parent)
    , m_repo(repo)
    , m_activation(activation)
{
}

const QVector<SnippetCard> &SnippetCardsController::cards() const { return m_cards; }

std::optional<SnippetCard> SnippetCardsController::findById(const QString &id) const
{
    const auto it = std::find_if(m_cards.begin(), m_cards.end(), [&id](const SnippetCard &card) { return card.id == id; });
    return it == m_cards.end() ? std::nullopt : std::optional<SnippetCard>(*it);
}

ValidationResult SnippetCardsController::validateCreateOrUpdate(const QString &alias,
                                                                const QString &content,
                                                                const QString &groupId) const
{
    Q_UNUSED(groupId)
    if (alias.trimmed().isEmpty()) {
        return ValidationResult::failure(QStringLiteral("alias_required"), QStringLiteral("Name is required."));
    }
    if (content.trimmed().isEmpty()) {
        return ValidationResult::failure(QStringLiteral("content_required"), QStringLiteral("Snippet content is required."));
    }
    return {};
}

SnippetCard SnippetCardsController::createCard(const EditorDraft &draft)
{
    SnippetCard card;
    card.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    card.alias = draft.alias.trimmed();
    card.content = draft.snippetContent;
    card.groupId = draft.groupId.isEmpty() ? QStringLiteral("general") : draft.groupId;
    card.accentColor = draft.accentColor.isEmpty() ? QStringLiteral("#64748b") : draft.accentColor;
    card.orderIndex = m_cards.size();
    card.createdAt = QDateTime::currentDateTimeUtc();
    card.updatedAt = card.createdAt;
    m_cards.append(card);
    persist();
    return card;
}

SnippetCard SnippetCardsController::createCardFromConversion(const EditorDraft &draft,
                                                             const QString &id,
                                                             const QDateTime &createdAt,
                                                             const QDateTime &lastUsedAt)
{
    SnippetCard card;
    card.id = id;
    card.alias = draft.alias.trimmed();
    card.content = draft.snippetContent;
    card.groupId = draft.groupId.isEmpty() ? QStringLiteral("general") : draft.groupId;
    card.accentColor = draft.accentColor.isEmpty() ? QStringLiteral("#64748b") : draft.accentColor;
    card.orderIndex = m_cards.size();
    card.createdAt = createdAt;
    card.updatedAt = QDateTime::currentDateTimeUtc();
    card.lastUsedAt = lastUsedAt;
    m_cards.append(card);
    persist();
    return card;
}

bool SnippetCardsController::updateCard(const EditorDraft &draft)
{
    auto it = std::find_if(m_cards.begin(), m_cards.end(), [&draft](const SnippetCard &card) { return card.id == draft.cardId; });
    if (it == m_cards.end()) {
        return false;
    }
    it->alias = draft.alias.trimmed();
    it->content = draft.snippetContent;
    it->groupId = draft.groupId.isEmpty() ? QStringLiteral("general") : draft.groupId;
    it->accentColor = draft.accentColor.isEmpty() ? QStringLiteral("#64748b") : draft.accentColor;
    it->updatedAt = QDateTime::currentDateTimeUtc();
    persist();
    return true;
}

bool SnippetCardsController::deleteCard(const QString &id, UndoAction *undoOut)
{
    const auto it = std::find_if(m_cards.begin(), m_cards.end(), [&id](const SnippetCard &card) { return card.id == id; });
    if (it == m_cards.end()) {
        return false;
    }
    if (undoOut) {
        undoOut->entityType = UndoEntityType::SnippetCard;
        undoOut->serializedEntityJson = QJsonDocument(it->toJson()).toJson(QJsonDocument::Compact);
        undoOut->originalIndex = std::distance(m_cards.begin(), it);
    }
    m_cards.erase(it);
    normalize();
    persist();
    return true;
}

bool SnippetCardsController::restoreCard(const UndoAction &undo)
{
    const QJsonDocument document = QJsonDocument::fromJson(undo.serializedEntityJson);
    if (!document.isObject()) {
        return false;
    }
    const int index = std::clamp(undo.originalIndex, 0, static_cast<int>(m_cards.size()));
    m_cards.insert(m_cards.begin() + index, SnippetCard::fromJson(document.object()));
    normalize();
    persist();
    return true;
}

bool SnippetCardsController::reorderCard(const QString &id, int newTypeLocalIndex)
{
    auto it = std::find_if(m_cards.begin(), m_cards.end(), [&id](const SnippetCard &card) { return card.id == id; });
    if (it == m_cards.end()) {
        return false;
    }
    const int sourceIndex = std::distance(m_cards.begin(), it);
    const int targetIndex = std::clamp(newTypeLocalIndex, 0, static_cast<int>(m_cards.size()) - 1);
    if (sourceIndex == targetIndex) {
        return false;
    }
    m_cards.move(sourceIndex, targetIndex);
    normalize();
    persist();
    return true;
}

SnippetActivationResult SnippetCardsController::activate(const QString &id,
                                                         bool pasteMode,
                                                         bool restoreClipboard)
{
    auto card = findById(id);
    if (!card.has_value()) {
        return {false, false, QStringLiteral("Copy failed"), QStringLiteral("Snippet card was not found."), QStringLiteral("missing_card")};
    }
    for (SnippetCard &item : m_cards) {
        if (item.id == id) {
            item.lastUsedAt = QDateTime::currentDateTimeUtc();
            break;
        }
    }
    persist();
    return m_activation->activate(*card, pasteMode, restoreClipboard);
}

void SnippetCardsController::reassignGroup(const QString &fromGroupId, const QString &toGroupId)
{
    for (SnippetCard &card : m_cards) {
        if (card.groupId == fromGroupId) {
            card.groupId = toGroupId;
        }
    }
    persist();
}

void SnippetCardsController::replaceAll(QVector<SnippetCard> cards)
{
    m_cards = std::move(cards);
    persist();
}

void SnippetCardsController::reload() { m_cards = m_repo->loadAll(); }
void SnippetCardsController::persist() { normalize(); m_repo->saveAll(m_cards); }

void SnippetCardsController::normalize()
{
    for (int i = 0; i < m_cards.size(); ++i) {
        m_cards[i].orderIndex = i;
    }
}

}

