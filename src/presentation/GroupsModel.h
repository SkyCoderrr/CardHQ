#pragma once

#include "presentation/view/GroupListItem.h"

#include <QAbstractListModel>
#include <QVector>

namespace cardhq {

class GroupsModel final : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        OrderIndexRole,
        IsDefaultRole,
        IsSelectedRole,
        ItemCountVisibleRole,
        ItemCountTotalRole,
        SnippetCountRole,
        PathCountRole
    };

    explicit GroupsModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    void replaceAll(QVector<GroupListItem> items);
    void clear();

private:
    QVector<GroupListItem> m_items;
};

}

