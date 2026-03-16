#pragma once

#include "domain/paths/PathTargetTypes.h"

#include <QHash>
#include <QImage>
#include <QMutex>
#include <QString>

class QFileIconProvider;

namespace cardhq {

class ShellIconService
{
public:
    ShellIconService();
    ~ShellIconService();

    ShellIconResult resolveFileIcon(const QString &targetPath, const QSize &logicalSize);
    QImage imageForKey(const QString &iconKey) const;

private:
    mutable QMutex m_mutex;
    QHash<QString, QImage> m_images;
    QFileIconProvider *m_provider = nullptr;
};

}
