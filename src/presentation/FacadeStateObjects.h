#pragma once

#include "presentation/view/EditorDraft.h"
#include "presentation/view/SettingsDraft.h"

#include <QObject>
#include <QVariantMap>

namespace cardhq {

class EditorDraftStateObject : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString mode READ mode NOTIFY changed)
    Q_PROPERTY(QString cardId READ cardId NOTIFY changed)
    Q_PROPERTY(QString cardType READ cardType NOTIFY changed)
    Q_PROPERTY(QString originalCardType READ originalCardType NOTIFY changed)
    Q_PROPERTY(QString alias READ alias NOTIFY changed)
    Q_PROPERTY(QString groupId READ groupId NOTIFY changed)
    Q_PROPERTY(QString accentColor READ accentColor NOTIFY changed)
    Q_PROPERTY(QString snippetContent READ snippetContent NOTIFY changed)
    Q_PROPERTY(QString pathValue READ pathValue NOTIFY changed)
    Q_PROPERTY(bool isValid READ isValid NOTIFY changed)
    Q_PROPERTY(QStringList validationErrors READ validationErrors NOTIFY changed)
    Q_PROPERTY(QStringList validationMessages READ validationMessages NOTIFY changed)
    Q_PROPERTY(bool canSave READ canSave NOTIFY changed)

public:
    explicit EditorDraftStateObject(QObject *parent = nullptr);

    void updateFrom(const EditorDraft &draft);

    QString mode() const;
    QString cardId() const;
    QString cardType() const;
    QString originalCardType() const;
    QString alias() const;
    QString groupId() const;
    QString accentColor() const;
    QString snippetContent() const;
    QString pathValue() const;
    bool isValid() const;
    QStringList validationErrors() const;
    QStringList validationMessages() const;
    bool canSave() const;

signals:
    void changed();

private:
    EditorDraft m_state;
};

class SettingsDraftStateObject : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString themeMode READ themeMode NOTIFY changed)
    Q_PROPERTY(bool closeToTray READ closeToTray NOTIFY changed)
    Q_PROPERTY(bool minimizeToTray READ minimizeToTray NOTIFY changed)
    Q_PROPERTY(bool alwaysOnTop READ alwaysOnTop NOTIFY changed)
    Q_PROPERTY(bool snippetPasteMode READ snippetPasteMode NOTIFY changed)
    Q_PROPERTY(bool restoreClipboard READ restoreClipboard NOTIFY changed)
    Q_PROPERTY(bool isDirty READ isDirty NOTIFY changed)
    Q_PROPERTY(bool canSave READ canSave NOTIFY changed)

public:
    explicit SettingsDraftStateObject(QObject *parent = nullptr);

    void updateFrom(const SettingsDraft &draft);

    QString themeMode() const;
    bool closeToTray() const;
    bool minimizeToTray() const;
    bool alwaysOnTop() const;
    bool snippetPasteMode() const;
    bool restoreClipboard() const;
    bool isDirty() const;
    bool canSave() const;

signals:
    void changed();

private:
    SettingsDraft m_state;
};

class GroupManagerStateObject : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString createName READ createName NOTIFY changed)
    Q_PROPERTY(QString editingGroupId READ editingGroupId NOTIFY changed)
    Q_PROPERTY(QString editingName READ editingName NOTIFY changed)

public:
    explicit GroupManagerStateObject(QObject *parent = nullptr);

    void updateFrom(const QVariantMap &state);

    QString createName() const;
    QString editingGroupId() const;
    QString editingName() const;

signals:
    void changed();

private:
    QString m_createName;
    QString m_editingGroupId;
    QString m_editingName;
};

}

