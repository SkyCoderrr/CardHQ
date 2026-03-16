#include "application/paths/PathCardsController.h"

#include "infrastructure/storage/PathCardRepository.h"
#include "infrastructure/system/FileClipboardService.h"
#include "infrastructure/system/PathValidatorService.h"

#include <QDateTime>
#include <QJsonDocument>
#include <QUuid>
#include <algorithm>

namespace cardhq {

PathCardsController::PathCardsController(PathCardRepository *repo,
                                         PathValidatorService *validator,
                                         PathActivationService *activation,
                                         FileClipboardService *fileClipboard,
                                         QObject *parent)
    : QObject(parent)
    , m_repo(repo)
    , m_validator(validator)
    , m_activation(activation)
    , m_fileClipboard(fileClipboard)
{
}

const QVector<PathCard> &PathCardsController::cards() const { return m_cards; }

std::optional<PathCard> PathCardsController::findById(const QString &id) const
{
    const auto it = std::find_if(m_cards.begin(), m_cards.end(), [&id](const PathCard &card) { return card.id == id; });
    return it == m_cards.end() ? std::nullopt : std::optional<PathCard>(*it);
}

ValidationResult PathCardsController::validateCreateOrUpdate(const QString &alias,
                                                             const QString &path,
                                                             const QString &groupId) const
{
    Q_UNUSED(groupId)
    return m_validator->validateNewPathCard(alias, path);
}

PathCard PathCardsController::createCard(const EditorDraft &draft)
{
    PathCard card;
    card.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    card.alias = draft.alias.trimmed();
    card.path = m_validator->normalizePath(draft.pathValue);
    card.groupId = draft.groupId.isEmpty() ? QStringLiteral("general") : draft.groupId;
    card.accentColor = draft.accentColor.isEmpty() ? QStringLiteral("#64748b") : draft.accentColor;
    card.orderIndex = m_cards.size();
    card.createdAt = QDateTime::currentDateTimeUtc();
    card.updatedAt = card.createdAt;
    m_cards.append(card);
    persist();
    return card;
}

PathCard PathCardsController::createCardFromConversion(const EditorDraft &draft,
                                                       const QString &id,
                                                       const QDateTime &createdAt,
                                                       const QDateTime &lastUsedAt)
{
    PathCard card;
    card.id = id;
    card.alias = draft.alias.trimmed();
    card.path = m_validator->normalizePath(draft.pathValue);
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

bool PathCardsController::updateCard(const EditorDraft &draft)
{
    auto it = std::find_if(m_cards.begin(), m_cards.end(), [&draft](const PathCard &card) { return card.id == draft.cardId; });
    if (it == m_cards.end()) {
        return false;
    }
    it->alias = draft.alias.trimmed();
    it->path = m_validator->normalizePath(draft.pathValue);
    it->groupId = draft.groupId.isEmpty() ? QStringLiteral("general") : draft.groupId;
    it->accentColor = draft.accentColor.isEmpty() ? QStringLiteral("#64748b") : draft.accentColor;
    it->updatedAt = QDateTime::currentDateTimeUtc();
    persist();
    return true;
}

bool PathCardsController::deleteCard(const QString &id, UndoAction *undoOut)
{
    const auto it = std::find_if(m_cards.begin(), m_cards.end(), [&id](const PathCard &card) { return card.id == id; });
    if (it == m_cards.end()) {
        return false;
    }
    if (undoOut) {
        undoOut->entityType = UndoEntityType::PathCard;
        undoOut->serializedEntityJson = QJsonDocument(it->toJson()).toJson(QJsonDocument::Compact);
        undoOut->originalIndex = std::distance(m_cards.begin(), it);
    }
    m_cards.erase(it);
    normalize();
    persist();
    return true;
}

bool PathCardsController::restoreCard(const UndoAction &undo)
{
    const QJsonDocument document = QJsonDocument::fromJson(undo.serializedEntityJson);
    if (!document.isObject()) {
        return false;
    }
    const int index = std::clamp(undo.originalIndex, 0, static_cast<int>(m_cards.size()));
    m_cards.insert(m_cards.begin() + index, PathCard::fromJson(document.object()));
    normalize();
    persist();
    return true;
}

bool PathCardsController::reorderCard(const QString &id, int newTypeLocalIndex)
{
    auto it = std::find_if(m_cards.begin(), m_cards.end(), [&id](const PathCard &card) { return card.id == id; });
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

PathActivationResult PathCardsController::open(const QString &id)
{
    auto card = findById(id);
    if (!card.has_value()) {
        return {false, QStringLiteral("Open failed"), QStringLiteral("Path card was not found."), QStringLiteral("missing_card")};
    }
    const PathProbeResult probe = m_validator->probePath(card->path);
    if (!probe.accessible || (probe.kind != TargetKind::Directory && probe.kind != TargetKind::File)) {
        const ValidationResult validation = m_validator->validateExecutionTarget(card->path);
        return {false,
                QStringLiteral("Unable to open target"),
                validation.errorMessages.value(0, QStringLiteral("Target is unavailable.")),
                validation.errorCodes.value(0, QStringLiteral("path_unavailable"))};
    }
    for (PathCard &item : m_cards) {
        if (item.id == id) {
            item.lastUsedAt = QDateTime::currentDateTimeUtc();
            break;
        }
    }
    persist();
    return m_activation->open(probe.normalizedPath, probe.kind);
}

PathActivationResult PathCardsController::pasteClipboardItems(const QString &id)
{
    auto card = findById(id);
    if (!card.has_value()) {
        return {false, QStringLiteral("Paste failed"), QStringLiteral("Path card was not found."), QStringLiteral("missing_card")};
    }
    return m_activation->pasteClipboardItems(card->path);
}

void PathCardsController::reassignGroup(const QString &fromGroupId, const QString &toGroupId)
{
    for (PathCard &card : m_cards) {
        if (card.groupId == fromGroupId) {
            card.groupId = toGroupId;
        }
    }
    persist();
}

void PathCardsController::replaceAll(QVector<PathCard> cards)
{
    m_cards = std::move(cards);
    persist();
}

void PathCardsController::reload() { m_cards = m_repo->loadAll(); }
void PathCardsController::persist() { normalize(); m_repo->saveAll(m_cards); }

void PathCardsController::normalize()
{
    for (int i = 0; i < m_cards.size(); ++i) {
        m_cards[i].orderIndex = i;
    }
}

}

