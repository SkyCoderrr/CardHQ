#include "presentation/VisibleItemsModel.h"

#include <QtTest>

using namespace cardhq;

class tst_VisibleItemsModel : public QObject
{
    Q_OBJECT

private slots:
    void replaceAll_reordersAndUpdatesItems()
    {
        VisibleItemsModel model;

        CardListItem snippet;
        snippet.id = QStringLiteral("snippet-1");
        snippet.type = CardType::Snippet;
        snippet.alias = QStringLiteral("Snippet");
        snippet.groupId = QStringLiteral("general");
        snippet.groupName = QStringLiteral("General");
        snippet.accentColor = QStringLiteral("#111111");
        snippet.primaryText = QStringLiteral("Body");
        snippet.supportsCopy = true;

        CardListItem path;
        path.id = QStringLiteral("path-1");
        path.type = CardType::Path;
        path.alias = QStringLiteral("Folder");
        path.groupId = QStringLiteral("work");
        path.groupName = QStringLiteral("Work");
        path.accentColor = QStringLiteral("#222222");
        path.primaryText = QStringLiteral("C:/Temp");
        path.pathTargetKind = TargetKind::Directory;
        path.supportsOpen = true;

        model.replaceAll({snippet, path});
        QCOMPARE(model.rowCount(), 2);
        QCOMPARE(model.data(model.index(0, 0), VisibleItemsModel::IdRole).toString(), QStringLiteral("snippet-1"));

        path.alias = QStringLiteral("Folder Updated");
        path.visibleOrderIndex = 3;
        model.replaceAll({path, snippet});

        QCOMPARE(model.rowCount(), 2);
        QCOMPARE(model.data(model.index(0, 0), VisibleItemsModel::IdRole).toString(), QStringLiteral("path-1"));
        QCOMPARE(model.data(model.index(0, 0), VisibleItemsModel::AliasRole).toString(), QStringLiteral("Folder Updated"));
        QCOMPARE(model.data(model.index(0, 0), VisibleItemsModel::VisibleOrderIndexRole).toInt(), 3);
        QCOMPARE(model.data(model.index(1, 0), VisibleItemsModel::TypeRole).toString(), QStringLiteral("snippet"));
    }

    void updatePathProbe_updatesMatchingPathRows()
    {
        VisibleItemsModel model;

        CardListItem firstPath;
        firstPath.id = QStringLiteral("path-1");
        firstPath.type = CardType::Path;
        firstPath.alias = QStringLiteral("Missing");
        firstPath.primaryText = QStringLiteral("C:/Missing");
        firstPath.pathTargetKind = TargetKind::Directory;
        firstPath.supportsOpen = true;

        CardListItem secondPath = firstPath;
        secondPath.id = QStringLiteral("path-2");
        secondPath.primaryText = QStringLiteral("C:/Exists");

        CardListItem snippet;
        snippet.id = QStringLiteral("snippet-1");
        snippet.type = CardType::Snippet;
        snippet.alias = QStringLiteral("Snippet");
        snippet.primaryText = QStringLiteral("Text");
        snippet.supportsCopy = true;

        model.replaceAll({firstPath, secondPath, snippet});

        PathProbeResult missingProbe;
        missingProbe.normalizedPath = QStringLiteral("C:/Missing");
        missingProbe.kind = TargetKind::Missing;
        missingProbe.accessible = false;
        QVERIFY(model.updatePathProbe(QStringLiteral("C:/Missing"), missingProbe));
        QVERIFY(!model.data(model.index(0, 0), VisibleItemsModel::IsAccessibleRole).toBool());
        QCOMPARE(model.data(model.index(0, 0), VisibleItemsModel::PathTargetKindRole).toString(), QStringLiteral("missing"));
        QVERIFY(model.data(model.index(0, 0), VisibleItemsModel::BrokenTargetRole).toBool());
        QVERIFY(model.data(model.index(0, 0), VisibleItemsModel::HasWarningRole).toBool());
        QCOMPARE(model.data(model.index(0, 0), VisibleItemsModel::WarningCodeRole).toString(), QStringLiteral("path_unavailable"));

        QVERIFY(model.data(model.index(1, 0), VisibleItemsModel::IsAccessibleRole).toBool());
        QVERIFY(!model.data(model.index(2, 0), VisibleItemsModel::HasWarningRole).toBool());
        QVERIFY(!model.updatePathProbe(QStringLiteral("C:/Missing"), missingProbe));
    }
};

int run_tst_VisibleItemsModel(int argc, char **argv)
{
    tst_VisibleItemsModel tc;
    return QTest::qExec(&tc, argc, argv);
}

#include "tst_VisibleItemsModel.moc"
