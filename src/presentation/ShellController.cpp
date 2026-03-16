#include "presentation/ShellController.h"

#include "application/CardCatalogStore.h"
#include "presentation/CatalogReadModelBuilder.h"
#include "application/GroupStore.h"
#include "application/SettingsStore.h"
#include "domain/paths/PathCard.h"
#include "domain/shared/CardOrderState.h"
#include "domain/snippets/SnippetCard.h"
#include "presentation/view/CardListItem.h"
#include "presentation/view/GroupListItem.h"
#include "presentation/GroupsModel.h"
#include "presentation/VisibleItemsModel.h"
#include "infrastructure/storage/ImportExportService.h"
#include "infrastructure/system/NativeFileDialogService.h"
#include "infrastructure/system/PathAccessibilityCache.h"
#include "infrastructure/system/SystemTrayController.h"

#include <QJsonDocument>
#include <QWindow>

namespace cardhq {

namespace {
Group defaultGroup()
{
    Group group;
    group.id = QStringLiteral("general");
    group.name = QStringLiteral("General");
    group.orderIndex = 0;
    group.isDefault = true;
    return group;
}
}

ShellController::ShellController(CardCatalogStore *cardCatalog,
                                 GroupStore *groupStore,
                                 SettingsStore *settingsStore,
                                 ImportExportService *importExport,
                                 NativeFileDialogService *fileDialogs,
                                 SystemTrayController *systemTray,
                                 PathAccessibilityCache *pathAccessibility,
                                 CatalogReadModelBuilder *readModelBuilder,
                                 VisibleItemsModel *visibleItems,
                                 GroupsModel *groupsModel,
                                 int toastAutoDismissMs,
                                 QObject *parent)
    : QObject(parent)
    , m_cardCatalog(cardCatalog)
    , m_groupStore(groupStore)
    , m_settingsStore(settingsStore)
    , m_importExport(importExport)
    , m_fileDialogs(fileDialogs)
    , m_systemTray(systemTray)
    , m_pathAccessibility(pathAccessibility)
    , m_readModelBuilder(readModelBuilder)
    , m_visibleItems(visibleItems)
    , m_groupsModel(groupsModel)
    , m_toastAutoDismissTimer(new QTimer(this))
    , m_toastAutoDismissMs(toastAutoDismissMs)
{
    m_toastAutoDismissTimer->setSingleShot(true);
    connect(m_toastAutoDismissTimer, &QTimer::timeout, this, &ShellController::expireToast);

    if (m_pathAccessibility) {
        connect(m_pathAccessibility, &PathAccessibilityCache::probeResolved, this,
                [this](const QString &path, const PathProbeResult &probe) {
                    if (m_visibleItems && m_visibleItems->updatePathProbe(path, probe)) {
                        emit visibleItemsChanged();
                    }
                });
    }
}

void ShellController::initialize()
{
    m_groupStore->load();
    m_cardCatalog->initialize();
    m_settingsStore->initialize();
    rebuildAllReadModels();
    m_appReady = true;
    emit appReadyChanged();
}

const VisibleItemsModel *ShellController::visibleItemsModel() const { return m_visibleItems; }
const GroupsModel *ShellController::groupsModel() const { return m_groupsModel; }
const NavigationState &ShellController::navigation() const { return m_nav; }
const EditorDraft &ShellController::editorDraft() const { return m_cardCatalog->editorDraft(); }
const SettingsDraft &ShellController::settingsDraft() const { return m_settingsStore->settingsDraft(); }
const ToastState &ShellController::toastState() const { return m_toast; }
const AppSettings &ShellController::settings() const { return m_settingsStore->settings(); }
const WindowState &ShellController::windowState() const { return m_settingsStore->windowState(); }
int ShellController::cardCountVisible() const { return m_visibleItems->rowCount(); }
int ShellController::cardCountTotal() const { return m_cardCatalog->cardCountTotal(); }
bool ShellController::hasUndoAction() const { return m_lastUndo.has_value(); }
QString ShellController::lastErrorCode() const { return m_lastErrorCode; }
QString ShellController::lastErrorMessage() const { return m_lastErrorMessage; }
bool ShellController::appReady() const { return m_appReady; }
bool ShellController::editorDialogOpen() const { return m_editorDialogOpen; }
bool ShellController::settingsDialogOpen() const { return m_settingsDialogOpen; }
bool ShellController::groupManagerDialogOpen() const { return m_groupManagerDialogOpen; }
QVariantMap ShellController::groupManagerState() const { return m_groupStore->managerState(); }

QString ShellController::browseForFolder()
{
    const QString path = m_cardCatalog->browseForFolder(m_windowHandle);
    if (!path.isEmpty()) {
        emit editorDraftChanged();
    }
    return path;
}

QString ShellController::browseForFile()
{
    const QString path = m_cardCatalog->browseForFile(m_windowHandle);
    if (!path.isEmpty()) {
        emit editorDraftChanged();
    }
    return path;
}

void ShellController::setActiveView(const QString &view)
{
    const QString next = (view == QStringLiteral("snippet") || view == QStringLiteral("path")) ? view : QStringLiteral("all");
    if (m_nav.activeView == next) {
        return;
    }
    m_nav.activeView = next;
    rebuildAllReadModels();
    emit navigationChanged();
}

void ShellController::setSelectedGroupId(const QString &groupId)
{
    const QString next = groupId.isEmpty() ? QStringLiteral("general") : groupId;
    if (m_nav.selectedGroupId == next) {
        return;
    }
    m_nav.selectedGroupId = next;
    rebuildAllReadModels();
    emit navigationChanged();
}

void ShellController::setSearchQuery(const QString &query)
{
    if (m_nav.searchQuery == query) {
        return;
    }
    m_nav.searchQuery = query;
    rebuildAllReadModels();
    emit navigationChanged();
}

void ShellController::openCreateCardDialog(const QString &type)
{
    m_cardCatalog->openCreateDraft(m_nav.selectedGroupId, type);
    m_editorDialogOpen = true;
    emit dialogStateChanged();
    emit editorDraftChanged();
}

void ShellController::openEditCardDialog(const QString &id, const QString &type)
{
    if (!m_cardCatalog->openEditDraft(id, type)) {
        return;
    }
    m_editorDialogOpen = true;
    emit dialogStateChanged();
    emit editorDraftChanged();
}

void ShellController::updateEditorDraftField(const QString &field, const QVariant &value)
{
    m_cardCatalog->updateEditorDraftField(field, value);
    emit editorDraftChanged();
}

bool ShellController::saveEditorDraft()
{
    const SaveDraftResult result = m_cardCatalog->saveEditorDraft();
    if (!result.success) {
        showToast(result.toastKind, result.toastTitle, result.toastSubtitle, result.toastUndo);
        return false;
    }

    if (result.dialogShouldClose) {
        m_editorDialogOpen = false;
        emit dialogStateChanged();
    }
    if (result.readModelsChanged) {
        rebuildAllReadModels();
    }
    showToast(result.toastKind, result.toastTitle, result.toastSubtitle, result.toastUndo);
    return true;
}

void ShellController::closeEditorDialog()
{
    m_editorDialogOpen = false;
    emit dialogStateChanged();
}

void ShellController::openSettingsDialog()
{
    m_settingsStore->populateSettingsDraft();
    m_settingsDialogOpen = true;
    emit settingsDraftChanged();
    emit dialogStateChanged();
}

void ShellController::updateSettingsDraftField(const QString &field, const QVariant &value)
{
    m_settingsStore->updateSettingsDraftField(field, value);
    emit settingsDraftChanged();
}

bool ShellController::saveSettingsDraft()
{
    const bool success = m_settingsStore->saveSettingsDraft();
    if (!success) {
        return false;
    }
    m_settingsDialogOpen = false;
    emit settingsDraftChanged();
    emit dialogStateChanged();
    emit navigationChanged();
    return true;
}

void ShellController::closeSettingsDialog()
{
    m_settingsDialogOpen = false;
    emit dialogStateChanged();
}

bool ShellController::toggleAlwaysOnTop()
{
    const bool success = m_settingsStore->toggleAlwaysOnTop();
    if (!success) {
        return false;
    }
    emit settingsDraftChanged();
    emit navigationChanged();
    return true;
}

bool ShellController::activateCard(const QString &id, const QString &type)
{
    const auto feedback = m_cardCatalog->activateCard(
        id,
        type,
        m_settingsStore->settings().snippetPasteMode,
        m_settingsStore->settings().restoreClipboard);
    showToast(feedback.toastKind, feedback.toastTitle, feedback.toastSubtitle);
    if (feedback.readModelsChanged) {
        rebuildVisibleItems();
    }
    return feedback.success;
}

bool ShellController::deleteCard(const QString &id, const QString &type)
{
    const DeleteCardResult result = m_cardCatalog->deleteCard(id, type);
    if (!result.success) {
        return false;
    }
    m_lastUndo = result.undo;
    if (result.readModelsChanged) {
        rebuildAllReadModels();
    }
    showToast(result.toastKind, result.toastTitle, result.toastSubtitle, result.toastUndo);
    emit undoChanged();
    return true;
}

bool ShellController::reorderCard(const CardRef &moving,
                                  OrderScope scope,
                                  std::optional<CardRef> anchor,
                                  InsertPlacement placement)
{
    const bool success = m_cardCatalog->reorderCard(moving, scope, anchor, placement);
    if (success) {
        rebuildVisibleItems();
    }
    return success;
}

bool ShellController::pasteIntoPathCard(const QString &id)
{
    const auto feedback = m_cardCatalog->pasteIntoPathCard(id);
    showToast(feedback.toastKind, feedback.toastTitle, feedback.toastSubtitle);
    return feedback.success;
}

bool ShellController::createGroup(const QString &name)
{
    const auto result = m_groupStore->createGroup(name);
    if (!result.success) {
        return false;
    }
    if (result.readModelsChanged) {
        rebuildGroups();
    }
    emit groupsChanged();
    return true;
}

bool ShellController::renameGroup(const QString &id, const QString &newName)
{
    const auto result = m_groupStore->renameGroup(id, newName);
    if (!result.success) {
        return false;
    }
    rebuildAllReadModels();
    emit groupsChanged();
    return true;
}

bool ShellController::deleteGroup(const QString &id)
{
    const auto result = m_groupStore->deleteGroup(id, m_nav.selectedGroupId);
    if (!result.success) {
        return false;
    }
    if (result.navigationChanged) {
        m_nav.selectedGroupId = result.selectedGroupId;
    }
    if (result.toastUndo && result.undo.has_value()) {
        m_lastUndo = result.undo;
    } else {
        m_lastUndo.reset();
    }
    rebuildAllReadModels();
    showToast(result.toastKind, result.toastTitle, result.toastSubtitle, result.toastUndo);
    emit undoChanged();
    return true;
}

bool ShellController::reorderGroup(const QString &groupId, int targetOrderIndex)
{
    const auto result = m_groupStore->reorderGroup(groupId, targetOrderIndex);
    if (!result.success) {
        return false;
    }
    rebuildAllReadModels();
    emit groupsChanged();
    return true;
}

bool ShellController::exportData()
{
    const QString filePath = m_fileDialogs->saveExportFile(m_windowHandle);
    if (filePath.isEmpty()) {
        return false;
    }

    QString error;
    const bool success = m_importExport->exportSnapshot(filePath,
                                                        m_settingsStore->settings(),
                                                        m_settingsStore->windowState(),
                                                        m_groupStore->groups(),
                                                        m_cardCatalog->snippetCards(),
                                                        m_cardCatalog->pathCards(),
                                                        m_cardCatalog->orderState(),
                                                        &error);
    showToast(success ? QStringLiteral("success") : QStringLiteral("error"),
              success ? QStringLiteral("Exported") : QStringLiteral("Export failed"),
              success ? QStringLiteral("Snapshot saved.") : error);
    return success;
}

bool ShellController::importData()
{
    const QString filePath = m_fileDialogs->openImportFile(m_windowHandle);
    if (filePath.isEmpty()) {
        return false;
    }

    AppSettings importedSettings;
    WindowState importedWindowState;
    QVector<Group> importedGroups;
    QVector<SnippetCard> importedSnippets;
    QVector<PathCard> importedPaths;
    CardOrderState importedOrderState;
    bool hasOrderState = false;
    QString error;

    const bool success = m_importExport->importSnapshot(filePath,
                                                        &importedSettings,
                                                        &importedWindowState,
                                                        &importedGroups,
                                                        &importedSnippets,
                                                        &importedPaths,
                                                        &importedOrderState,
                                                        &hasOrderState,
                                                        &error);
    if (!success) {
        showToast(QStringLiteral("error"), QStringLiteral("Import failed"), error);
        return false;
    }

    if (importedGroups.isEmpty()) {
        importedGroups.append(defaultGroup());
    }
    m_settingsStore->replaceState(importedSettings, importedWindowState);
    m_groupStore->replaceAll(std::move(importedGroups));
    m_cardCatalog->replaceAll(std::move(importedSnippets),
                              std::move(importedPaths),
                              hasOrderState ? std::optional<CardOrderState>(importedOrderState) : std::nullopt);
    if (m_pathAccessibility) {
        m_pathAccessibility->clear();
    }
    m_lastUndo.reset();
    rebuildAllReadModels();
    emit settingsDraftChanged();
    emit navigationChanged();
    emit undoChanged();
    showToast(QStringLiteral("success"), QStringLiteral("Imported"), QStringLiteral("Snapshot restored."));
    return true;
}

bool ShellController::undoLastAction()
{
    if (!m_lastUndo.has_value()) {
        return false;
    }

    const UndoAction undo = *m_lastUndo;
    bool success = false;
    if (undo.entityType == UndoEntityType::Group) {
        success = m_groupStore->restoreGroup(undo);
    } else {
        success = m_cardCatalog->restoreCard(undo,
                                             undoOrderIndex(undo.extraMap, QStringLiteral("allIndex")),
                                             undoOrderIndex(undo.extraMap, QStringLiteral("snippetIndex")),
                                             undoOrderIndex(undo.extraMap, QStringLiteral("pathIndex")));
    }

    if (success) {
        m_lastUndo.reset();
        rebuildAllReadModels();
        showToast(QStringLiteral("success"), QStringLiteral("Restored"));
        emit undoChanged();
    }
    return success;
}

void ShellController::dismissToast()
{
    m_toastAutoDismissTimer->stop();
    m_toast.visible = false;
    emit toastChanged();
}

void ShellController::openGroupManagerDialog() { m_groupManagerDialogOpen = true; emit dialogStateChanged(); }
void ShellController::closeGroupManagerDialog() { m_groupManagerDialogOpen = false; emit dialogStateChanged(); }
void ShellController::setGroupManagerCreateName(const QString &value) { m_groupStore->setManagerCreateName(value); emit groupsChanged(); }
void ShellController::setGroupManagerEditing(const QString &groupId) { m_groupStore->setManagerEditing(groupId); emit groupsChanged(); }
void ShellController::setGroupManagerEditingName(const QString &value) { m_groupStore->setManagerEditingName(value); emit groupsChanged(); }
void ShellController::cancelGroupRename() { m_groupStore->cancelGroupRename(); emit groupsChanged(); }

void ShellController::onWindowGeometryChanged(int x, int y, int width, int height, bool maximized)
{
    m_settingsStore->onWindowGeometryChanged(x, y, width, height, maximized);
}

bool ShellController::shouldInterceptCloseToTray() const { return m_settingsStore->shouldInterceptCloseToTray(); }
bool ShellController::shouldInterceptMinimizeToTray() const { return m_settingsStore->shouldInterceptMinimizeToTray(); }
bool ShellController::sendWindowToTray()
{
    return m_systemTray ? m_systemTray->hideToTray() : false;
}

void ShellController::restoreWindowFromTray()
{
    if (m_systemTray) {
        m_systemTray->restoreFromTray();
    }
}

void ShellController::quitApplication()
{
    if (m_systemTray) {
        m_systemTray->quitApplication();
    }
}

void ShellController::applyTopmostToWindow(void *windowHandle) { m_windowHandle = windowHandle; m_settingsStore->applyTopmostToWindow(windowHandle); }
void ShellController::applyTopmostToWindow(QWindow *window)
{
    m_window = window;
    m_windowHandle = window ? reinterpret_cast<void *>(window->winId()) : nullptr;
    if (m_systemTray) {
        m_systemTray->setWindow(window);
    }
    m_settingsStore->applyTopmostToWindow(window);
}

void ShellController::rebuildVisibleItems()
{
    const QVector<CardRef> orderedRefs = m_cardCatalog->orderedRefs(activeOrderScope());
    const QVector<CardListItem> items = m_readModelBuilder->buildVisibleItems(
        m_nav,
        m_groupStore->groups(),
        m_cardCatalog->snippetCards(),
        m_cardCatalog->pathCards(),
        orderedRefs,
        [this](const QString &path) {
            return m_pathAccessibility ? m_pathAccessibility->lookupOrQueue(path) : std::nullopt;
        });
    m_visibleItems->replaceAll(items);
    emit visibleItemsChanged();
}

void ShellController::rebuildGroups()
{
    const QVector<GroupListItem> items = m_readModelBuilder->buildGroups(
        m_groupStore->groups(),
        m_cardCatalog->snippetCards(),
        m_cardCatalog->pathCards(),
        m_nav.selectedGroupId);
    m_groupsModel->replaceAll(items);
}

void ShellController::rebuildAllReadModels()
{
    rebuildVisibleItems();
    rebuildGroups();
}

void ShellController::expireToast()
{
    if (!m_toast.visible) {
        return;
    }

    const bool forfeitedUndo = m_toast.undoAvailable && m_lastUndo.has_value();
    m_toast.visible = false;
    m_toast.undoAvailable = false;
    emit toastChanged();

    if (forfeitedUndo) {
        m_lastUndo.reset();
        emit undoChanged();
    }
}

void ShellController::showToast(const QString &kind, const QString &title, const QString &subtitle, bool undo)
{
    m_toastAutoDismissTimer->stop();
    m_toast.visible = true;
    m_toast.kind = kind;
    m_toast.title = title;
    m_toast.subtitle = subtitle;
    m_toast.undoAvailable = undo;
    emit toastChanged();
    m_toastAutoDismissTimer->start(m_toastAutoDismissMs);
}

OrderScope ShellController::activeOrderScope() const
{
    if (m_nav.activeView == QStringLiteral("snippet")) {
        return OrderScope::Snippet;
    }
    if (m_nav.activeView == QStringLiteral("path")) {
        return OrderScope::Path;
    }
    return OrderScope::All;
}

std::optional<int> ShellController::undoOrderIndex(const QHash<QString, QString> &extraMap, const QString &key) const
{
    if (!extraMap.contains(key)) {
        return std::nullopt;
    }
    bool ok = false;
    const int value = extraMap.value(key).toInt(&ok);
    return ok ? std::optional<int>(value) : std::nullopt;
}

}

