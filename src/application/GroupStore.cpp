#include "application/GroupStore.h"

#include "application/paths/PathCardsController.h"
#include "application/snippets/SnippetCardsController.h"
#include "infrastructure/storage/GroupRepository.h"

#include <QJsonDocument>
#include <QUuid>
#include <algorithm>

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

GroupStore::GroupStore(GroupRepository *groupsRepo,
                       SnippetCardsController *snippets,
                       PathCardsController *paths)
    : m_groupsRepo(groupsRepo)
    , m_snippets(snippets)
    , m_paths(paths)
{
}

void GroupStore::load()
{
    m_groups = m_groupsRepo->loadAll();
    if (m_groups.isEmpty()) {
        m_groups.append(defaultGroup());
        persistGroups();
    }
}

void GroupStore::replaceAll(QVector<Group> groups)
{
    m_groups = std::move(groups);
    persistGroups();
}

const QVector<Group> &GroupStore::groups() const
{
    return m_groups;
}

QVariantMap GroupStore::managerState() const
{
    return {
        {QStringLiteral("createName"), m_groupCreateName},
        {QStringLiteral("editingGroupId"), m_groupEditingId},
        {QStringLiteral("editingName"), m_groupEditingName}
    };
}

QString GroupStore::groupNameFor(const QString &groupId) const
{
    const auto it = std::find_if(m_groups.begin(), m_groups.end(), [&groupId](const Group &group) { return group.id == groupId; });
    return it == m_groups.end() ? QStringLiteral("General") : it->name;
}

void GroupStore::setManagerCreateName(const QString &value)
{
    m_groupCreateName = value;
}

void GroupStore::setManagerEditing(const QString &groupId)
{
    m_groupEditingId = groupId;
    m_groupEditingName = groupNameFor(groupId);
}

void GroupStore::setManagerEditingName(const QString &value)
{
    m_groupEditingName = value;
}

void GroupStore::cancelGroupRename()
{
    m_groupEditingId.clear();
    m_groupEditingName.clear();
}

GroupCommandResult GroupStore::createGroup(const QString &name)
{
    GroupCommandResult result;
    const QString finalName = name.trimmed();
    if (finalName.isEmpty()) {
        return result;
    }

    const bool exists = std::any_of(m_groups.begin(), m_groups.end(), [&finalName](const Group &group) {
        return group.name.compare(finalName, Qt::CaseInsensitive) == 0;
    });
    if (exists) {
        return result;
    }

    Group group;
    group.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    group.name = finalName;
    group.orderIndex = m_groups.size();
    m_groups.append(group);
    persistGroups();
    m_groupCreateName.clear();
    result.success = true;
    result.readModelsChanged = true;
    return result;
}

GroupCommandResult GroupStore::renameGroup(const QString &id, const QString &newName)
{
    GroupCommandResult result;
    for (Group &group : m_groups) {
        if (group.id == id && !group.isDefault) {
            group.name = newName.trimmed();
            persistGroups();
            cancelGroupRename();
            result.success = true;
            result.readModelsChanged = true;
            return result;
        }
    }
    return result;
}

GroupCommandResult GroupStore::deleteGroup(const QString &id, const QString &selectedGroupId)
{
    GroupCommandResult result;
    if (id == QStringLiteral("general")) {
        return result;
    }

    const auto it = std::find_if(m_groups.begin(), m_groups.end(), [&id](const Group &group) { return group.id == id; });
    if (it == m_groups.end()) {
        return result;
    }

    UndoAction undo;
    undo.entityType = UndoEntityType::Group;
    undo.serializedEntityJson = QJsonDocument(it->toJson()).toJson(QJsonDocument::Compact);
    undo.originalIndex = std::distance(m_groups.begin(), it);

    m_snippets->reassignGroup(id, QStringLiteral("general"));
    m_paths->reassignGroup(id, QStringLiteral("general"));
    m_groups.erase(it);
    persistGroups();

    result.success = true;
    result.readModelsChanged = true;
    result.undo = undo;
    result.toastKind = QStringLiteral("undoable");
    result.toastTitle = QStringLiteral("Deleted");
    result.toastSubtitle = QStringLiteral("Group removed.");
    result.toastUndo = true;
    if (selectedGroupId == id) {
        result.navigationChanged = true;
        result.selectedGroupId = QStringLiteral("general");
    }
    return result;
}

GroupCommandResult GroupStore::reorderGroup(const QString &groupId, int targetOrderIndex)
{
    GroupCommandResult result;
    const auto it = std::find_if(m_groups.begin(), m_groups.end(), [&groupId](const Group &group) { return group.id == groupId; });
    if (it == m_groups.end() || it->isDefault) {
        return result;
    }

    const int sourceIndex = std::distance(m_groups.begin(), it);
    int targetIndex = std::clamp(targetOrderIndex, 1, static_cast<int>(m_groups.size()) - 1);
    if (sourceIndex == targetIndex) {
        return result;
    }

    Group moved = *it;
    m_groups.erase(it);
    targetIndex = std::clamp(targetIndex, 1, static_cast<int>(m_groups.size()));
    m_groups.insert(m_groups.begin() + targetIndex, moved);
    persistGroups();
    result.success = true;
    result.readModelsChanged = true;
    return result;
}

bool GroupStore::restoreGroup(const UndoAction &undo)
{
    const QJsonDocument document = QJsonDocument::fromJson(undo.serializedEntityJson);
    if (!document.isObject()) {
        return false;
    }
    const int index = std::clamp(undo.originalIndex, 0, static_cast<int>(m_groups.size()));
    m_groups.insert(m_groups.begin() + index, Group::fromJson(document.object()));
    persistGroups();
    return true;
}

void GroupStore::persistGroups()
{
    for (int i = 0; i < m_groups.size(); ++i) {
        m_groups[i].orderIndex = i;
        if (m_groups[i].id == QStringLiteral("general")) {
            m_groups[i].isDefault = true;
            m_groups[i].name = QStringLiteral("General");
        }
    }
    m_groupsRepo->saveAll(m_groups);
}

}

