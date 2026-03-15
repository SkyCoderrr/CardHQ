#include "presentation/GroupsModel.h"

#include <algorithm>

namespace cardhq {

namespace {
bool sameItem(const GroupListItem &left, const GroupListItem &right)
{
    return left.id == right.id
        && left.name == right.name
        && left.orderIndex == right.orderIndex
        && left.isDefault == right.isDefault
        && left.isSelected == right.isSelected
        && left.itemCountVisible == right.itemCountVisible
        && left.itemCountTotal == right.itemCountTotal
        && left.snippetCount == right.snippetCount
        && left.pathCount == right.pathCount;
}
}

GroupsModel::GroupsModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int GroupsModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_items.size();
}

QVariant GroupsModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_items.size()) {
        return {};
    }

    const GroupListItem &item = m_items.at(index.row());
    switch (role) {
    case IdRole: return item.id;
    case NameRole: return item.name;
    case OrderIndexRole: return item.orderIndex;
    case IsDefaultRole: return item.isDefault;
    case IsSelectedRole: return item.isSelected;
    case ItemCountVisibleRole: return item.itemCountVisible;
    case ItemCountTotalRole: return item.itemCountTotal;
    case SnippetCountRole: return item.snippetCount;
    case PathCountRole: return item.pathCount;
    default: return {};
    }
}

QHash<int, QByteArray> GroupsModel::roleNames() const
{
    return {
        {IdRole, "id"},
        {NameRole, "name"},
        {OrderIndexRole, "orderIndex"},
        {IsDefaultRole, "isDefault"},
        {IsSelectedRole, "isSelected"},
        {ItemCountVisibleRole, "itemCountVisible"},
        {ItemCountTotalRole, "itemCountTotal"},
        {SnippetCountRole, "snippetCount"},
        {PathCountRole, "pathCount"}
    };
}

void GroupsModel::replaceAll(QVector<GroupListItem> items)
{
    int i = m_items.size() - 1;
    while (i >= 0) {
        const auto it = std::find_if(items.begin(), items.end(), [this, i](const GroupListItem &candidate) {
            return candidate.id == m_items.at(i).id;
        });
        if (it == items.end()) {
            beginRemoveRows(QModelIndex(), i, i);
            m_items.removeAt(i);
            endRemoveRows();
        }
        --i;
    }

    for (int targetIndex = 0; targetIndex < items.size(); ++targetIndex) {
        const GroupListItem &target = items.at(targetIndex);

        if (targetIndex >= m_items.size()) {
            beginInsertRows(QModelIndex(), targetIndex, targetIndex);
            m_items.insert(targetIndex, target);
            endInsertRows();
            continue;
        }

        if (m_items.at(targetIndex).id == target.id) {
            if (!sameItem(m_items.at(targetIndex), target)) {
                m_items[targetIndex] = target;
                emit dataChanged(index(targetIndex, 0), index(targetIndex, 0));
            }
            continue;
        }

        int existingIndex = -1;
        for (int currentIndex = targetIndex + 1; currentIndex < m_items.size(); ++currentIndex) {
            if (m_items.at(currentIndex).id == target.id) {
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

void GroupsModel::clear()
{
    replaceAll({});
}

}

