#include "infrastructure/system/ShellIconImageProvider.h"

#include "infrastructure/system/ShellIconService.h"

namespace cardhq {

ShellIconImageProvider::ShellIconImageProvider(ShellIconService *shellIconService)
    : QQuickImageProvider(QQuickImageProvider::Image)
    , m_shellIconService(shellIconService)
{
}

QImage ShellIconImageProvider::requestImage(const QString &id, QSize *size, const QSize &requestedSize)
{
    Q_UNUSED(requestedSize)

    const QImage image = m_shellIconService ? m_shellIconService->imageForKey(id) : QImage();
    if (size) {
        *size = image.size();
    }
    return image;
}

}
