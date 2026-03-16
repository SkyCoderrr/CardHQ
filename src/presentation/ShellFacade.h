#pragma once

#include <QAbstractListModel>
#include <QObject>

class QWindow;

namespace cardhq {

class ShellController;
class GroupsModel;
class VisibleItemsModel;
class EditorDraftStateObject;
class SettingsDraftStateObject;
class GroupManagerStateObject;

class ShellFacade : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool appReady READ appReady NOTIFY appReadyChanged)
    Q_PROPERTY(QString activeView READ activeView NOTIFY activeViewChanged)
    Q_PROPERTY(QString selectedGroupId READ selectedGroupId NOTIFY selectedGroupIdChanged)
    Q_PROPERTY(QString searchQuery READ searchQuery NOTIFY searchQueryChanged)
    Q_PROPERTY(bool alwaysOnTop READ alwaysOnTop NOTIFY settingsChanged)
    Q_PROPERTY(QString themeMode READ themeMode NOTIFY settingsChanged)
    Q_PROPERTY(bool closeToTray READ closeToTray NOTIFY settingsChanged)
    Q_PROPERTY(bool minimizeToTray READ minimizeToTray NOTIFY settingsChanged)
    Q_PROPERTY(bool snippetPasteMode READ snippetPasteMode NOTIFY settingsChanged)
    Q_PROPERTY(bool restoreClipboard READ restoreClipboard NOTIFY settingsChanged)
    Q_PROPERTY(bool settingsDialogOpen READ settingsDialogOpen NOTIFY dialogStateChanged)
    Q_PROPERTY(bool editorDialogOpen READ editorDialogOpen NOTIFY dialogStateChanged)
    Q_PROPERTY(bool groupManagerDialogOpen READ groupManagerDialogOpen NOTIFY dialogStateChanged)
    Q_PROPERTY(bool isBusy READ isBusy NOTIFY busyStateChanged)
    Q_PROPERTY(QString busyReason READ busyReason NOTIFY busyStateChanged)
    Q_PROPERTY(QString lastErrorCode READ lastErrorCode NOTIFY errorOccurred)
    Q_PROPERTY(QString lastErrorMessage READ lastErrorMessage NOTIFY errorOccurred)
    Q_PROPERTY(QString windowTitle READ windowTitle CONSTANT)
    Q_PROPERTY(int cardCountVisible READ cardCountVisible NOTIFY visibleItemsChanged)
    Q_PROPERTY(int cardCountTotal READ cardCountTotal NOTIFY visibleItemsChanged)
    Q_PROPERTY(bool hasUndoAction READ hasUndoAction NOTIFY undoAvailabilityChanged)
    Q_PROPERTY(bool toastVisible READ toastVisible NOTIFY toastChanged)
    Q_PROPERTY(QString toastKind READ toastKind NOTIFY toastChanged)
    Q_PROPERTY(QString toastTitle READ toastTitle NOTIFY toastChanged)
    Q_PROPERTY(QString toastSubtitle READ toastSubtitle NOTIFY toastChanged)
    Q_PROPERTY(bool toastUndoAvailable READ toastUndoAvailable NOTIFY toastChanged)
    Q_PROPERTY(QString toastUndoLabel READ toastUndoLabel NOTIFY toastChanged)
    Q_PROPERTY(QAbstractListModel *groupsModel READ groupsModel NOTIFY groupsModelChanged)
    Q_PROPERTY(QAbstractListModel *visibleItemsModel READ visibleItemsModel NOTIFY visibleItemsChanged)
    Q_PROPERTY(QObject *editorDraft READ editorDraft NOTIFY editorDraftChanged)
    Q_PROPERTY(QObject *settingsDraft READ settingsDraft NOTIFY settingsDraftChanged)
    Q_PROPERTY(QObject *groupManagerState READ groupManagerState NOTIFY groupManagerStateChanged)

public:
    explicit ShellFacade(ShellController *controller, QObject *parent = nullptr);

    bool appReady() const;
    QString activeView() const;
    QString selectedGroupId() const;
    QString searchQuery() const;
    bool alwaysOnTop() const;
    QString themeMode() const;
    bool closeToTray() const;
    bool minimizeToTray() const;
    bool snippetPasteMode() const;
    bool restoreClipboard() const;
    bool settingsDialogOpen() const;
    bool editorDialogOpen() const;
    bool groupManagerDialogOpen() const;
    bool isBusy() const;
    QString busyReason() const;
    QString lastErrorCode() const;
    QString lastErrorMessage() const;
    QString windowTitle() const;
    int cardCountVisible() const;
    int cardCountTotal() const;
    bool hasUndoAction() const;
    bool toastVisible() const;
    QString toastKind() const;
    QString toastTitle() const;
    QString toastSubtitle() const;
    bool toastUndoAvailable() const;
    QString toastUndoLabel() const;
    QAbstractListModel *groupsModel() const;
    QAbstractListModel *visibleItemsModel() const;
    QObject *editorDraft() const;
    QObject *settingsDraft() const;
    QObject *groupManagerState() const;

    Q_INVOKABLE void setActiveView(const QString &view);
    Q_INVOKABLE void setSelectedGroupId(const QString &groupId);
    Q_INVOKABLE void setSearchQuery(const QString &query);
    Q_INVOKABLE void openCreateCardDialog(const QString &cardType = QStringLiteral("snippet"));
    Q_INVOKABLE void openEditCardDialog(const QString &cardId, const QString &cardType);
    Q_INVOKABLE void closeEditorDialog();
    Q_INVOKABLE void setEditorDraftField(const QString &field, const QVariant &value);
    Q_INVOKABLE bool saveCard();
    Q_INVOKABLE void browseForFile();
    Q_INVOKABLE void browseForFolder();
    Q_INVOKABLE bool activateCard(const QString &cardId, const QString &cardType);
    Q_INVOKABLE bool pasteIntoPathCard(const QString &cardId);
    Q_INVOKABLE bool handleExternalDrop(const QString &cardId, const QStringList &droppedPaths);
    Q_INVOKABLE bool deleteCard(const QString &cardId, const QString &cardType);
    Q_INVOKABLE bool reorderCard(const QVariantMap &reorderInput);
    Q_INVOKABLE void openGroupManagerDialog();
    Q_INVOKABLE void closeGroupManagerDialog();
    Q_INVOKABLE void setGroupManagerCreateName(const QString &value);
    Q_INVOKABLE void setGroupManagerEditing(const QString &groupId);
    Q_INVOKABLE void setGroupManagerEditingName(const QString &value);
    Q_INVOKABLE void cancelGroupRename();
    Q_INVOKABLE bool createGroup(const QString &name);
    Q_INVOKABLE bool renameGroup(const QString &groupId, const QString &newName);
    Q_INVOKABLE bool deleteGroup(const QString &groupId);
    Q_INVOKABLE bool reorderGroup(const QString &groupId, int targetOrderIndex);
    Q_INVOKABLE void openSetupDialog();
    Q_INVOKABLE void closeSetupDialog();
    Q_INVOKABLE void setSettingsDraftField(const QString &field, const QVariant &value);
    Q_INVOKABLE bool toggleAlwaysOnTop();
    Q_INVOKABLE bool saveSettings();
    Q_INVOKABLE bool exportData();
    Q_INVOKABLE bool importData();
    Q_INVOKABLE bool undoLastAction();
    Q_INVOKABLE void dismissToast();
    Q_INVOKABLE bool requestClose();
    Q_INVOKABLE bool requestMinimize();
    Q_INVOKABLE bool sendToTray();
    Q_INVOKABLE void restoreFromTray();
    Q_INVOKABLE void quitApplication();
    Q_INVOKABLE void notifyWindowGeometry(int x, int y, int width, int height, bool maximized);

    void initialize();
    void setWindow(QWindow *window);
    void setWindowHandle(void *windowHandle);

signals:
    void appReadyChanged();
    void activeViewChanged();
    void selectedGroupIdChanged();
    void searchQueryChanged();
    void settingsChanged();
    void dialogStateChanged();
    void busyStateChanged();
    void errorOccurred();
    void visibleItemsChanged();
    void groupsModelChanged();
    void editorDraftChanged();
    void settingsDraftChanged();
    void groupManagerStateChanged();
    void undoAvailabilityChanged();
    void toastChanged();

private:
    void refreshEditorDraft();
    void refreshSettingsDraft();
    void refreshGroupManagerState();

    ShellController *m_controller = nullptr;
    EditorDraftStateObject *m_editorDraft = nullptr;
    SettingsDraftStateObject *m_settingsDraft = nullptr;
    GroupManagerStateObject *m_groupManagerState = nullptr;
};

}
