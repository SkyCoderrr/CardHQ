#include "presentation/ShellFacade.h"

#include "presentation/FacadeStateObjects.h"
#include "presentation/ShellController.h"
#include "domain/shared/CardRef.h"
#include "domain/shared/InsertPlacement.h"
#include "domain/shared/OrderScope.h"
#include "domain/shared/ThemeMode.h"
#include "presentation/GroupsModel.h"
#include "presentation/VisibleItemsModel.h"

#include <QWindow>

namespace cardhq {

ShellFacade::ShellFacade(ShellController *controller, QObject *parent)
    : QObject(parent)
    , m_controller(controller)
    , m_editorDraft(new EditorDraftStateObject(this))
    , m_settingsDraft(new SettingsDraftStateObject(this))
    , m_groupManagerState(new GroupManagerStateObject(this))
{
    connect(m_controller, &ShellController::navigationChanged, this, [this] {
        emit activeViewChanged();
        emit selectedGroupIdChanged();
        emit searchQueryChanged();
        emit settingsChanged();
    });
    connect(m_controller, &ShellController::visibleItemsChanged, this, &ShellFacade::visibleItemsChanged);
    connect(m_controller, &ShellController::groupsChanged, this, [this] {
        refreshGroupManagerState();
        emit groupsModelChanged();
        emit groupManagerStateChanged();
    });
    connect(m_controller, &ShellController::editorDraftChanged, this, [this] {
        refreshEditorDraft();
        emit editorDraftChanged();
    });
    connect(m_controller, &ShellController::settingsDraftChanged, this, [this] {
        refreshSettingsDraft();
        emit settingsDraftChanged();
    });
    connect(m_controller, &ShellController::toastChanged, this, &ShellFacade::toastChanged);
    connect(m_controller, &ShellController::undoChanged, this, &ShellFacade::undoAvailabilityChanged);
    connect(m_controller, &ShellController::errorChanged, this, &ShellFacade::errorOccurred);
    connect(m_controller, &ShellController::dialogStateChanged, this, &ShellFacade::dialogStateChanged);
    connect(m_controller, &ShellController::appReadyChanged, this, &ShellFacade::appReadyChanged);

    refreshEditorDraft();
    refreshSettingsDraft();
    refreshGroupManagerState();
}

bool ShellFacade::appReady() const { return m_controller->appReady(); }
QString ShellFacade::activeView() const { return m_controller->navigation().activeView; }
QString ShellFacade::selectedGroupId() const { return m_controller->navigation().selectedGroupId; }
QString ShellFacade::searchQuery() const { return m_controller->navigation().searchQuery; }
bool ShellFacade::alwaysOnTop() const { return m_controller->settings().alwaysOnTop; }
QString ShellFacade::themeMode() const { return toString(m_controller->settings().themeMode); }
bool ShellFacade::closeToTray() const { return m_controller->settings().closeToTray; }
bool ShellFacade::minimizeToTray() const { return m_controller->settings().minimizeToTray; }
bool ShellFacade::snippetPasteMode() const { return m_controller->settings().snippetPasteMode; }
bool ShellFacade::restoreClipboard() const { return m_controller->settings().restoreClipboard; }
bool ShellFacade::settingsDialogOpen() const { return m_controller->settingsDialogOpen(); }
bool ShellFacade::editorDialogOpen() const { return m_controller->editorDialogOpen(); }
bool ShellFacade::groupManagerDialogOpen() const { return m_controller->groupManagerDialogOpen(); }
bool ShellFacade::isBusy() const { return false; }
QString ShellFacade::busyReason() const { return {}; }
QString ShellFacade::lastErrorCode() const { return m_controller->lastErrorCode(); }
QString ShellFacade::lastErrorMessage() const { return m_controller->lastErrorMessage(); }
QString ShellFacade::windowTitle() const { return QStringLiteral("CardHQ"); }
int ShellFacade::cardCountVisible() const { return m_controller->cardCountVisible(); }
int ShellFacade::cardCountTotal() const { return m_controller->cardCountTotal(); }
bool ShellFacade::hasUndoAction() const { return m_controller->hasUndoAction(); }
bool ShellFacade::toastVisible() const { return m_controller->toastState().visible; }
QString ShellFacade::toastKind() const { return m_controller->toastState().kind; }
QString ShellFacade::toastTitle() const { return m_controller->toastState().title; }
QString ShellFacade::toastSubtitle() const { return m_controller->toastState().subtitle; }
bool ShellFacade::toastUndoAvailable() const { return m_controller->toastState().undoAvailable; }
QString ShellFacade::toastUndoLabel() const { return m_controller->toastState().undoLabel; }
QAbstractListModel *ShellFacade::groupsModel() const { return const_cast<GroupsModel *>(m_controller->groupsModel()); }
QAbstractListModel *ShellFacade::visibleItemsModel() const { return const_cast<VisibleItemsModel *>(m_controller->visibleItemsModel()); }
QObject *ShellFacade::editorDraft() const { return m_editorDraft; }
QObject *ShellFacade::settingsDraft() const { return m_settingsDraft; }
QObject *ShellFacade::groupManagerState() const { return m_groupManagerState; }

void ShellFacade::setActiveView(const QString &view) { m_controller->setActiveView(view); }
void ShellFacade::setSelectedGroupId(const QString &groupId) { m_controller->setSelectedGroupId(groupId); }
void ShellFacade::setSearchQuery(const QString &query) { m_controller->setSearchQuery(query); }
void ShellFacade::openCreateCardDialog(const QString &cardType) { m_controller->openCreateCardDialog(cardType); }
void ShellFacade::openEditCardDialog(const QString &cardId, const QString &cardType) { m_controller->openEditCardDialog(cardId, cardType); }
void ShellFacade::closeEditorDialog() { m_controller->closeEditorDialog(); }
void ShellFacade::setEditorDraftField(const QString &field, const QVariant &value) { m_controller->updateEditorDraftField(field, value); }
bool ShellFacade::saveCard() { return m_controller->saveEditorDraft(); }
void ShellFacade::browseForFile() { m_controller->browseForFile(); }
void ShellFacade::browseForFolder() { m_controller->browseForFolder(); }
bool ShellFacade::activateCard(const QString &cardId, const QString &cardType) { return m_controller->activateCard(cardId, cardType); }
bool ShellFacade::pasteIntoPathCard(const QString &cardId) { return m_controller->pasteIntoPathCard(cardId); }
bool ShellFacade::handleExternalDrop(const QString &cardId, const QStringList &droppedPaths) { Q_UNUSED(cardId) Q_UNUSED(droppedPaths) return false; }
bool ShellFacade::deleteCard(const QString &cardId, const QString &cardType) { return m_controller->deleteCard(cardId, cardType); }
bool ShellFacade::reorderCard(const QVariantMap &reorderInput)
{
    const QVariantMap movingMap = reorderInput.value(QStringLiteral("moving")).toMap();
    const QVariantMap anchorMap = reorderInput.value(QStringLiteral("anchor")).toMap();
    const CardRef moving{
        cardTypeFromString(movingMap.value(QStringLiteral("type")).toString()),
        movingMap.value(QStringLiteral("id")).toString()
    };
    std::optional<CardRef> anchor;
    if (!anchorMap.isEmpty()) {
        anchor = CardRef{
            cardTypeFromString(anchorMap.value(QStringLiteral("type")).toString()),
            anchorMap.value(QStringLiteral("id")).toString()
        };
    }
    return m_controller->reorderCard(moving,
                                     orderScopeFromString(reorderInput.value(QStringLiteral("scope")).toString()),
                                     anchor,
                                     insertPlacementFromString(reorderInput.value(QStringLiteral("placement")).toString()));
}
void ShellFacade::openGroupManagerDialog() { m_controller->openGroupManagerDialog(); }
void ShellFacade::closeGroupManagerDialog() { m_controller->closeGroupManagerDialog(); }
void ShellFacade::setGroupManagerCreateName(const QString &value) { m_controller->setGroupManagerCreateName(value); refreshGroupManagerState(); emit groupManagerStateChanged(); }
void ShellFacade::setGroupManagerEditing(const QString &groupId) { m_controller->setGroupManagerEditing(groupId); refreshGroupManagerState(); emit groupManagerStateChanged(); }
void ShellFacade::setGroupManagerEditingName(const QString &value) { m_controller->setGroupManagerEditingName(value); refreshGroupManagerState(); emit groupManagerStateChanged(); }
void ShellFacade::cancelGroupRename() { m_controller->cancelGroupRename(); refreshGroupManagerState(); emit groupManagerStateChanged(); }
bool ShellFacade::createGroup(const QString &name) { return m_controller->createGroup(name); }
bool ShellFacade::renameGroup(const QString &groupId, const QString &newName) { return m_controller->renameGroup(groupId, newName); }
bool ShellFacade::deleteGroup(const QString &groupId) { return m_controller->deleteGroup(groupId); }
bool ShellFacade::reorderGroup(const QString &groupId, int targetOrderIndex) { return m_controller->reorderGroup(groupId, targetOrderIndex); }
void ShellFacade::openSetupDialog() { m_controller->openSettingsDialog(); }
void ShellFacade::closeSetupDialog() { m_controller->closeSettingsDialog(); }
void ShellFacade::setSettingsDraftField(const QString &field, const QVariant &value) { m_controller->updateSettingsDraftField(field, value); }
bool ShellFacade::toggleAlwaysOnTop() { return m_controller->toggleAlwaysOnTop(); }
bool ShellFacade::saveSettings() { return m_controller->saveSettingsDraft(); }
bool ShellFacade::exportData() { return m_controller->exportData(); }
bool ShellFacade::importData() { return m_controller->importData(); }
bool ShellFacade::undoLastAction() { return m_controller->undoLastAction(); }
void ShellFacade::dismissToast() { m_controller->dismissToast(); }
bool ShellFacade::requestClose() { return m_controller->shouldInterceptCloseToTray(); }
bool ShellFacade::requestMinimize() { return m_controller->shouldInterceptMinimizeToTray(); }
bool ShellFacade::sendToTray() { return m_controller->sendWindowToTray(); }
void ShellFacade::restoreFromTray() { m_controller->restoreWindowFromTray(); }
void ShellFacade::quitApplication() { m_controller->quitApplication(); }
void ShellFacade::notifyWindowGeometry(int x, int y, int width, int height, bool maximized) { m_controller->onWindowGeometryChanged(x, y, width, height, maximized); }
void ShellFacade::initialize() { m_controller->initialize(); }
void ShellFacade::setWindow(QWindow *window) { m_controller->applyTopmostToWindow(window); }
void ShellFacade::setWindowHandle(void *windowHandle) { m_controller->applyTopmostToWindow(windowHandle); }

void ShellFacade::refreshEditorDraft()
{
    m_editorDraft->updateFrom(m_controller->editorDraft());
}

void ShellFacade::refreshSettingsDraft()
{
    m_settingsDraft->updateFrom(m_controller->settingsDraft());
}

void ShellFacade::refreshGroupManagerState()
{
    m_groupManagerState->updateFrom(m_controller->groupManagerState());
}

}

