#pragma once

#include "presentation/UndoAction.h"
#include "domain/shared/Group.h"

#include <QVariantMap>
#include <optional>

namespace cardhq {

class GroupRepository;
class SnippetCardsController;
class PathCardsController;

struct GroupCommandResult {
    bool success = false;
    bool readModelsChanged = false;
    bool navigationChanged = false;
    QString selectedGroupId;
    std::optional<UndoAction> undo;
    QString toastKind;
    QString toastTitle;
    QString toastSubtitle;
    bool toastUndo = false;
};

class GroupStore
{
public:
    GroupStore(GroupRepository *groupsRepo,
               SnippetCardsController *snippets,
               PathCardsController *paths);

    void load();
    void replaceAll(QVector<Group> groups);
    const QVector<Group> &groups() const;
    QVariantMap managerState() const;
    QString groupNameFor(const QString &groupId) const;

    void setManagerCreateName(const QString &value);
    void setManagerEditing(const QString &groupId);
    void setManagerEditingName(const QString &value);
    void cancelGroupRename();

    GroupCommandResult createGroup(const QString &name);
    GroupCommandResult renameGroup(const QString &id, const QString &newName);
    GroupCommandResult deleteGroup(const QString &id, const QString &selectedGroupId);
    GroupCommandResult reorderGroup(const QString &groupId, int targetOrderIndex);
    bool restoreGroup(const UndoAction &undo);

private:
    void persistGroups();

    GroupRepository *m_groupsRepo = nullptr;
    SnippetCardsController *m_snippets = nullptr;
    PathCardsController *m_paths = nullptr;
    QVector<Group> m_groups;
    QString m_groupCreateName;
    QString m_groupEditingId;
    QString m_groupEditingName;
};

}

