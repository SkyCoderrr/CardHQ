#pragma once

#include "presentation/view/CardListItem.h"

#include <QAbstractListModel>
#include <QVector>

namespace cardhq {

class VisibleItemsModel final : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        TypeRole,
        AliasRole,
        GroupIdRole,
        GroupNameRole,
        AccentColorRole,
        OrderIndexRole,
        VisibleOrderIndexRole,
        CreatedAtRole,
        UpdatedAtRole,
        LastUsedAtRole,
        PrimaryTextRole,
        SecondaryTextRole,
        IsAccessibleRole,
        PathTargetKindRole,
        PathAccessibleRole,
        BrokenTargetRole,
        PathStatusTextRole,
        IconKeyRole,
        UseShellIconRole,
        SupportsCopyRole,
        SupportsOpenRole,
        SupportsPasteIntoRole,
        HasWarningRole,
        WarningCodeRole,
        WarningTextRole
    };

    explicit VisibleItemsModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    void replaceAll(QVector<CardListItem> items);
    bool updatePathProbe(const QString &path, const PathProbeResult &probe);
    void clear();
    const QVector<CardListItem> &items() const;

private:
    QVector<CardListItem> m_items;
};

}

