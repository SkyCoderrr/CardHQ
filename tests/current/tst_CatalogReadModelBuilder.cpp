#include "presentation/CatalogReadModelBuilder.h"

#include <QtTest>

using namespace cardhq;

class tst_CatalogReadModelBuilder : public QObject
{
    Q_OBJECT

private slots:
    void buildVisibleItems_filtersByViewGroupAndQuery()
    {
        CatalogReadModelBuilder builder;

        NavigationState navigation;
        navigation.activeView = QStringLiteral("all");
        navigation.selectedGroupId = QStringLiteral("work");
        navigation.searchQuery = QStringLiteral("deploy");

        Group general;
        general.id = QStringLiteral("general");
        general.name = QStringLiteral("General");
        general.orderIndex = 0;
        general.isDefault = true;

        Group work;
        work.id = QStringLiteral("work");
        work.name = QStringLiteral("Work");
        work.orderIndex = 1;

        SnippetCard snippet;
        snippet.id = QStringLiteral("snippet-1");
        snippet.alias = QStringLiteral("Deployment");
        snippet.content = QStringLiteral("Deploy checklist");
        snippet.groupId = QStringLiteral("work");
        snippet.accentColor = QStringLiteral("#123456");

        PathCard path;
        path.id = QStringLiteral("path-1");
        path.alias = QStringLiteral("Docs");
        path.path = QStringLiteral("C:/docs");
        path.groupId = QStringLiteral("general");

        const QVector<CardListItem> items = builder.buildVisibleItems(
            navigation,
            {general, work},
            {snippet},
            {path},
            {{CardType::Snippet, snippet.id}, {CardType::Path, path.id}},
            [](const QString &) {
                return std::optional<PathProbeResult>(PathProbeResult{
                    QStringLiteral("C:/docs"),
                    TargetKind::Directory,
                    true,
                    true,
                    false,
                    {},
                    1
                });
            });

        QCOMPARE(items.size(), 1);
        QCOMPARE(items.first().id, snippet.id);
        QCOMPARE(items.first().groupName, QStringLiteral("Work"));
        QCOMPARE(items.first().accentColor, QStringLiteral("#123456"));
    }

    void buildVisibleItems_marksUnavailablePaths()
    {
        CatalogReadModelBuilder builder;

        NavigationState navigation;
        navigation.activeView = QStringLiteral("all");
        navigation.selectedGroupId = QStringLiteral("general");

        Group general;
        general.id = QStringLiteral("general");
        general.name = QStringLiteral("General");
        general.orderIndex = 0;
        general.isDefault = true;

        PathCard path;
        path.id = QStringLiteral("path-1");
        path.alias = QStringLiteral("Missing");
        path.path = QStringLiteral("C:/missing");
        path.groupId = QStringLiteral("general");

        const QVector<CardListItem> items = builder.buildVisibleItems(
            navigation,
            {general},
            {},
            {path},
            {{CardType::Path, path.id}},
            [](const QString &) {
                return std::optional<PathProbeResult>(PathProbeResult{
                    QStringLiteral("C:/missing"),
                    TargetKind::Missing,
                    false,
                    false,
                    false,
                    {},
                    1
                });
            });

        QCOMPARE(items.size(), 1);
        QVERIFY(!items.first().isAccessible);
        QCOMPARE(toString(items.first().pathTargetKind), QStringLiteral("missing"));
        QVERIFY(items.first().brokenTarget);
        QVERIFY(items.first().hasWarning);
        QCOMPARE(items.first().warningCode, QStringLiteral("path_unavailable"));
    }

    void buildVisibleItems_marksFileTargetsWithShellIcons()
    {
        CatalogReadModelBuilder builder;

        NavigationState navigation;
        navigation.activeView = QStringLiteral("all");
        navigation.selectedGroupId = QStringLiteral("general");

        Group general;
        general.id = QStringLiteral("general");
        general.name = QStringLiteral("General");
        general.orderIndex = 0;
        general.isDefault = true;

        PathCard path;
        path.id = QStringLiteral("path-1");
        path.alias = QStringLiteral("Report");
        path.path = QStringLiteral("C:/files/report.txt");
        path.groupId = QStringLiteral("general");

        const QVector<CardListItem> items = builder.buildVisibleItems(
            navigation,
            {general},
            {},
            {path},
            {{CardType::Path, path.id}},
            [](const QString &) {
                return std::optional<PathProbeResult>(PathProbeResult{
                    QStringLiteral("C:/files/report.txt"),
                    TargetKind::File,
                    true,
                    true,
                    true,
                    QStringLiteral("icon-key"),
                    2
                });
            });

        QCOMPARE(items.size(), 1);
        QCOMPARE(toString(items.first().pathTargetKind), QStringLiteral("file"));
        QVERIFY(items.first().useShellIcon);
        QCOMPARE(items.first().iconKey, QStringLiteral("icon-key"));
        QVERIFY(!items.first().brokenTarget);
    }

    void buildGroups_countsSnippetAndPathCards()
    {
        CatalogReadModelBuilder builder;

        Group general;
        general.id = QStringLiteral("general");
        general.name = QStringLiteral("General");
        general.orderIndex = 0;
        general.isDefault = true;

        Group work;
        work.id = QStringLiteral("work");
        work.name = QStringLiteral("Work");
        work.orderIndex = 1;

        SnippetCard snippet;
        snippet.id = QStringLiteral("snippet-1");
        snippet.groupId = QStringLiteral("work");

        PathCard path;
        path.id = QStringLiteral("path-1");
        path.groupId = QStringLiteral("work");

        const QVector<GroupListItem> groups = builder.buildGroups(
            {general, work},
            {snippet},
            {path},
            QStringLiteral("work"));

        QCOMPARE(groups.size(), 2);
        QCOMPARE(groups.at(1).id, QStringLiteral("work"));
        QCOMPARE(groups.at(1).snippetCount, 1);
        QCOMPARE(groups.at(1).pathCount, 1);
        QCOMPARE(groups.at(1).itemCountTotal, 2);
        QVERIFY(groups.at(1).isSelected);
    }
};

int run_tst_CatalogReadModelBuilder(int argc, char **argv)
{
    tst_CatalogReadModelBuilder tc;
    return QTest::qExec(&tc, argc, argv);
}

#include "tst_CatalogReadModelBuilder.moc"

