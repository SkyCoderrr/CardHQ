#pragma once

#include "domain/paths/PathTargetTypes.h"

#include <QDateTime>
#include <QHash>
#include <QObject>
#include <QSet>
#include <QString>
#include <QThread>
#include <optional>

namespace cardhq {

class PathValidatorService;
class ShellIconService;

class PathProbeWorker : public QObject
{
    Q_OBJECT
public:
    explicit PathProbeWorker(PathValidatorService *validator,
                             ShellIconService *shellIconService,
                             QObject *parent = nullptr);

public slots:
    void probePath(const QString &path);

signals:
    void probeFinished(const QString &path, const PathProbeResult &result);

private:
    PathValidatorService *m_validator = nullptr;
    ShellIconService *m_shellIconService = nullptr;
};

class PathAccessibilityCache : public QObject
{
    Q_OBJECT
public:
    explicit PathAccessibilityCache(PathValidatorService *validator,
                                    ShellIconService *shellIconService,
                                    QObject *parent = nullptr);
    ~PathAccessibilityCache() override;

    std::optional<PathProbeResult> lookupOrQueue(const QString &path);
    std::optional<PathProbeResult> lastKnownResult(const QString &path) const;
    void invalidate(const QString &path);
    void clear();

signals:
    void probeResolved(const QString &path, const PathProbeResult &result);

private slots:
    void handleProbeFinished(const QString &path, const PathProbeResult &result);

private:
    struct Entry {
        PathProbeResult probe;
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
