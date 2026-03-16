#include "presentation/FacadeStateObjects.h"

#include "domain/shared/ThemeMode.h"

namespace cardhq {

EditorDraftStateObject::EditorDraftStateObject(QObject *parent)
    : QObject(parent)
{
}

void EditorDraftStateObject::updateFrom(const EditorDraft &draft)
{
    m_state = draft;
    emit changed();
}

QString EditorDraftStateObject::mode() const { return m_state.mode; }
QString EditorDraftStateObject::cardId() const { return m_state.cardId; }
QString EditorDraftStateObject::cardType() const { return m_state.cardType; }
QString EditorDraftStateObject::originalCardType() const { return m_state.originalCardType; }
QString EditorDraftStateObject::alias() const { return m_state.alias; }
QString EditorDraftStateObject::groupId() const { return m_state.groupId; }
QString EditorDraftStateObject::accentColor() const { return m_state.accentColor; }
QString EditorDraftStateObject::snippetContent() const { return m_state.snippetContent; }
QString EditorDraftStateObject::pathValue() const { return m_state.pathValue; }
bool EditorDraftStateObject::isValid() const { return m_state.isValid; }
QStringList EditorDraftStateObject::validationErrors() const { return m_state.validationErrors; }
QStringList EditorDraftStateObject::validationMessages() const { return m_state.validationMessages; }
bool EditorDraftStateObject::canSave() const { return m_state.canSave; }

SettingsDraftStateObject::SettingsDraftStateObject(QObject *parent)
    : QObject(parent)
{
}

void SettingsDraftStateObject::updateFrom(const SettingsDraft &draft)
{
    m_state = draft;
    emit changed();
}

QString SettingsDraftStateObject::themeMode() const { return toString(m_state.themeMode); }
bool SettingsDraftStateObject::closeToTray() const { return m_state.closeToTray; }
bool SettingsDraftStateObject::minimizeToTray() const { return m_state.minimizeToTray; }
bool SettingsDraftStateObject::alwaysOnTop() const { return m_state.alwaysOnTop; }
bool SettingsDraftStateObject::snippetPasteMode() const { return m_state.snippetPasteMode; }
bool SettingsDraftStateObject::restoreClipboard() const { return m_state.restoreClipboard; }
bool SettingsDraftStateObject::isDirty() const { return m_state.isDirty; }
bool SettingsDraftStateObject::canSave() const { return m_state.canSave; }

GroupManagerStateObject::GroupManagerStateObject(QObject *parent)
    : QObject(parent)
{
}

void GroupManagerStateObject::updateFrom(const QVariantMap &state)
{
    m_createName = state.value(QStringLiteral("createName")).toString();
    m_editingGroupId = state.value(QStringLiteral("editingGroupId")).toString();
    m_editingName = state.value(QStringLiteral("editingName")).toString();
    emit changed();
}

QString GroupManagerStateObject::createName() const { return m_createName; }
QString GroupManagerStateObject::editingGroupId() const { return m_editingGroupId; }
QString GroupManagerStateObject::editingName() const { return m_editingName; }

}

