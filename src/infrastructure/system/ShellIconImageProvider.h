#pragma once

#include <QQuickImageProvider>

namespace cardhq {

class ShellIconService;

class ShellIconImageProvider final : public QQuickImageProvider
{
public:
    explicit ShellIconImageProvider(ShellIconService *shellIconService);

    QImage requestImage(const QString &id, QSize *size, const QSize &requestedSize) override;

private:
    ShellIconService *m_shellIconService = nullptr;
};

}
