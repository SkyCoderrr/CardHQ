#include "application/AppBootstrap.h"

#include "application/CardCatalogStore.h"
#include "presentation/CatalogReadModelBuilder.h"
#include "application/paths/PathActivationService.h"
#include "application/paths/PathCardsController.h"
#include "application/CardOrderingController.h"
#include "application/GroupStore.h"
#include "application/SettingsStore.h"
#include "presentation/ShellController.h"
#include "presentation/ShellFacade.h"
#include "application/snippets/SnippetActivationService.h"
#include "application/snippets/SnippetCardsController.h"
#include "presentation/GroupsModel.h"
#include "presentation/VisibleItemsModel.h"
#include "infrastructure/settings/SettingsService.h"
#include "infrastructure/settings/WindowStatePersistenceCoordinator.h"
#include "infrastructure/settings/WindowStateService.h"
#include "infrastructure/storage/CardOrderRepository.h"
#include "infrastructure/storage/GroupRepository.h"
#include "infrastructure/storage/ImportExportService.h"
#include "infrastructure/storage/LegacyDataMigrationService.h"
#include "infrastructure/storage/PathCardRepository.h"
#include "infrastructure/storage/SnippetCardRepository.h"
#include "infrastructure/storage/StoragePaths.h"
#include "infrastructure/system/ClipboardService.h"
#include "infrastructure/system/ExplorerService.h"
#include "infrastructure/system/FileClipboardService.h"
#include "infrastructure/system/ForegroundWindowService.h"
#include "infrastructure/system/InputSimulationService.h"
#include "infrastructure/system/NativeFileDialogService.h"
#include "infrastructure/system/ShellIconService.h"
#include "infrastructure/system/ShellOpenService.h"
#include "infrastructure/system/PathValidatorService.h"
#include "infrastructure/system/PathAccessibilityCache.h"
#include "infrastructure/system/SystemTrayController.h"
#include "infrastructure/system/TopmostWindowService.h"
#include "infrastructure/ui/ThemeService.h"

namespace cardhq {

AppBootstrap::AppBootstrap()
{
    m_paths = std::make_unique<StoragePaths>();
    m_migration = std::make_unique<LegacyDataMigrationService>(*m_paths);
    m_migration->runOnce();

    m_snippetRepo = std::make_unique<SnippetCardRepository>(*m_paths);
    m_pathRepo = std::make_unique<PathCardRepository>(*m_paths);
    m_groupRepo = std::make_unique<GroupRepository>(*m_paths);
    m_cardOrderRepo = std::make_unique<CardOrderRepository>(*m_paths);
    m_settingsService = std::make_unique<SettingsService>();
    m_windowStateService = std::make_unique<WindowStateService>();
    m_windowStatePersistence = std::make_unique<WindowStatePersistenceCoordinator>(m_windowStateService.get());
    m_importExport = std::make_unique<ImportExportService>();
    m_clipboardService = std::make_unique<ClipboardService>();
    m_foregroundWindowService = std::make_unique<ForegroundWindowService>();
    m_foregroundWindowService->startTracking();
    m_inputSimulationService = std::make_unique<InputSimulationService>();
    m_explorerService = std::make_unique<ExplorerService>();
    m_shellOpenService = std::make_unique<ShellOpenService>();
    m_shellIconService = std::make_unique<ShellIconService>();
    m_pathValidatorService = std::make_unique<PathValidatorService>();
    m_fileClipboardService = std::make_unique<FileClipboardService>();
    m_topmostService = std::make_unique<TopmostWindowService>();
    m_dialogService = std::make_unique<NativeFileDialogService>();
    m_systemTrayController = std::make_unique<SystemTrayController>();
    m_themeService = std::make_unique<ThemeService>();
    m_pathAccessibilityCache = std::make_unique<PathAccessibilityCache>(
        m_pathValidatorService.get(),
        m_shellIconService.get());
    m_catalogReadModelBuilder = std::make_unique<CatalogReadModelBuilder>();
    m_visibleItemsModel = std::make_unique<VisibleItemsModel>();
    m_groupsModel = std::make_unique<GroupsModel>();
    m_snippetActivationService = std::make_unique<SnippetActivationService>(
        m_clipboardService.get(), m_foregroundWindowService.get(), m_inputSimulationService.get());
    m_pathActivationService = std::make_unique<PathActivationService>(
        m_explorerService.get(), m_shellOpenService.get(), m_fileClipboardService.get());
    m_snippetController = std::make_unique<SnippetCardsController>(m_snippetRepo.get(), m_snippetActivationService.get());
    m_pathController = std::make_unique<PathCardsController>(
        m_pathRepo.get(), m_pathValidatorService.get(), m_pathActivationService.get(), m_fileClipboardService.get());
    m_cardOrderingController = std::make_unique<CardOrderingController>(m_cardOrderRepo.get());
    m_cardCatalogStore = std::make_unique<CardCatalogStore>(
        m_snippetController.get(),
        m_pathController.get(),
        m_cardOrderingController.get(),
        m_dialogService.get());
    m_groupStore = std::make_unique<GroupStore>(
        m_groupRepo.get(),
        m_snippetController.get(),
        m_pathController.get());
    m_settingsStore = std::make_unique<SettingsStore>(
        m_settingsService.get(),
        m_windowStateService.get(),
        m_windowStatePersistence.get(),
        m_topmostService.get(),
        m_themeService.get());
    m_shellController = std::make_unique<ShellController>(
        m_cardCatalogStore.get(),
        m_groupStore.get(),
        m_settingsStore.get(),
        m_importExport.get(),
        m_dialogService.get(),
        m_systemTrayController.get(),
        m_pathAccessibilityCache.get(),
        m_catalogReadModelBuilder.get(),
        m_visibleItemsModel.get(),
        m_groupsModel.get());
    m_shellFacade = std::make_unique<ShellFacade>(m_shellController.get());
}

AppBootstrap::~AppBootstrap() = default;

ShellFacade *AppBootstrap::facade() const
{
    return m_shellFacade.get();
}

ShellIconService *AppBootstrap::shellIconService() const
{
    return m_shellIconService.get();
}

}

