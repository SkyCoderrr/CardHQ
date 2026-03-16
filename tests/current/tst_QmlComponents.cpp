#include "presentation/GroupsModel.h"

#include <QtTest>
#include <QQmlComponent>
#include <QQmlContext>
#include <QQmlEngine>
#include <QQuickItem>

using namespace cardhq;

namespace {

QString sourcePath(const QString &relativePath)
{
    return QString::fromUtf8(QT_TESTCASE_SOURCEDIR) + QLatin1Char('/') + relativePath;
}

QString supportPath(const QString &relativePath)
{
    return QString::fromUtf8(QT_TESTCASE_SOURCEDIR) + QLatin1Char('/') + relativePath;
}

QObject *findObjectByText(QObject *root, const QString &text)
{
    if (!root) {
        return nullptr;
    }

    if (root->property("text").isValid() && root->property("text").toString() == text) {
        return root;
    }

    const auto children = root->children();
    for (QObject *child : children) {
        if (QObject *match = findObjectByText(child, text)) {
            return match;
        }
    }
    return nullptr;
}

QObject *findObjectByPlaceholder(QObject *root, const QString &placeholder)
{
    if (!root) {
        return nullptr;
    }

    if (root->property("placeholderText").isValid()
        && root->property("placeholderText").toString() == placeholder) {
        return root;
    }

    const auto children = root->children();
    for (QObject *child : children) {
        if (QObject *match = findObjectByPlaceholder(child, placeholder)) {
            return match;
        }
    }
    return nullptr;
}

class MockShellFacade final : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString themeMode READ themeMode WRITE setThemeMode NOTIFY themeModeChanged)
    Q_PROPERTY(QString searchQuery READ searchQuery WRITE setSearchQueryValue NOTIFY searchQueryChanged)
    Q_PROPERTY(bool alwaysOnTop READ alwaysOnTop WRITE setAlwaysOnTop NOTIFY alwaysOnTopChanged)
    Q_PROPERTY(bool toastVisible READ toastVisible WRITE setToastVisible NOTIFY toastChanged)
    Q_PROPERTY(QString toastKind READ toastKind WRITE setToastKind NOTIFY toastChanged)
    Q_PROPERTY(QString toastTitle READ toastTitle WRITE setToastTitle NOTIFY toastChanged)
    Q_PROPERTY(QString toastSubtitle READ toastSubtitle WRITE setToastSubtitle NOTIFY toastChanged)
    Q_PROPERTY(bool toastUndoAvailable READ toastUndoAvailable WRITE setToastUndoAvailable NOTIFY toastChanged)
    Q_PROPERTY(QString toastUndoLabel READ toastUndoLabel WRITE setToastUndoLabel NOTIFY toastChanged)
    Q_PROPERTY(bool hasUndoAction READ hasUndoAction WRITE setHasUndoAction NOTIFY toastChanged)
    Q_PROPERTY(QString activeView READ activeView WRITE setActiveViewValue NOTIFY activeViewChanged)
    Q_PROPERTY(QString selectedGroupId READ selectedGroupId WRITE setSelectedGroupIdValue NOTIFY selectedGroupIdChanged)
    Q_PROPERTY(QAbstractItemModel *groupsModel READ groupsModel CONSTANT)

public:
    explicit MockShellFacade(QObject *parent = nullptr)
        : QObject(parent)
    {
        GroupListItem general;
        general.id = QStringLiteral("general");
        general.name = QStringLiteral("General");
        general.isDefault = true;

        GroupListItem work;
        work.id = QStringLiteral("work");
        work.name = QStringLiteral("Work");
        work.isSelected = true;

        m_groupsModel.replaceAll({general, work});
    }

    QString themeMode() const { return m_themeMode; }
    QString searchQuery() const { return m_searchQuery; }
    bool alwaysOnTop() const { return m_alwaysOnTop; }
    bool toastVisible() const { return m_toastVisible; }
    QString toastKind() const { return m_toastKind; }
    QString toastTitle() const { return m_toastTitle; }
    QString toastSubtitle() const { return m_toastSubtitle; }
    bool toastUndoAvailable() const { return m_toastUndoAvailable; }
    QString toastUndoLabel() const { return m_toastUndoLabel; }
    bool hasUndoAction() const { return m_hasUndoAction; }
    QString activeView() const { return m_activeView; }
    QString selectedGroupId() const { return m_selectedGroupId; }
    QAbstractItemModel *groupsModel() { return &m_groupsModel; }

    void setThemeMode(const QString &value)
    {
        if (m_themeMode == value) {
            return;
        }
        m_themeMode = value;
        emit themeModeChanged();
    }

    void setSearchQueryValue(const QString &value)
    {
        if (m_searchQuery == value) {
            return;
        }
        m_searchQuery = value;
        emit searchQueryChanged();
    }

    void setAlwaysOnTop(bool value)
    {
        if (m_alwaysOnTop == value) {
            return;
        }
        m_alwaysOnTop = value;
        emit alwaysOnTopChanged();
    }

    void setToastVisible(bool value)
    {
        if (m_toastVisible == value) {
            return;
        }
        m_toastVisible = value;
        emit toastChanged();
    }

    void setToastKind(const QString &value)
    {
        m_toastKind = value;
        emit toastChanged();
    }

    void setToastTitle(const QString &value)
    {
        m_toastTitle = value;
        emit toastChanged();
    }

    void setToastSubtitle(const QString &value)
    {
        m_toastSubtitle = value;
        emit toastChanged();
    }

    void setToastUndoAvailable(bool value)
    {
        if (m_toastUndoAvailable == value) {
            return;
        }
        m_toastUndoAvailable = value;
        emit toastChanged();
    }

    void setToastUndoLabel(const QString &value)
    {
        m_toastUndoLabel = value;
        emit toastChanged();
    }

    void setHasUndoAction(bool value)
    {
        if (m_hasUndoAction == value) {
            return;
        }
        m_hasUndoAction = value;
        emit toastChanged();
    }

    void setActiveViewValue(const QString &value)
    {
        if (m_activeView == value) {
            return;
        }
        m_activeView = value;
        emit activeViewChanged();
    }

    void setSelectedGroupIdValue(const QString &value)
    {
        if (m_selectedGroupId == value) {
            return;
        }
        m_selectedGroupId = value;
        emit selectedGroupIdChanged();
    }

    Q_INVOKABLE void setSearchQuery(const QString &value)
    {
        lastSearchQuery = value;
        setSearchQueryValue(value);
    }

    Q_INVOKABLE void toggleAlwaysOnTop()
    {
        toggleAlwaysOnTopCalls += 1;
    }

    Q_INVOKABLE void openCreateCardDialog(const QString &cardType)
    {
        lastCreateCardType = cardType;
    }

    Q_INVOKABLE void openSetupDialog()
    {
        openSetupDialogCalls += 1;
    }

    Q_INVOKABLE void activateCard(const QString &, const QString &) {}
    Q_INVOKABLE void openEditCardDialog(const QString &, const QString &) { openEditCalls += 1; }
    Q_INVOKABLE void deleteCard(const QString &, const QString &) { deleteCalls += 1; }
    Q_INVOKABLE void browseForFile() {}
    Q_INVOKABLE void browseForFolder() {}
    Q_INVOKABLE void undoLastAction() { undoCalls += 1; }
    Q_INVOKABLE void dismissToast() { dismissCalls += 1; }
    Q_INVOKABLE void setActiveView(const QString &value)
    {
        lastActiveView = value;
        setActiveViewValue(value);
    }
    Q_INVOKABLE void setSelectedGroupId(const QString &value)
    {
        lastSelectedGroupId = value;
        setSelectedGroupIdValue(value);
    }

    QString lastSearchQuery;
    QString lastCreateCardType;
    QString lastActiveView;
    QString lastSelectedGroupId;
    int toggleAlwaysOnTopCalls = 0;
    int openSetupDialogCalls = 0;
    int undoCalls = 0;
    int dismissCalls = 0;
    int openEditCalls = 0;
    int deleteCalls = 0;

signals:
    void themeModeChanged();
    void searchQueryChanged();
    void alwaysOnTopChanged();
    void toastChanged();
    void activeViewChanged();
    void selectedGroupIdChanged();

private:
    QString m_themeMode = QStringLiteral("dark");
    QString m_searchQuery;
    bool m_alwaysOnTop = false;
    bool m_toastVisible = false;
    QString m_toastKind = QStringLiteral("success");
    QString m_toastTitle = QStringLiteral("Done");
    QString m_toastSubtitle = QStringLiteral("Subtitle");
    bool m_toastUndoAvailable = false;
    QString m_toastUndoLabel = QStringLiteral("Undo");
    bool m_hasUndoAction = false;
    QString m_activeView = QStringLiteral("all");
    QString m_selectedGroupId = QStringLiteral("general");
    GroupsModel m_groupsModel;
};

class QmlHarness
{
public:
    QmlHarness()
    {
        engine.addImportPath(supportPath(QStringLiteral("tests/ui/support")));
        engine.rootContext()->setContextProperty(QStringLiteral("ShellFacade"), &facade);
    }

    QObject *create(const QString &relativePath)
    {
        QQmlComponent component(&engine, QUrl::fromLocalFile(sourcePath(relativePath)));
        QObject *object = component.create(engine.rootContext());
        return object;
    }

    QQmlEngine engine;
    MockShellFacade facade;
};

}

class tst_QmlComponents : public QObject
{
    Q_OBJECT

private slots:
    void headerBar_bindsAndInvokesFacade()
    {
        QmlHarness harness;
        std::unique_ptr<QObject> root(harness.create(QStringLiteral("ui/qml/shell/HeaderBar.qml")));
        QVERIFY(root);

        QObject *searchField = findObjectByPlaceholder(root.get(), QStringLiteral("Search snippets & paths..."));
        QVERIFY(searchField);
        searchField->setProperty("text", QStringLiteral("deploy"));
        QVERIFY(QMetaObject::invokeMethod(searchField, "textEdited"));
        QCOMPARE(harness.facade.lastSearchQuery, QStringLiteral("deploy"));

        QObject *pinButton = findObjectByText(root.get(), QString::fromUtf8("\xF0\x9F\x93\x8C"));
        QVERIFY(pinButton);
        QVERIFY(QMetaObject::invokeMethod(pinButton, "clicked"));
        QCOMPARE(harness.facade.toggleAlwaysOnTopCalls, 1);

        harness.facade.setAlwaysOnTop(true);
        QCoreApplication::processEvents();
        QCOMPARE(pinButton->property("text").toString(), QString::fromUtf8("\xF0\x9F\x93\x8D"));

        QObject *addButton = findObjectByText(root.get(), QStringLiteral("+ Add Card"));
        QVERIFY(addButton);
        QVERIFY(QMetaObject::invokeMethod(addButton, "clicked"));
        QCOMPARE(harness.facade.lastCreateCardType, QStringLiteral("snippet"));

        QObject *settingsButton = findObjectByText(root.get(), QStringLiteral("\u2699"));
        QVERIFY(settingsButton);
        QVERIFY(QMetaObject::invokeMethod(settingsButton, "clicked"));
        QCOMPARE(harness.facade.openSetupDialogCalls, 1);
    }

    void cardTile_masksDefaultGroupAndInvokesActions()
    {
        QmlHarness harness;
        std::unique_ptr<QObject> root(harness.create(QStringLiteral("ui/qml/cards/CardTile.qml")));
        QVERIFY(root);

        root->setProperty("cardId", QStringLiteral("snippet-1"));
        root->setProperty("cardType", QStringLiteral("snippet"));
        root->setProperty("aliasText", QStringLiteral("Alias"));
        root->setProperty("groupNameText", QStringLiteral("General"));
        root->setProperty("primaryTextContent", QStringLiteral("Body"));
        QCoreApplication::processEvents();

        QObject *snippetIcon = findObjectByText(root.get(), QString::fromUtf8("\xF0\x9F\x93\x84"));
        QVERIFY(snippetIcon);

        QObject *generalTag = findObjectByText(root.get(), QStringLiteral("All"));
        QVERIFY(generalTag);
        QVERIFY(!generalTag->property("visible").toBool());

        root->setProperty("groupNameText", QStringLiteral("Work"));
        QCoreApplication::processEvents();
        QObject *workTag = findObjectByText(root.get(), QStringLiteral("Work"));
        QVERIFY(workTag);

        QObject *editButton = findObjectByText(root.get(), QStringLiteral("Edit"));
        QObject *deleteButton = findObjectByText(root.get(), QStringLiteral("Delete"));
        QVERIFY(editButton);
        QVERIFY(deleteButton);
        QVERIFY(QMetaObject::invokeMethod(editButton, "clicked"));
        QVERIFY(QMetaObject::invokeMethod(deleteButton, "clicked"));
        QCOMPARE(harness.facade.openEditCalls, 1);
        QCOMPARE(harness.facade.deleteCalls, 1);
    }

    void undoToast_bindsVisibilityAndActions()
    {
        QmlHarness harness;
        harness.facade.setToastVisible(true);
        harness.facade.setToastTitle(QStringLiteral("Deleted"));
        harness.facade.setToastSubtitle(QStringLiteral("Card removed."));

        std::unique_ptr<QObject> root(harness.create(QStringLiteral("ui/qml/common/UndoToast.qml")));
        QVERIFY(root);
        QVERIFY(root->property("visible").toBool());

        QObject *closeButton = findObjectByText(root.get(), QStringLiteral("\u2715"));
        QVERIFY(closeButton);
        const qreal closeXWithoutUndo = closeButton->property("x").toReal();

        harness.facade.setToastUndoAvailable(true);
        QCoreApplication::processEvents();

        QObject *undoButton = findObjectByText(root.get(), QStringLiteral("Undo"));
        QVERIFY(undoButton);
        QVERIFY(undoButton->property("visible").toBool());
        QCOMPARE(closeButton->property("x").toReal(), closeXWithoutUndo);

        QVERIFY(QMetaObject::invokeMethod(undoButton, "clicked"));
        QVERIFY(QMetaObject::invokeMethod(closeButton, "clicked"));
        QCOMPARE(harness.facade.undoCalls, 1);
        QCOMPARE(harness.facade.dismissCalls, 1);
    }

    void sidebar_rendersStaticStructure()
    {
        QmlHarness harness;
        std::unique_ptr<QObject> root(harness.create(QStringLiteral("ui/qml/shell/Sidebar.qml")));
        QVERIFY(root);
        root->setProperty("width", 240);
        root->setProperty("height", 640);
        QCoreApplication::processEvents();

        QVERIFY(findObjectByText(root.get(), QStringLiteral("CardHQ")));
        QVERIFY(findObjectByText(root.get(), QStringLiteral("GROUPS")));
        QVERIFY(findObjectByText(root.get(), QStringLiteral("Group Manager")));
    }
};

int run_tst_QmlComponents(int argc, char **argv)
{
    tst_QmlComponents tc;
    return QTest::qExec(&tc, argc, argv);
}

#include "tst_QmlComponents.moc"
