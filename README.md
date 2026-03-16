# CardHQ

Current version: `alpha.2`

CardHQ is a Qt 6 / QML desktop utility for managing two kinds of cards:

- `Snippet` cards: text snippets that can be copied or pasted into the last active application.
- `Path` cards: filesystem targets that can open folders in Explorer or shell-open files.

The app also supports:

- groups
- search and filtering
- drag reorder
- import/export
- undo
- always-on-top and tray-related settings
- Windows-specific clipboard/window integration

## Changelog

### `alpha.2`

- `Path` cards now support both folders and files as targets.
- File targets use Windows shell-open behavior and async shell icon loading.
- Broken or inaccessible path targets now render warning state instead of pretending to be valid folders.
- The add/edit card dialog now uses `Name` terminology and supports `Browse File` plus `Browse Folder`.
- Editing a card can now convert between `Snippet` and `Path` types while preserving card identity and ordering.
- Undo toast visibility is now restricted to card-delete toasts instead of unrelated success/error toasts.
- The system tray icon now exposes a right-click menu with `Open` and `Exit`.

## Current Architecture

The codebase is now organized into explicit `domain / application / infrastructure / presentation` layers. The main runtime flow is:

1. `main.cpp` starts the Qt app and loads QML.
2. `AppBootstrap` wires repositories, services, stores, models, and the facade.
3. `ShellFacade` exposes app state and actions to QML.
4. `ShellController` coordinates stores, dialog state, toasts, and read-model refreshes.
5. Stores and repositories execute business logic and persistence.

## Top-Level Layout

- `src/main.cpp`
  - App entry point.
  - Creates `QGuiApplication`, initializes `ShellFacade`, and loads the `CardHQ` QML module.

- `src/application`
  - Application coordination, use-case orchestration, and card/group/settings workflows.

- `src/domain`
  - Domain entities, value objects, and shared business rules.

- `src/infrastructure`
  - SQLite persistence, QSettings persistence, Win32/system integration, and runtime platform services.

- `src/presentation`
  - QML-facing models, facade/state objects, navigation state, and read-model assembly.

- `ui/qml`
  - QML screens and reusable components.

- `tests`
  - Current reconstruction-era backend tests.

- `docs`
  - Active project notes and refactor plans.

- `to be deleted`
  - Archived legacy code, unused QML, old notes, local editor config, and old build outputs kept outside the active repo tree for manual review before deletion.

## File Structure

### `src/application`

- `AppBootstrap.h/.cpp`
  - Composition root for the app.
  - Instantiates infrastructure services, application stores/controllers, presentation models, and the facade.

- `ShellController.h/.cpp`
  - No longer lives in `application`; it is part of the presentation layer.

- `CardCatalogStore.h/.cpp`
  - Application-layer store for card-related work.
  - Owns editor draft state.
  - Handles card CRUD, activation, reorder, restore, and ordering integration.

- `GroupStore.h/.cpp`
  - Application-layer store for group-related work.
  - Owns group-manager editing state.
  - Handles group load/create/rename/delete/reorder/restore.

- `SettingsStore.h/.cpp`
  - Application-layer store for settings and window state.
  - Handles settings draft state, persistence, topmost runtime application, and geometry updates.

- `CardOrderingController.h/.cpp`
  - Application service for persisted card ordering across `all`, `snippet`, and `path` scopes.

#### `src/application/snippets`

- `SnippetCardsController.h/.cpp`
  - Application controller for snippet cards.
  - Validates, creates, updates, deletes, restores, reloads, and persists snippet cards.

- `SnippetActivationService.h/.cpp`
  - Handles snippet copy/paste activation behavior using clipboard and foreground-window services.

#### `src/application/paths`

- `PathCardsController.h/.cpp`
  - Application controller for path cards.
  - Validates, creates, updates, deletes, restores, reloads, and persists path cards.

- `PathActivationService.h/.cpp`
  - Handles opening folders and shell-opening file targets.

### `src/domain`

#### `src/domain/snippets`

- `SnippetCard.h/.cpp`
  - Domain entity for snippet cards.
  - Includes JSON serialization helpers.

#### `src/domain/paths`

- `PathCard.h/.cpp`
  - Domain entity for path cards.
  - Includes JSON serialization helpers.

- `PathTargetTypes.h/.cpp`
  - Shared runtime types for target kind, validation, probing, shell-open, and shell-icon results.

#### `src/domain/shared`

- `AppSettings.h/.cpp`
  - Shared settings domain object.

- `WindowState.h/.cpp`
  - Window geometry and maximized-state domain object.

- `Group.h/.cpp`
  - Shared group domain entity.

- `CardRef.h`
  - Lightweight reference to a card using `type + id`.

- `CardOrderState.h`
  - Persisted ordering state for all scope permutations.

- `CardType.h`
  - Enum for snippet/path card types.

- `OrderScope.h`
  - Enum for `all`, `snippet`, `path` ordering scopes.

- `InsertPlacement.h`
  - Enum used during reorder placement.

- `ThemeMode.h`
  - Theme mode enum and string conversion helpers.

- `ValidationResult.h`
  - Shared validation result object.

### `src/infrastructure`

#### `src/infrastructure/storage`

- `StoragePaths.h/.cpp`
  - Defines app data file/database paths.

- `SqliteStorage.h/.cpp`
  - Shared SQLite database backend.
  - Creates schema and migrates existing JSON storage into SQLite on first use.

- `SnippetCardRepository.h/.cpp`
  - SQLite-backed repository for snippet cards.

- `PathCardRepository.h/.cpp`
  - SQLite-backed repository for path cards.

- `GroupRepository.h/.cpp`
  - SQLite-backed repository for groups.

- `CardOrderRepository.h/.cpp`
  - SQLite-backed repository for ordering state.

- `ImportExportService.h/.cpp`
  - Export/import snapshot service.
  - Still uses JSON snapshot files for explicit backup/restore.

- `JsonUtil.h/.cpp`
  - Lightweight helper for JSON file arrays.
  - Still used for migration/import-export support.

- `LegacyDataMigrationService.h/.cpp`
  - Migrates older on-disk app data/settings into the current runtime format.

#### `src/infrastructure/settings`

- `SettingsService.h/.cpp`
  - Persists app settings using `QSettings`.

- `WindowStateService.h/.cpp`
  - Persists window geometry/maximized state using `QSettings`.

- `WindowStatePersistenceCoordinator.h/.cpp`
  - Debounces window-state writes so the app does not persist on every geometry event.

#### `src/infrastructure/system`

- `ClipboardService.h/.cpp`
  - System clipboard operations for text/mime data.

- `FileClipboardService.h/.cpp`
  - File-path clipboard support.

- `ForegroundWindowService.h/.cpp`
  - Tracks the last non-app foreground window on Windows.

- `InputSimulationService.h/.cpp`
  - Sends keyboard chords like `Ctrl+V` into the active target window.

- `ExplorerService.h/.cpp`
  - Opens folders in Explorer.

- `NativeFileDialogService.h/.cpp`
  - Native file, folder, import, and export dialogs.

- `PathValidatorService.h/.cpp`
  - Validates, normalizes, and classifies path card targets.

- `ShellOpenService.h/.cpp`
  - Standard Windows shell-open support for file targets.

- `ShellIconService.h/.cpp`
  - Async-friendly shell icon extraction/cache support for file targets.

- `ShellIconImageProvider.h/.cpp`
  - QML image-provider bridge for cached shell icons.

- `TopmostWindowService.h/.cpp`
  - Applies always-on-top behavior to the app window.

- `PathAccessibilityCache.h/.cpp`
  - Async background probe cache for target kind, accessibility, and shell-icon metadata.

- `SystemTrayController.h/.cpp`
  - Tray hide/restore/quit integration and tray context menu.

#### `src/infrastructure/ui`

- `ThemeService.h/.cpp`
  - Applies runtime theme mode.

### `src/presentation`

- `ShellController.h/.cpp`
  - Main presentation coordinator.
  - Tracks navigation, dialog open/close state, toasts, undo state, and screen refreshes.
  - Delegates feature logic to application stores and applies async model updates.

- `ShellFacade.h/.cpp`
  - QObject bridge from C++ to QML.
  - Exposes properties, list models, typed state objects, and invokable commands used by QML.

- `CatalogReadModelBuilder.h/.cpp`
  - Builds `CardListItem` and `GroupListItem` vectors for the QML models from current app state.

- `FacadeStateObjects.h/.cpp`
  - Typed QObject-backed state objects for editor draft, settings draft, and group-manager state.

- `NavigationState.h`
  - Current screen navigation/filter state: active view, selected group, search query.

- `ToastState.h`
  - Current toast state shown to QML.

- `UndoAction.h`
  - Serialized undo payload metadata for cards/groups.

- `VisibleItemsModel.h/.cpp`
  - QAbstractListModel for visible cards.
  - Supports incremental row updates and targeted async path target/icon updates.

- `GroupsModel.h/.cpp`
  - QAbstractListModel for groups.
  - Supports incremental row updates.

#### `src/presentation/view`

- `CardListItem.h`
  - Presentation-facing card item data used by `VisibleItemsModel`.

- `GroupListItem.h`
  - Presentation-facing group item data used by `GroupsModel`.

- `EditorDraft.h`
  - Card editor dialog draft state.

- `SettingsDraft.h`
  - Settings dialog draft state.

### `ui/qml`

#### Main shell

- `ui/qml/shell/MainWindow.qml`
  - Main app window.
  - Hosts sidebar, header, card grid, dialogs, and footer count text.

- `ui/qml/shell/CardGridDragController.qml`
  - Dedicated drag/drop controller for the card grid.
  - Keeps reorder math out of `MainWindow.qml`.

- `ui/qml/shell/Sidebar.qml`
  - Left navigation rail for view mode and group selection.

- `ui/qml/shell/HeaderBar.qml`
  - Search, topmost toggle, add-card action, settings button.

- `ui/qml/shell/SetupDialog.qml`
  - Settings/import/export dialog.

#### Card UI

- `ui/qml/cards/CardTile.qml`
  - Visual card tile delegate used by the main card grid.
  - Renders folder, file shell icon, or broken-target fallback for path cards.

- `ui/qml/cards/AddEditCardDialog.qml`
  - Card create/edit dialog.
  - Supports file/folder browsing and cross-type edit conversion.

#### Group UI

- `ui/qml/groups/GroupManagerDialog.qml`
  - Group management dialog with reorder and rename flows.

#### Common/shared QML

- `ui/qml/AppTheme.qml`
  - QML theme tokens.

- `ui/qml/common/UndoToast.qml`
  - Bottom toast for undo and result messages.

### `tests`

#### Current tests

- `tests/current/test_main.cpp`
  - Current backend test runner.

- `tests/current/tst_CatalogReadModelBuilder.cpp`
  - Tests read-model generation logic.

- `tests/current/tst_SqliteStorage.cpp`
  - Tests SQLite repository round-trips and JSON-to-SQLite migration.

- `tests/TestEnvironment.h`
  - Shared test utilities for the current backend tests.

## Important Current Notes

- The runtime app path now follows the `domain / application / infrastructure / presentation` layer split described above.
- Persistence for cards/groups/order is now SQLite-backed.
- Import/export remains JSON snapshot-based.
- List models now update incrementally.
- The card grid is now a `GridView` with a dedicated drag controller, but the visible design is intended to remain the same.
- Files under `to be deleted/` are not part of the active app or test path.

## Build Notes

- CMake project with Qt 6.
- Main executable target: `CardHQApp`
- Current backend verification target: `CardHQBackendTests`

## Branch Safety

If you are working from the reconstruction branch:

- Original snapshot branch/commit:
  - `master` at `35dfb4e`

- Reconstruction branch:
  - `codex/backend-reconstruct`

This lets you return to the original version at any time.
