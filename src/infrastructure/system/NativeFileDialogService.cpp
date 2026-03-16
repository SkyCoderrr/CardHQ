#include "infrastructure/system/NativeFileDialogService.h"

#ifdef Q_OS_WIN
#include <qt_windows.h>
#include <shobjidl.h>
#endif

namespace cardhq {

#ifdef Q_OS_WIN
namespace {
QString fileDialogPath(DWORD options, const COMDLG_FILTERSPEC *filters, UINT filterCount, bool saveDialog)
{
    IFileDialog *dialog = nullptr;
    HRESULT hr = saveDialog
        ? CoCreateInstance(CLSID_FileSaveDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog))
        : CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog));
    if (FAILED(hr) || !dialog) {
        return {};
    }

    DWORD currentOptions = 0;
    dialog->GetOptions(&currentOptions);
    dialog->SetOptions(currentOptions | options);
    if (filters && filterCount > 0) {
        dialog->SetFileTypes(filterCount, filters);
    }
    dialog->SetDefaultExtension(L"json");

    QString result;
    if (SUCCEEDED(dialog->Show(nullptr))) {
        IShellItem *item = nullptr;
        if (SUCCEEDED(dialog->GetResult(&item)) && item) {
            PWSTR rawPath = nullptr;
            if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &rawPath)) && rawPath) {
                result = QString::fromWCharArray(rawPath);
                CoTaskMemFree(rawPath);
            }
            item->Release();
        }
    }
    dialog->Release();
    return result;
}
}
#endif

QString NativeFileDialogService::browseForFolder(void *) const
{
#ifdef Q_OS_WIN
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    const COMDLG_FILTERSPEC filters[] = {};
    const QString result = fileDialogPath(FOS_PICKFOLDERS | FOS_PATHMUSTEXIST, filters, 0, false);
    CoUninitialize();
    return result;
#else
    return {};
#endif
}

QString NativeFileDialogService::browseForFile(void *) const
{
#ifdef Q_OS_WIN
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    const COMDLG_FILTERSPEC filters[] = {
        {L"All Files", L"*.*"}
    };
    const QString result = fileDialogPath(FOS_FILEMUSTEXIST | FOS_PATHMUSTEXIST, filters, 1, false);
    CoUninitialize();
    return result;
#else
    return {};
#endif
}

QString NativeFileDialogService::openImportFile(void *) const
{
#ifdef Q_OS_WIN
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    const COMDLG_FILTERSPEC filters[] = {
        {L"JSON Files", L"*.json"},
        {L"All Files", L"*.*"}
    };
    const QString result = fileDialogPath(FOS_FILEMUSTEXIST | FOS_PATHMUSTEXIST, filters, 2, false);
    CoUninitialize();
    return result;
#else
    return {};
#endif
}

QString NativeFileDialogService::saveExportFile(void *) const
{
#ifdef Q_OS_WIN
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    const COMDLG_FILTERSPEC filters[] = {
        {L"JSON Files", L"*.json"},
        {L"All Files", L"*.*"}
    };
    const QString result = fileDialogPath(FOS_PATHMUSTEXIST | FOS_OVERWRITEPROMPT, filters, 2, true);
    CoUninitialize();
    return result;
#else
    return {};
#endif
}

}

