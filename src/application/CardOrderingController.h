#pragma once

#include "domain/shared/CardOrderState.h"
#include "domain/shared/InsertPlacement.h"
#include "domain/shared/OrderScope.h"

#include <QObject>
#include <optional>

namespace cardhq {

class CardOrderRepository;

class CardOrderingController : public QObject
{
    Q_OBJECT
public:
    explicit CardOrderingController(CardOrderRepository *repo, QObject *parent = nullptr);

    bool load(const QVector<CardRef> &liveCards);
    QVector<CardRef> orderedRefs(OrderScope scope) const;
    bool reorder(OrderScope scope,
                 const CardRef &moving,
                 std::optional<CardRef> anchor,
                 InsertPlacement placement);
    void onCardCreated(const CardRef &ref);
    void onCardDeleted(const CardRef &ref);
    void replaceCard(const CardRef &oldRef, const CardRef &newRef);
    void onCardRestored(const CardRef &ref,
                        std::optional<int> allIndex,
                        std::optional<int> snippetIndex,
                        std::optional<int> pathIndex);
    void normalizeAgainst(const QVector<CardRef> &liveCards);
    void replaceState(const CardOrderState &state, const QVector<CardRef> &liveCards);
    int indexInScope(OrderScope scope, const CardRef &ref) const;
    bool save() const;
    const CardOrderState &state() const;

private:
    QVector<CardRef> *scopeItems(OrderScope scope);
    const QVector<CardRef> *scopeItems(OrderScope scope) const;
    static bool scopeAllowsRef(OrderScope scope, const CardRef &ref);
    static void removeFrom(QVector<CardRef> *items, const CardRef &ref);
    static void insertAt(QVector<CardRef> *items, const CardRef &ref, std::optional<int> index);

    CardOrderRepository *m_repo = nullptr;
    CardOrderState m_state;
};

}
