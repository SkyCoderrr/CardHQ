#include "infrastructure/system/PathAccessibilityCache.h"

#include "infrastructure/system/PathValidatorService.h"
#include "infrastructure/system/ShellIconService.h"

#include <QMetaObject>

namespace cardhq {

namespace {
constexpr qint64 kCacheTtlMs = 2000;
}

PathProbeWorker::PathProbeWorker(PathValidatorService *validator,
                                 ShellIconService *shellIconService,
                                 QObject *parent)
    : QObject(parent)
    , m_validator(validator)
    , m_shellIconService(shellIconService)
{
}

void PathProbeWorker::probePath(const QString &path)
{
    PathProbeResult result;
    if (m_validator) {
        result = m_validator->probePath(path);
    }
    if (result.accessible && result.kind == TargetKind::File && m_shellIconService) {
        const ShellIconResult icon = m_shellIconService->resolveFileIcon(result.normalizedPath, QSize(32, 32));
        result.iconAvailable = icon.success;
        result.iconKey = icon.iconKey;
    }
    emit probeFinished(path, result);
}

PathAccessibilityCache::PathAccessibilityCache(PathValidatorService *validator,
                                               ShellIconService *shellIconService,
                                               QObject *parent)
    : QObject(parent)
{
    qRegisterMetaType<PathProbeResult>("PathProbeResult");
    m_worker = new PathProbeWorker(validator, shellIconService);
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

std::optional<PathProbeResult> PathAccessibilityCache::lookupOrQueue(const QString &path)
{
    const auto cached = lastKnownResult(path);
    if (!cached.has_value() || !entryIsFresh(m_entries.value(path), QDateTime::currentDateTimeUtc())) {
        queueProbe(path);
    }
    return cached;
}

std::optional<PathProbeResult> PathAccessibilityCache::lastKnownResult(const QString &path) const
{
    const auto it = m_entries.constFind(path);
    if (it == m_entries.constEnd()) {
        return std::nullopt;
    }
    return it->probe;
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

void PathAccessibilityCache::handleProbeFinished(const QString &path, const PathProbeResult &result)
{
    m_pendingPaths.remove(path);

    Entry entry;
    entry.probe = result;
    entry.checkedAt = QDateTime::currentDateTimeUtc();

    const auto it = m_entries.constFind(path);
    const bool changed = it == m_entries.constEnd()
        || it->probe.kind != result.kind
        || it->probe.accessible != result.accessible
        || it->probe.iconAvailable != result.iconAvailable
        || it->probe.iconKey != result.iconKey;
    m_entries.insert(path, entry);
    if (changed) {
        emit probeResolved(path, result);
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

