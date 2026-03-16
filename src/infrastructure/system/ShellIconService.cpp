#include "infrastructure/system/ShellIconService.h"

#include <QCryptographicHash>
#include <QFileIconProvider>
#include <QFileInfo>
#include <QIcon>
#include <QMutexLocker>
#include <QPixmap>

namespace cardhq {

namespace {
QString buildIconKey(const QString &targetPath, const QSize &logicalSize)
{
    const QByteArray digest = QCryptographicHash::hash(
        targetPath.toUtf8() + QByteArrayLiteral("|")
            + QByteArray::number(logicalSize.width()) + QByteArrayLiteral("x")
            + QByteArray::number(logicalSize.height()),
        QCryptographicHash::Sha1);
    return QString::fromLatin1(digest.toHex());
}
}

ShellIconService::ShellIconService()
    : m_provider(new QFileIconProvider())
{
}

ShellIconService::~ShellIconService()
{
    delete m_provider;
}

ShellIconResult ShellIconService::resolveFileIcon(const QString &targetPath, const QSize &logicalSize)
{
    ShellIconResult result;
    result.logicalSize = logicalSize;

    if (!m_provider || targetPath.trimmed().isEmpty() || !logicalSize.isValid()) {
        return result;
    }

    const QString iconKey = buildIconKey(targetPath, logicalSize);
    {
        QMutexLocker locker(&m_mutex);
        if (m_images.contains(iconKey)) {
            result.success = true;
            result.iconKey = iconKey;
            result.isDefaultFallback = false;
            return result;
        }
    }

    const QIcon icon = m_provider->icon(QFileInfo(targetPath));
    if (icon.isNull()) {
        return result;
    }

    const QPixmap pixmap = icon.pixmap(logicalSize);
    if (pixmap.isNull()) {
        return result;
    }

    {
        QMutexLocker locker(&m_mutex);
        m_images.insert(iconKey, pixmap.toImage());
    }

    result.success = true;
    result.iconKey = iconKey;
    result.isDefaultFallback = false;
    return result;
}

QImage ShellIconService::imageForKey(const QString &iconKey) const
{
    QMutexLocker locker(&m_mutex);
    return m_images.value(iconKey);
}

}
