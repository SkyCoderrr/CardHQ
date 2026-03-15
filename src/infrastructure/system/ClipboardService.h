#pragma once

#include <QMimeData>
#include <memory>

namespace cardhq {

class ClipboardService
{
public:
    std::unique_ptr<QMimeData> cloneCurrentMimeData() const;
    void restoreMimeData(std::unique_ptr<QMimeData> mimeData) const;
    void setPlainText(const QString &text) const;
};

}
