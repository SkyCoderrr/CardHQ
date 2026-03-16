#include "presentation/CatalogReadModelBuilder.h"

#include <QHash>

namespace cardhq {

namespace {
QString safeAccent(const QString &value)
{
    return value.isEmpty() ? QStringLiteral("#64748b") : value;
}

QHash<QString, QString> buildGroupNameMap(const QVector<Group> &groups)
{
    QHash<QString, QString> names;
    names.reserve(groups.size());
    for (const Group &group : groups) {
        names.insert(group.id, group.name);
    }
    if (!names.contains(QStringLiteral("general"))) {
        names.insert(QStringLiteral("general"), QStringLiteral("General"));
    }
    return names;
}

bool matchesSearch(const QString &query, const QString &haystack)
{
    return query.trimmed().isEmpty() || haystack.contains(query, Qt::CaseInsensitive);
}
}

QVector<CardListItem> CatalogReadModelBuilder::buildVisibleItems(const NavigationState &navigation,
                                                                 const QVector<Group> &groups,
                                                                 const QVector<SnippetCard> &snippets,
                                                                 const QVector<PathCard> &paths,
                                                                 const QVector<CardRef> &orderedRefs,
                                                                 const PathProbeLookup &pathProbeLookup) const
{
    const QHash<QString, QString> groupNames = buildGroupNameMap(groups);

    QHash<QString, SnippetCard> snippetsById;
    snippetsById.reserve(snippets.size());
    for (const SnippetCard &card : snippets) {
        snippetsById.insert(card.id, card);
    }

    QHash<QString, PathCard> pathsById;
    pathsById.reserve(paths.size());
    for (const PathCard &card : paths) {
        pathsById.insert(card.id, card);
    }

    auto groupNameFor = [&groupNames](const QString &groupId) {
        return groupNames.value(groupId, QStringLiteral("General"));
    };
    auto groupMatches = [&navigation](const QString &groupId) {
        return navigation.selectedGroupId == QStringLiteral("general") || groupId == navigation.selectedGroupId;
    };

    QVector<CardListItem> items;
    items.reserve(orderedRefs.size());

    for (const CardRef &ref : orderedRefs) {
        if (ref.type == CardType::Snippet) {
            const auto it = snippetsById.constFind(ref.id);
            if (it == snippetsById.constEnd()) {
                continue;
            }

            const SnippetCard &card = it.value();
            const QString groupName = groupNameFor(card.groupId);
            const QString aggregate = card.alias + QLatin1Char(' ') + card.content + QLatin1Char(' ') + groupName;
            if (!groupMatches(card.groupId) || !matchesSearch(navigation.searchQuery, aggregate)) {
                continue;
            }

            CardListItem item;
            item.id = card.id;
            item.type = CardType::Snippet;
            item.alias = card.alias;
            item.groupId = card.groupId;
            item.groupName = groupName;
            item.accentColor = safeAccent(card.accentColor);
            item.orderIndex = items.size();
            item.visibleOrderIndex = items.size();
            item.createdAt = card.createdAt;
            item.updatedAt = card.updatedAt;
            item.lastUsedAt = card.lastUsedAt;
            item.primaryText = card.content;
            item.supportsCopy = true;
            items.append(item);
            continue;
        }

        const auto it = pathsById.constFind(ref.id);
        if (it == pathsById.constEnd()) {
            continue;
        }

        const PathCard &card = it.value();
        const QString groupName = groupNameFor(card.groupId);
        const QString aggregate = card.alias + QLatin1Char(' ') + card.path + QLatin1Char(' ') + groupName;
        if (!groupMatches(card.groupId) || !matchesSearch(navigation.searchQuery, aggregate)) {
            continue;
        }

        CardListItem item;
        item.id = card.id;
        item.type = CardType::Path;
        item.alias = card.alias;
        item.groupId = card.groupId;
        item.groupName = groupName;
        item.accentColor = safeAccent(card.accentColor);
        item.orderIndex = items.size();
        item.visibleOrderIndex = items.size();
        item.createdAt = card.createdAt;
        item.updatedAt = card.updatedAt;
        item.lastUsedAt = card.lastUsedAt;
        item.primaryText = card.path;
        const std::optional<PathProbeResult> probe = pathProbeLookup ? pathProbeLookup(card.path) : std::nullopt;
        const PathProbeResult resolved = probe.value_or(PathProbeResult{
            card.path,
            TargetKind::Directory,
            true,
            true,
            false,
            {},
            0
        });
        item.isAccessible = resolved.accessible;
        item.pathTargetKind = resolved.kind;
        item.pathAccessible = resolved.accessible;
        item.brokenTarget = resolved.kind == TargetKind::Invalid
            || resolved.kind == TargetKind::Missing
            || resolved.kind == TargetKind::Inaccessible;
        item.pathStatusText = item.brokenTarget ? QStringLiteral("Unable to open target") : QString();
        item.iconKey = resolved.iconKey;
        item.useShellIcon = resolved.kind == TargetKind::File && resolved.iconAvailable && !resolved.iconKey.isEmpty();
        item.supportsOpen = !item.brokenTarget;
        item.hasWarning = item.brokenTarget;
        item.warningCode = item.hasWarning ? QStringLiteral("path_unavailable") : QString();
        item.warningText = item.hasWarning ? QStringLiteral("Unable to open target") : QString();
        items.append(item);
    }

    return items;
}

QVector<GroupListItem> CatalogReadModelBuilder::buildGroups(const QVector<Group> &groups,
                                                            const QVector<SnippetCard> &snippets,
                                                            const QVector<PathCard> &paths,
                                                            const QString &selectedGroupId) const
{
    QVector<GroupListItem> items;
    items.reserve(groups.size());

    for (const Group &group : groups) {
        GroupListItem item;
        item.id = group.id;
        item.name = group.name;
        item.orderIndex = group.orderIndex;
        item.isDefault = group.isDefault;
        item.isSelected = group.id == selectedGroupId;

        for (const SnippetCard &card : snippets) {
            if (card.groupId == group.id) {
                ++item.snippetCount;
                ++item.itemCountTotal;
            }
        }

        for (const PathCard &card : paths) {
            if (card.groupId == group.id) {
                ++item.pathCount;
                ++item.itemCountTotal;
            }
        }

        item.itemCountVisible = item.itemCountTotal;
        items.append(item);
    }

    return items;
}

}

