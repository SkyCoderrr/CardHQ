#pragma once

#include <QString>

namespace cardhq {

class NativeFileDialogService
{
public:
    QString browseForFolder(void *owner = nullptr) const;
    QString openImportFile(void *owner = nullptr) const;
    QString saveExportFile(void *owner = nullptr) const;
};

}
