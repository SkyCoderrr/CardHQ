#pragma once

#include <QDateTime>
#include <QHash>
#include <QObject>
#include <QSet>
#include <QString>
#include <QThread>

namespace cardhq {

class PathProbeWorker : public QObject
{
    Q_OBJECT
public:
    explicit PathProbeWorker(QObject *parent = nullptr);

public slots:
    void probePath(const QString &path);

signals:
    void probeFinished(const QString &path, bool isAccessible);
};

class PathAccessibilityCache : public QObject
{
    Q_OBJECT
public:
    explicit PathAccessibilityCache(QObject *parent = nullptr);
    ~PathAccessibilityCache() override;

    bool lookupOrQueue(const QString &path);
    bool lastKnownAccessible(const QString &path, bool *known = nullptr) const;
    void invalidate(const QString &path);
    void clear();

signals:
    void accessibilityResolved(const QString &path, bool isAccessible);

private slots:
    void handleProbeFinished(const QString &path, bool isAccessible);

private:
    struct Entry {
        bool isAccessible = false;
        QDateTime checkedAt;
    };

    bool entryIsFresh(const Entry &entry, const QDateTime &now) const;
    void queueProbe(const QString &path);

    QHash<QString, Entry> m_entries;
    QSet<QString> m_pendingPaths;
    QThread m_workerThread;
    PathProbeWorker *m_worker = nullptr;
};

}
