#pragma once

#include <memory>

namespace cardhq {

class ShellFacade;
class SystemTrayController;
class ShellIconService;

class AppBootstrap
{
public:
    AppBootstrap();
    ~AppBootstrap();
    ShellFacade *facade() const;
    ShellIconService *shellIconService() const;

private:
    std::unique_ptr<class StoragePaths> m_paths;
    std::unique_ptr<class LegacyDataMigrationService> m_migration;
    std::unique_ptr<class SnippetCardRepository> m_snippetRepo;
    std::unique_ptr<class PathCardRepository> m_pathRepo;
    std::unique_ptr<class GroupRepository> m_groupRepo;
    std::unique_ptr<class CardOrderRepository> m_cardOrderRepo;
    std::unique_ptr<class SettingsService> m_settingsService;
    std::unique_ptr<class WindowStateService> m_windowStateService;
    std::unique_ptr<class WindowStatePersistenceCoordinator> m_windowStatePersistence;
    std::unique_ptr<class ImportExportService> m_importExport;
    std::unique_ptr<class ClipboardService> m_clipboardService;
    std::unique_ptr<class ForegroundWindowService> m_foregroundWindowService;
    std::unique_ptr<class InputSimulationService> m_inputSimulationService;
    std::unique_ptr<class ExplorerService> m_explorerService;
    std::unique_ptr<class ShellOpenService> m_shellOpenService;
    std::unique_ptr<ShellIconService> m_shellIconService;
    std::unique_ptr<class PathValidatorService> m_pathValidatorService;
    std::unique_ptr<class FileClipboardService> m_fileClipboardService;
    std::unique_ptr<class TopmostWindowService> m_topmostService;
    std::unique_ptr<class NativeFileDialogService> m_dialogService;
    std::unique_ptr<SystemTrayController> m_systemTrayController;
    std::unique_ptr<class ThemeService> m_themeService;
    std::unique_ptr<class PathAccessibilityCache> m_pathAccessibilityCache;
    std::unique_ptr<class CatalogReadModelBuilder> m_catalogReadModelBuilder;
    std::unique_ptr<class CardCatalogStore> m_cardCatalogStore;
    std::unique_ptr<class GroupStore> m_groupStore;
    std::unique_ptr<class SettingsStore> m_settingsStore;
    std::unique_ptr<class VisibleItemsModel> m_visibleItemsModel;
    std::unique_ptr<class GroupsModel> m_groupsModel;
    std::unique_ptr<class SnippetActivationService> m_snippetActivationService;
    std::unique_ptr<class PathActivationService> m_pathActivationService;
    std::unique_ptr<class SnippetCardsController> m_snippetController;
    std::unique_ptr<class PathCardsController> m_pathController;
    std::unique_ptr<class CardOrderingController> m_cardOrderingController;
    std::unique_ptr<class ShellController> m_shellController;
    std::unique_ptr<ShellFacade> m_shellFacade;
};

}
