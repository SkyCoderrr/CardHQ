#pragma once

#include <QString>

namespace cardhq {

class NativeFileDialogService
{
public:
    QString browseForFile(void *owner = nullptr) const;
    QString browseForFolder(void *owner = nullptr) const;
    QString openImportFile(void *owner = nullptr) const;
    QString saveExportFile(void *owner = nullptr) const;
};

}
