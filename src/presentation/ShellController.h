#pragma once

#include "presentation/NavigationState.h"
#include "presentation/ToastState.h"
#include "presentation/UndoAction.h"
#include "domain/shared/CardRef.h"
#include "domain/shared/InsertPlacement.h"
#include "domain/shared/OrderScope.h"
#include "domain/shared/AppSettings.h"
#include "domain/shared/Group.h"
#include "domain/shared/WindowState.h"
#include "presentation/view/EditorDraft.h"
#include "presentation/view/SettingsDraft.h"

#include <QObject>
#include <QTimer>
#include <QPointer>
#include <optional>

class QWindow;

namespace cardhq {

class CardCatalogStore;
class GroupStore;
class SettingsStore;
class ImportExportService;
class NativeFileDialogService;
class PathAccessibilityCache;
class SystemTrayController;
class CatalogReadModelBuilder;
class VisibleItemsModel;
class GroupsModel;

class ShellController : public QObject
{
    Q_OBJECT
public:
    explicit ShellController(CardCatalogStore *cardCatalog,
                             GroupStore *groupStore,
                             SettingsStore *settingsStore,
                             ImportExportService *importExport,
                             NativeFileDialogService *fileDialogs,
                             SystemTrayController *systemTray,
                             PathAccessibilityCache *pathAccessibility,
                             CatalogReadModelBuilder *readModelBuilder,
                             VisibleItemsModel *visibleItems,
                             GroupsModel *groupsModel,
                             int toastAutoDismissMs = 7000,
                             QObject *parent = nullptr);

    void initialize();
    const VisibleItemsModel *visibleItemsModel() const;
    const GroupsModel *groupsModel() const;
    const NavigationState &navigation() const;
    const EditorDraft &editorDraft() const;
    const SettingsDraft &settingsDraft() const;
    const ToastState &toastState() const;
    const AppSettings &settings() const;
    const WindowState &windowState() const;
    int cardCountVisible() const;
    int cardCountTotal() const;
    bool hasUndoAction() const;
    QString lastErrorCode() const;
    QString lastErrorMessage() const;
    bool appReady() const;
    bool editorDialogOpen() const;
    bool settingsDialogOpen() const;
    bool groupManagerDialogOpen() const;
    QVariantMap groupManagerState() const;
    QString browseForFile();
    QString browseForFolder();

    void setActiveView(const QString &view);
    void setSelectedGroupId(const QString &groupId);
    void setSearchQuery(const QString &query);
    void openCreateCardDialog(const QString &type);
    void openEditCardDialog(const QString &id, const QString &type);
    void updateEditorDraftField(const QString &field, const QVariant &value);
    bool saveEditorDraft();
    void closeEditorDialog();
    void openSettingsDialog();
    void updateSettingsDraftField(const QString &field, const QVariant &value);
    bool saveSettingsDraft();
    void closeSettingsDialog();
    bool toggleAlwaysOnTop();
    bool activateCard(const QString &id, const QString &type);
    bool deleteCard(const QString &id, const QString &type);
    bool reorderCard(const CardRef &moving,
                     OrderScope scope,
                     std::optional<CardRef> anchor,
                     InsertPlacement placement);
    bool pasteIntoPathCard(const QString &id);
    bool createGroup(const QString &name);
    bool renameGroup(const QString &id, const QString &newName);
    bool deleteGroup(const QString &id);
    bool reorderGroup(const QString &groupId, int targetOrderIndex);
    bool exportData();
    bool importData();
    bool undoLastAction();
    void dismissToast();
    void openGroupManagerDialog();
    void closeGroupManagerDialog();
    void setGroupManagerCreateName(const QString &value);
    void setGroupManagerEditing(const QString &groupId);
    void setGroupManagerEditingName(const QString &value);
    void cancelGroupRename();
    void onWindowGeometryChanged(int x, int y, int width, int height, bool maximized);
    bool shouldInterceptCloseToTray() const;
    bool shouldInterceptMinimizeToTray() const;
    bool sendWindowToTray();
    void restoreWindowFromTray();
    void quitApplication();
    void applyTopmostToWindow(QWindow *window);
    void applyTopmostToWindow(void *windowHandle);

signals:
    void navigationChanged();
    void visibleItemsChanged();
    void groupsChanged();
    void editorDraftChanged();
    void settingsDraftChanged();
    void toastChanged();
    void undoChanged();
    void errorChanged();
    void dialogStateChanged();
    void appReadyChanged();

private:
    void rebuildVisibleItems();
    void rebuildGroups();
    void rebuildAllReadModels();
    void expireToast();
    void showToast(const QString &kind, const QString &title, const QString &subtitle = {}, bool undo = false);
    OrderScope activeOrderScope() const;
    std::optional<int> undoOrderIndex(const QHash<QString, QString> &extraMap, const QString &key) const;

    CardCatalogStore *m_cardCatalog = nullptr;
    GroupStore *m_groupStore = nullptr;
    SettingsStore *m_settingsStore = nullptr;
    ImportExportService *m_importExport = nullptr;
    NativeFileDialogService *m_fileDialogs = nullptr;
    SystemTrayController *m_systemTray = nullptr;
    PathAccessibilityCache *m_pathAccessibility = nullptr;
    CatalogReadModelBuilder *m_readModelBuilder = nullptr;
    VisibleItemsModel *m_visibleItems = nullptr;
    GroupsModel *m_groupsModel = nullptr;

    NavigationState m_nav;
    ToastState m_toast;
    std::optional<UndoAction> m_lastUndo;
    QString m_lastErrorCode;
    QString m_lastErrorMessage;
    bool m_appReady = false;
    bool m_editorDialogOpen = false;
    bool m_settingsDialogOpen = false;
    bool m_groupManagerDialogOpen = false;
    QPointer<QWindow> m_window;
    void *m_windowHandle = nullptr;
    QTimer *m_toastAutoDismissTimer = nullptr;
    int m_toastAutoDismissMs = 7000;
};

}

