#include "presentation/GroupsModel.h"

#include <QtTest>

using namespace cardhq;

class tst_GroupsModel : public QObject
{
    Q_OBJECT

private slots:
    void replaceAll_reordersAndUpdatesRows()
    {
        GroupsModel model;

        GroupListItem general;
        general.id = QStringLiteral("general");
        general.name = QStringLiteral("General");
        general.orderIndex = 0;
        general.isDefault = true;
        general.itemCountTotal = 3;

        GroupListItem work;
        work.id = QStringLiteral("work");
        work.name = QStringLiteral("Work");
        work.orderIndex = 1;
        work.isSelected = true;
        work.itemCountVisible = 2;
        work.itemCountTotal = 4;
        work.snippetCount = 1;
        work.pathCount = 3;

        model.replaceAll({general, work});
        QCOMPARE(model.rowCount(), 2);
        QCOMPARE(model.data(model.index(1, 0), GroupsModel::NameRole).toString(), QStringLiteral("Work"));

        work.name = QStringLiteral("Work Updated");
        work.itemCountVisible = 5;
        model.replaceAll({work, general});

        QCOMPARE(model.data(model.index(0, 0), GroupsModel::IdRole).toString(), QStringLiteral("work"));
        QCOMPARE(model.data(model.index(0, 0), GroupsModel::NameRole).toString(), QStringLiteral("Work Updated"));
        QCOMPARE(model.data(model.index(0, 0), GroupsModel::ItemCountVisibleRole).toInt(), 5);
        QVERIFY(model.data(model.index(1, 0), GroupsModel::IsDefaultRole).toBool());
    }
};

int run_tst_GroupsModel(int argc, char **argv)
{
    tst_GroupsModel tc;
    return QTest::qExec(&tc, argc, argv);
}

#include "tst_GroupsModel.moc"
