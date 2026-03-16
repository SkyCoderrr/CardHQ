#include <QGuiApplication>
#include <QByteArray>
#include <QQuickStyle>

int run_tst_CatalogReadModelBuilder(int argc, char **argv);
int run_tst_GroupsModel(int argc, char **argv);
int run_tst_PathTargetServices(int argc, char **argv);
int run_tst_QmlComponents(int argc, char **argv);
int run_tst_ShellController(int argc, char **argv);
int run_tst_SqliteStorage(int argc, char **argv);
int run_tst_VisibleItemsModel(int argc, char **argv);

int main(int argc, char **argv)
{
    QQuickStyle::setStyle(QStringLiteral("Basic"));
    QGuiApplication app(argc, argv);

    const QByteArray suiteSelector = qgetenv("CARDHQ_TEST_SUITE");
    auto shouldRun = [&suiteSelector](const QString &suiteName) {
        return suiteSelector.isEmpty() || suiteSelector == suiteName.toUtf8();
    };

    int status = 0;
    if (shouldRun(QStringLiteral("CatalogReadModelBuilder"))) {
        const int suiteStatus = run_tst_CatalogReadModelBuilder(argc, argv);
        status |= suiteStatus;
    }
    if (shouldRun(QStringLiteral("GroupsModel"))) {
        const int suiteStatus = run_tst_GroupsModel(argc, argv);
        status |= suiteStatus;
    }
    if (shouldRun(QStringLiteral("PathTargetServices"))) {
        const int suiteStatus = run_tst_PathTargetServices(argc, argv);
        status |= suiteStatus;
    }
    if (shouldRun(QStringLiteral("QmlComponents"))) {
        const int suiteStatus = run_tst_QmlComponents(argc, argv);
        status |= suiteStatus;
    }
    if (shouldRun(QStringLiteral("ShellController"))) {
        const int suiteStatus = run_tst_ShellController(argc, argv);
        status |= suiteStatus;
    }
    if (shouldRun(QStringLiteral("SqliteStorage"))) {
        const int suiteStatus = run_tst_SqliteStorage(argc, argv);
        status |= suiteStatus;
    }
    if (shouldRun(QStringLiteral("VisibleItemsModel"))) {
        const int suiteStatus = run_tst_VisibleItemsModel(argc, argv);
        status |= suiteStatus;
    }
    return status;
}
