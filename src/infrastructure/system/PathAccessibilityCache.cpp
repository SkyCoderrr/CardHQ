#include "infrastructure/system/PathAccessibilityCache.h"

#include <QFileInfo>
#include <QMetaObject>

namespace cardhq {

namespace {
constexpr qint64 kCacheTtlMs = 2000;
}

PathProbeWorker::PathProbeWorker(QObject *parent)
    : QObject(parent)
{
}

void PathProbeWorker::probePath(const QString &path)
{
    emit probeFinished(path, QFileInfo(path).exists());
}

PathAccessibilityCache::PathAccessibilityCache(QObject *parent)
    : QObject(parent)
{
    m_worker = new PathProbeWorker();
    m_worker->moveToThread(&m_workerThread);
    connect(&m_workerThread, &QThread::finished, m_worker, &QObject::deleteLater);
    connect(m_worker, &PathProbeWorker::probeFinished, this, &PathAccessibilityCache::handleProbeFinished);
    m_workerThread.start();
}

PathAccessibilityCache::~PathAccessibilityCache()
{
    m_workerThread.quit();
    m_workerThread.wait();
}

bool PathAccessibilityCache::lookupOrQueue(const QString &path)
{
    bool known = false;
    const bool accessible = lastKnownAccessible(path, &known);
    if (!known || !entryIsFresh(m_entries.value(path), QDateTime::currentDateTimeUtc())) {
        queueProbe(path);
    }
    return accessible;
}

bool PathAccessibilityCache::lastKnownAccessible(const QString &path, bool *known) const
{
    const auto it = m_entries.constFind(path);
    if (it == m_entries.constEnd()) {
        if (known) {
            *known = false;
        }
        return false;
    }

    if (known) {
        *known = true;
    }
    return it->isAccessible;
}

void PathAccessibilityCache::invalidate(const QString &path)
{
    m_entries.remove(path);
    m_pendingPaths.remove(path);
}

void PathAccessibilityCache::clear()
{
    m_entries.clear();
    m_pendingPaths.clear();
}

void PathAccessibilityCache::handleProbeFinished(const QString &path, bool isAccessible)
{
    m_pendingPaths.remove(path);

    Entry entry;
    entry.isAccessible = isAccessible;
    entry.checkedAt = QDateTime::currentDateTimeUtc();

    const auto it = m_entries.constFind(path);
    const bool changed = it == m_entries.constEnd() || it->isAccessible != isAccessible;
    m_entries.insert(path, entry);
    if (changed) {
        emit accessibilityResolved(path, isAccessible);
    }
}

bool PathAccessibilityCache::entryIsFresh(const Entry &entry, const QDateTime &now) const
{
    return entry.checkedAt.isValid() && entry.checkedAt.msecsTo(now) <= kCacheTtlMs;
}

void PathAccessibilityCache::queueProbe(const QString &path)
{
    if (!m_worker || path.trimmed().isEmpty() || m_pendingPaths.contains(path)) {
        return;
    }

    m_pendingPaths.insert(path);
    QMetaObject::invokeMethod(m_worker, "probePath", Qt::QueuedConnection, Q_ARG(QString, path));
}

}

