#include "application/CardOrderingController.h"

#include "infrastructure/storage/CardOrderRepository.h"

#include <algorithm>

namespace cardhq {

CardOrderingController::CardOrderingController(CardOrderRepository *repo, QObject *parent)
    : QObject(parent)
    , m_repo(repo)
{
}

bool CardOrderingController::load(const QVector<CardRef> &liveCards)
{
    if (!m_repo) {
        return false;
    }
    m_state = m_repo->load(liveCards);
    return save();
}

QVector<CardRef> CardOrderingController::orderedRefs(OrderScope scope) const
{
    const QVector<CardRef> *items = scopeItems(scope);
    return items ? *items : QVector<CardRef>{};
}

bool CardOrderingController::reorder(OrderScope scope,
                                     const CardRef &moving,
                                     std::optional<CardRef> anchor,
                                     InsertPlacement placement)
{
    QVector<CardRef> *items = scopeItems(scope);
    if (!items || !scopeAllowsRef(scope, moving)) {
        return false;
    }
    if ((placement == InsertPlacement::Before || placement == InsertPlacement::After) && !anchor.has_value()) {
        return false;
    }
    if ((placement == InsertPlacement::Prepend || placement == InsertPlacement::Append) && anchor.has_value()) {
        anchor.reset();
    }
    if (anchor.has_value() && (!scopeAllowsRef(scope, *anchor) || moving == *anchor)) {
        return false;
    }

    const auto movingIt = std::find(items->begin(), items->end(), moving);
    if (movingIt == items->end()) {
        return false;
    }

    const int sourceIndex = std::distance(items->begin(), movingIt);
    items->erase(movingIt);

    int targetIndex = items->size();
    if (placement == InsertPlacement::Prepend) {
        targetIndex = 0;
    } else if (placement == InsertPlacement::Append) {
        targetIndex = items->size();
    } else {
        const auto anchorIt = std::find(items->begin(), items->end(), *anchor);
        if (anchorIt == items->end()) {
            items->insert(items->begin() + sourceIndex, moving);
            return false;
        }
        targetIndex = std::distance(items->begin(), anchorIt);
        if (placement == InsertPlacement::After) {
            ++targetIndex;
        }
    }

    const int itemCount = static_cast<int>(items->size());
    targetIndex = std::clamp(targetIndex, 0, itemCount);
    if (sourceIndex == targetIndex || (sourceIndex == items->size() && targetIndex == items->size())) {
        items->insert(items->begin() + std::min(sourceIndex, itemCount), moving);
        return false;
    }

    items->insert(items->begin() + targetIndex, moving);
    return save();
}

void CardOrderingController::onCardCreated(const CardRef &ref)
{
    if (ref.id.isEmpty()) {
        return;
    }
    removeFrom(&m_state.allOrder, ref);
    m_state.allOrder.append(ref);
    if (ref.type == CardType::Snippet) {
        removeFrom(&m_state.snippetOrder, ref);
        m_state.snippetOrder.append(ref);
    } else {
        removeFrom(&m_state.pathOrder, ref);
        m_state.pathOrder.append(ref);
    }
    save();
}

void CardOrderingController::onCardDeleted(const CardRef &ref)
{
    removeFrom(&m_state.allOrder, ref);
    removeFrom(&m_state.snippetOrder, ref);
    removeFrom(&m_state.pathOrder, ref);
    save();
}

void CardOrderingController::replaceCard(const CardRef &oldRef, const CardRef &newRef)
{
    const int allIndex = indexInScope(OrderScope::All, oldRef);

    removeFrom(&m_state.allOrder, oldRef);
    removeFrom(&m_state.snippetOrder, oldRef);
    removeFrom(&m_state.pathOrder, oldRef);

    insertAt(&m_state.allOrder, newRef, allIndex >= 0 ? std::optional<int>(allIndex) : std::nullopt);
    if (newRef.type == CardType::Snippet) {
        m_state.snippetOrder.append(newRef);
    } else {
        m_state.pathOrder.append(newRef);
    }
    save();
}

void CardOrderingController::onCardRestored(const CardRef &ref,
                                            std::optional<int> allIndex,
                                            std::optional<int> snippetIndex,
                                            std::optional<int> pathIndex)
{
    insertAt(&m_state.allOrder, ref, allIndex);
    if (ref.type == CardType::Snippet) {
        insertAt(&m_state.snippetOrder, ref, snippetIndex);
    } else {
        insertAt(&m_state.pathOrder, ref, pathIndex);
    }
    save();
}

void CardOrderingController::normalizeAgainst(const QVector<CardRef> &liveCards)
{
    if (!m_repo) {
        return;
    }
    m_state = m_repo->normalize(m_state, liveCards);
    save();
}

void CardOrderingController::replaceState(const CardOrderState &state, const QVector<CardRef> &liveCards)
{
    if (!m_repo) {
        return;
    }
    m_state = m_repo->normalize(state, liveCards);
    save();
}

int CardOrderingController::indexInScope(OrderScope scope, const CardRef &ref) const
{
    const QVector<CardRef> *items = scopeItems(scope);
    if (!items) {
        return -1;
    }
    const auto it = std::find(items->begin(), items->end(), ref);
    return it == items->end() ? -1 : std::distance(items->begin(), it);
}

bool CardOrderingController::save() const
{
    if (!m_repo) {
        return false;
    }
    m_repo->save(m_state);
    return true;
}

const CardOrderState &CardOrderingController::state() const
{
    return m_state;
}

QVector<CardRef> *CardOrderingController::scopeItems(OrderScope scope)
{
    switch (scope) {
    case OrderScope::Snippet:
        return &m_state.snippetOrder;
    case OrderScope::Path:
        return &m_state.pathOrder;
    case OrderScope::All:
    default:
        return &m_state.allOrder;
    }
}

const QVector<CardRef> *CardOrderingController::scopeItems(OrderScope scope) const
{
    switch (scope) {
    case OrderScope::Snippet:
        return &m_state.snippetOrder;
    case OrderScope::Path:
        return &m_state.pathOrder;
    case OrderScope::All:
    default:
        return &m_state.allOrder;
    }
}

bool CardOrderingController::scopeAllowsRef(OrderScope scope, const CardRef &ref)
{
    return scope == OrderScope::All
        || (scope == OrderScope::Snippet && ref.type == CardType::Snippet)
        || (scope == OrderScope::Path && ref.type == CardType::Path);
}

void CardOrderingController::removeFrom(QVector<CardRef> *items, const CardRef &ref)
{
    items->erase(std::remove(items->begin(), items->end(), ref), items->end());
}

void CardOrderingController::insertAt(QVector<CardRef> *items, const CardRef &ref, std::optional<int> index)
{
    removeFrom(items, ref);
    const int itemCount = static_cast<int>(items->size());
    const int insertIndex = std::clamp(index.value_or(itemCount), 0, itemCount);
    items->insert(items->begin() + insertIndex, ref);
}

}

