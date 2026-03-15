#include "presentation/VisibleItemsModel.h"

#include <algorithm>

namespace cardhq {

namespace {
bool sameItem(const CardListItem &left, const CardListItem &right)
{
    return left.id == right.id
        && left.type == right.type
        && left.alias == right.alias
        && left.groupId == right.groupId
        && left.groupName == right.groupName
        && left.accentColor == right.accentColor
        && left.orderIndex == right.orderIndex
        && left.visibleOrderIndex == right.visibleOrderIndex
        && left.createdAt == right.createdAt
        && left.updatedAt == right.updatedAt
        && left.lastUsedAt == right.lastUsedAt
        && left.primaryText == right.primaryText
        && left.secondaryText == right.secondaryText
        && left.isAccessible == right.isAccessible
        && left.supportsCopy == right.supportsCopy
        && left.supportsOpen == right.supportsOpen
        && left.supportsPasteInto == right.supportsPasteInto
        && left.hasWarning == right.hasWarning
        && left.warningCode == right.warningCode
        && left.warningText == right.warningText;
}

bool applyPathAccessibility(CardListItem &item, bool isAccessible)
{
    const bool nextSupportsOpen = isAccessible;
    const bool nextHasWarning = !isAccessible;
    const QString nextWarningCode = nextHasWarning ? QStringLiteral("path_unavailable") : QString();
    const QString nextWarningText = nextHasWarning ? QStringLiteral("Destination folder is unavailable.") : QString();

    if (item.isAccessible == isAccessible
        && item.supportsOpen == nextSupportsOpen
        && item.hasWarning == nextHasWarning
        && item.warningCode == nextWarningCode
        && item.warningText == nextWarningText) {
        return false;
    }

    item.isAccessible = isAccessible;
    item.supportsOpen = nextSupportsOpen;
    item.hasWarning = nextHasWarning;
    item.warningCode = nextWarningCode;
    item.warningText = nextWarningText;
    return true;
}
}

VisibleItemsModel::VisibleItemsModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int VisibleItemsModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_items.size();
}

QVariant VisibleItemsModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_items.size()) {
        return {};
    }

    const CardListItem &item = m_items.at(index.row());
    switch (role) {
    case IdRole: return item.id;
    case TypeRole: return toString(item.type);
    case AliasRole: return item.alias;
    case GroupIdRole: return item.groupId;
    case GroupNameRole: return item.groupName;
    case AccentColorRole: return item.accentColor;
    case OrderIndexRole: return item.orderIndex;
    case VisibleOrderIndexRole: return item.visibleOrderIndex;
    case CreatedAtRole: return item.createdAt;
    case UpdatedAtRole: return item.updatedAt;
    case LastUsedAtRole: return item.lastUsedAt;
    case PrimaryTextRole: return item.primaryText;
    case SecondaryTextRole: return item.secondaryText;
    case IsAccessibleRole: return item.isAccessible;
    case SupportsCopyRole: return item.supportsCopy;
    case SupportsOpenRole: return item.supportsOpen;
    case SupportsPasteIntoRole: return item.supportsPasteInto;
    case HasWarningRole: return item.hasWarning;
    case WarningCodeRole: return item.warningCode;
    case WarningTextRole: return item.warningText;
    default: return {};
    }
}

QHash<int, QByteArray> VisibleItemsModel::roleNames() const
{
    return {
        {IdRole, "id"},
        {TypeRole, "type"},
        {AliasRole, "alias"},
        {GroupIdRole, "groupId"},
        {GroupNameRole, "groupName"},
        {AccentColorRole, "accentColor"},
        {OrderIndexRole, "orderIndex"},
        {VisibleOrderIndexRole, "visibleOrderIndex"},
        {CreatedAtRole, "createdAt"},
        {UpdatedAtRole, "updatedAt"},
        {LastUsedAtRole, "lastUsedAt"},
        {PrimaryTextRole, "primaryText"},
        {SecondaryTextRole, "secondaryText"},
        {IsAccessibleRole, "isAccessible"},
        {SupportsCopyRole, "supportsCopy"},
        {SupportsOpenRole, "supportsOpen"},
        {SupportsPasteIntoRole, "supportsPasteInto"},
        {HasWarningRole, "hasWarning"},
        {WarningCodeRole, "warningCode"},
        {WarningTextRole, "warningText"}
    };
}

void VisibleItemsModel::replaceAll(QVector<CardListItem> items)
{
    int i = m_items.size() - 1;
    while (i >= 0) {
        const auto it = std::find_if(items.begin(), items.end(), [this, i](const CardListItem &candidate) {
            return candidate.id == m_items.at(i).id && candidate.type == m_items.at(i).type;
        });
        if (it == items.end()) {
            beginRemoveRows(QModelIndex(), i, i);
            m_items.removeAt(i);
            endRemoveRows();
        }
        --i;
    }

    for (int targetIndex = 0; targetIndex < items.size(); ++targetIndex) {
        const CardListItem &target = items.at(targetIndex);

        if (targetIndex >= m_items.size()) {
            beginInsertRows(QModelIndex(), targetIndex, targetIndex);
            m_items.insert(targetIndex, target);
            endInsertRows();
            continue;
        }

        if (m_items.at(targetIndex).id == target.id && m_items.at(targetIndex).type == target.type) {
            if (!sameItem(m_items.at(targetIndex), target)) {
                m_items[targetIndex] = target;
                emit dataChanged(index(targetIndex, 0), index(targetIndex, 0));
            }
            continue;
        }

        int existingIndex = -1;
        for (int currentIndex = targetIndex + 1; currentIndex < m_items.size(); ++currentIndex) {
            if (m_items.at(currentIndex).id == target.id && m_items.at(currentIndex).type == target.type) {
                existingIndex = currentIndex;
                break;
            }
        }

        if (existingIndex >= 0) {
            beginMoveRows(QModelIndex(), existingIndex, existingIndex, QModelIndex(), targetIndex);
            m_items.move(existingIndex, targetIndex);
            endMoveRows();
            if (!sameItem(m_items.at(targetIndex), target)) {
                m_items[targetIndex] = target;
                emit dataChanged(index(targetIndex, 0), index(targetIndex, 0));
            }
            continue;
        }

        beginInsertRows(QModelIndex(), targetIndex, targetIndex);
        m_items.insert(targetIndex, target);
        endInsertRows();
    }

    while (m_items.size() > items.size()) {
        const int last = m_items.size() - 1;
        beginRemoveRows(QModelIndex(), last, last);
        m_items.removeAt(last);
        endRemoveRows();
    }
}

bool VisibleItemsModel::updatePathAccessibility(const QString &path, bool isAccessible)
{
    bool changed = false;
    const QVector<int> changedRoles = {
        IsAccessibleRole,
        SupportsOpenRole,
        HasWarningRole,
        WarningCodeRole,
        WarningTextRole
    };

    for (int row = 0; row < m_items.size(); ++row) {
        CardListItem &item = m_items[row];
        if (item.type != CardType::Path || item.primaryText != path) {
            continue;
        }

        if (!applyPathAccessibility(item, isAccessible)) {
            continue;
        }

        changed = true;
        emit dataChanged(index(row, 0), index(row, 0), changedRoles);
    }

    return changed;
}

void VisibleItemsModel::clear()
{
    replaceAll({});
}

const QVector<CardListItem> &VisibleItemsModel::items() const
{
    return m_items;
}

}

