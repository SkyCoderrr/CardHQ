#include "infrastructure/system/ClipboardService.h"

#include <QClipboard>
#include <QGuiApplication>
#include <QUrl>

namespace cardhq {

namespace {
std::unique_ptr<QMimeData> cloneMimeData(const QMimeData *source)
{
    auto clone = std::make_unique<QMimeData>();
    if (!source) {
        return clone;
    }

    for (const QString &format : source->formats()) {
        clone->setData(format, source->data(format));
    }
    if (source->hasText()) {
        clone->setText(source->text());
    }
    if (source->hasHtml()) {
        clone->setHtml(source->html());
    }
    if (source->hasUrls()) {
        clone->setUrls(source->urls());
    }
    return clone;
}
}

std::unique_ptr<QMimeData> ClipboardService::cloneCurrentMimeData() const
{
    return cloneMimeData(QGuiApplication::clipboard()->mimeData());
}

void ClipboardService::restoreMimeData(std::unique_ptr<QMimeData> mimeData) const
{
    if (mimeData) {
        QGuiApplication::clipboard()->setMimeData(mimeData.release());
    }
}

void ClipboardService::setPlainText(const QString &text) const
{
    QGuiApplication::clipboard()->setText(text);
}

}

