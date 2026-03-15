#include "infrastructure/storage/CardOrderRepository.h"
#include "infrastructure/storage/GroupRepository.h"
#include "infrastructure/storage/PathCardRepository.h"
#include "infrastructure/storage/SnippetCardRepository.h"

#include "../TestEnvironment.h"

#include <QtTest>
#include <QDir>
#include <QFile>

using namespace cardhq;

class tst_SqliteStorage : public QObject
{
    Q_OBJECT

private slots:
    void init()
    {
        configureTestStorage(QStringLiteral("sqlite-storage"));
    }

    void repositories_roundTripThroughSqlite()
    {
        SnippetCardRepository snippetRepo;
        PathCardRepository pathRepo;
        GroupRepository groupRepo;
        CardOrderRepository orderRepo;

        SnippetCard snippet;
        snippet.id = QStringLiteral("snippet-1");
        snippet.alias = QStringLiteral("Alias");
        snippet.content = QStringLiteral("Content");
        snippet.groupId = QStringLiteral("general");
        snippet.accentColor = QStringLiteral("#111111");

        PathCard path;
        path.id = QStringLiteral("path-1");
        path.alias = QStringLiteral("Folder");
        path.path = QStringLiteral("C:/Temp");
        path.groupId = QStringLiteral("general");
        path.accentColor = QStringLiteral("#222222");

        Group group;
        group.id = QStringLiteral("general");
        group.name = QStringLiteral("General");
        group.orderIndex = 0;
        group.isDefault = true;

        CardOrderState state;
        state.allOrder = {{CardType::Snippet, snippet.id}, {CardType::Path, path.id}};
        state.snippetOrder = {{CardType::Snippet, snippet.id}};
        state.pathOrder = {{CardType::Path, path.id}};

        snippetRepo.saveAll({snippet});
        pathRepo.saveAll({path});
        groupRepo.saveAll({group});
        orderRepo.save(state);

        QCOMPARE(snippetRepo.loadAll().size(), 1);
        QCOMPARE(pathRepo.loadAll().size(), 1);
        QCOMPARE(groupRepo.loadAll().size(), 1);
        QCOMPARE(orderRepo.load({{CardType::Snippet, snippet.id}, {CardType::Path, path.id}}).allOrder.size(), 2);
    }

    void repositories_migrateExistingJsonData()
    {
        const QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        QDir().mkpath(dataDir);

        {
            QFile file(dataDir + QStringLiteral("/snippet_cards.json"));
            QVERIFY(file.open(QIODevice::WriteOnly | QIODevice::Text));
            file.write("[{\"id\":\"snippet-1\",\"alias\":\"Alias\",\"content\":\"Body\",\"groupId\":\"general\",\"accentColor\":\"#64748b\",\"orderIndex\":0}]");
        }
        {
            QFile file(dataDir + QStringLiteral("/groups.json"));
            QVERIFY(file.open(QIODevice::WriteOnly | QIODevice::Text));
            file.write("[{\"id\":\"general\",\"name\":\"General\",\"orderIndex\":0,\"isDefault\":true}]");
        }

        SnippetCardRepository snippetRepo;
        GroupRepository groupRepo;

        const QVector<SnippetCard> snippets = snippetRepo.loadAll();
        const QVector<Group> groups = groupRepo.loadAll();

        QCOMPARE(snippets.size(), 1);
        QCOMPARE(snippets.first().id, QStringLiteral("snippet-1"));
        QCOMPARE(groups.size(), 1);
        QCOMPARE(groups.first().id, QStringLiteral("general"));
    }
};

int run_tst_SqliteStorage(int argc, char **argv)
{
    tst_SqliteStorage tc;
    return QTest::qExec(&tc, argc, argv);
}

#include "tst_SqliteStorage.moc"

