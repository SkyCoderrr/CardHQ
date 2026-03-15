#pragma once

#include "presentation/NavigationState.h"
#include "domain/paths/PathCard.h"
#include "domain/shared/CardRef.h"
#include "domain/shared/Group.h"
#include "domain/snippets/SnippetCard.h"
#include "presentation/view/CardListItem.h"
#include "presentation/view/GroupListItem.h"

#include <functional>

namespace cardhq {

class CatalogReadModelBuilder
{
public:
    using PathAccessibilityLookup = std::function<bool(const QString &)>;

    QVector<CardListItem> buildVisibleItems(const NavigationState &navigation,
                                            const QVector<Group> &groups,
                                            const QVector<SnippetCard> &snippets,
                                            const QVector<PathCard> &paths,
                                            const QVector<CardRef> &orderedRefs,
                                            const PathAccessibilityLookup &pathAccessibilityLookup) const;

    QVector<GroupListItem> buildGroups(const QVector<Group> &groups,
                                       const QVector<SnippetCard> &snippets,
                                       const QVector<PathCard> &paths,
                                       const QString &selectedGroupId) const;
};

}

