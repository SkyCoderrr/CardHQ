# CardHQ C++ Restructure Spec

## 0. Scope

- Purpose: describe current code structure and functions, then specify structural and functional changes required to satisfy [UI.md](C:/Users/sky20/Documents/Cards/UI.md) and [UX.md](C:/Users/sky20/Documents/Cards/UX.md).
- Constraint: final merged application must be fully C++/Qt. No Python runtime, no Tkinter, no pywin32, no pystray.
- Source apps:
  - C++ host: `C:\Users\sky20\Documents\Cards`
  - Python reference behavior: `C:\Users\sky20\Documents\NexusPath`

## 0.1 Required Build / Runtime Targets

- Operating system target:
  - Windows 11 x64 primary target
  - Windows-specific shell/tray/Explorer behavior is allowed and expected
- Compiler / language target:
  - C++ standard: `C++17`
  - Must remain compatible with current project setting in [CMakeLists.txt](C:/Users/sky20/Documents/Cards/CMakeLists.txt)
- Build system target:
  - CMake minimum version: `3.24`
- Qt target:
  - Minimum supported Qt version: `Qt 6.5`
  - Use `qt_standard_project_setup(REQUIRES 6.5)` compatibility baseline
  - Do not require Qt APIs introduced only after 6.5 unless project toolchain is upgraded first
- Qt modules currently configured and safe to rely on:
  - `Qt6::Core`
  - `Qt6::Gui`
  - `Qt6::Qml`
  - `Qt6::Quick`
  - `Qt6::QuickControls2`
  - `Qt6::QuickLayouts`
  - `Qt6::Test`
- QML engine / style target:
  - QML runtime is Qt Quick on Qt 6.5+
  - Quick Controls style currently forced to `Basic` in [src/main.cpp](C:/Users/sky20/Documents/Cards/src/main.cpp)
  - New QML should remain compatible with `Basic` style unless style strategy is deliberately changed

## 0.2 QML Version / Import Guidance

- Current code uses versionless Qt 6 imports, e.g.:
  - `import QtQuick`
  - `import QtQuick.Controls`
  - `import QtQuick.Layouts`
- Recommendation for all new QML in this repo:
  - continue using versionless imports for Qt 6 consistency
  - continue importing the local module as `import CardHQ`
  - do not introduce Qt 5 style version-pinned imports such as `import QtQuick 2.15`
- Required compatibility target for other AI:
  - write QML that is valid on `Qt 6.5`
  - avoid APIs that are known to require newer Qt 6 minors unless explicitly gated
- Local QML module configuration:
  - module URI: `CardHQ`
  - module version declared in CMake: `1.0`
  - configured in [CMakeLists.txt](C:/Users/sky20/Documents/Cards/CMakeLists.txt) via `qt_add_qml_module(CardHQApp URI CardHQ VERSION 1.0 ...)`

## 0.3 Recommended QML/Qt API Constraints for Other AI

- Safe Qt Quick features already in use and acceptable:
  - `ApplicationWindow`
  - `Dialog`
  - `ScrollView`
  - `Flickable`
  - `Repeater`
  - `Grid`
  - `RowLayout`
  - `ColumnLayout`
  - `Flow`
  - `Loader`
  - `MouseArea`
  - `HoverHandler`
  - `WheelHandler`
  - `DropArea`
  - `PropertyAnimation`
  - `NumberAnimation`
  - `ColorAnimation`
  - `SequentialAnimation`
  - `Translate`
- Avoid unless verified against Qt 6.5:
  - newer Controls/Quick APIs added in later Qt 6 minors
  - platform-specific QML modules not already in project
  - experimental modules
- QML coding constraints:
  - prefer declarative state exposed from C++ facade over complex JS business logic
  - keep reorder math and visual-only transforms in QML if UI-local
  - move validation, persistence, import/export, shell operations, tray logic, and card execution logic into C++

## 0.4 Windows Integration Guidance

- For other AI implementing system features:
  - tray: use `QSystemTrayIcon`
  - file explorer open: use `QProcess::startDetached` or ShellExecute-compatible Win32 path
  - copy files/folders into destination directories: use Win32 shell file APIs or equivalent Windows-native implementation
  - always-on-top: use Qt window flags if sufficient, Win32 interop only when necessary
  - clipboard file-path extraction: prefer Qt clipboard MIME APIs first, then add Windows-specific parsing only if required

## 0.5 Testing / Packaging Compatibility Targets

- Tests:
  - continue using `Qt6::Test`
  - unit tests should remain runnable through the existing `CardHQTests` target
- Packaging:
  - existing packaging path is Windows/NSIS through [CMakeLists.txt](C:/Users/sky20/Documents/Cards/CMakeLists.txt)
  - new architecture should not assume Python packaging or external runtime dependencies
- Data storage:
  - continue using Windows user-scoped app data under `QStandardPaths::AppDataLocation` unless a deliberate migration plan is introduced

## 1. Existing CardHQ C++ Structure

### 1.1 Build / Packaging Layer

- File: [CMakeLists.txt](C:/Users/sky20/Documents/Cards/CMakeLists.txt)
- Function:
  - defines `CardHQCore` static library and `CardHQApp` executable
  - enables Qt `Core`, `Gui`, `Qml`, `Quick`, `QuickControls2`, `QuickLayouts`, `Test`
  - packages QML assets
  - configures Windows icon/NSIS packaging
  - builds `CardHQTests`
- Current implication:
  - project assumes one app module and one domain model
  - no modular split for multiple card types or shell/app-level services

### 1.2 Entry Point / App Boot

- File: [src/main.cpp](C:/Users/sky20/Documents/Cards/src/main.cpp)
- Function:
  - initializes `QGuiApplication`
  - sets organization/app name
  - constructs `BackendFacade`
  - loads `Main.qml`
  - applies Windows titlebar color based on `darkMode`
- Current implication:
  - only one backend object exposed to QML
  - no app shell controller, no tray bootstrap, no import/export bootstrap, no migration bootstrap

### 1.3 Application Controller Layer

- File: [src/app/AppController.h](C:/Users/sky20/Documents/Cards/src/app/AppController.h)
- File: [src/app/AppController.cpp](C:/Users/sky20/Documents/Cards/src/app/AppController.cpp)
- Function:
  - loads settings, groups, cards
  - normalizes group/card order
  - manages CRUD for snippet cards
  - manages CRUD for groups
  - filters cards by selected group and search query
  - activates a card through `PasteService`
  - persists cards/groups/settings
- Current data assumptions:
  - one card type only
  - card payload fields: `id`, `title`, `text`, `groupId`, `color`, `orderIndex`, timestamps
  - activation semantics: copy snippet text, optionally paste into previous window
- Current limitations vs spec:
  - no path-card model
  - no type filter (`All Items`, `Snippet Cards`, `Path Cards`)
  - no always-on-top setting
  - no theme mode (`System`, `Dark`, `Light`)
  - no tray/minimize behavior
  - no import/export
  - undo is only for Ctrl+Z into previous app, not delete undo

### 1.4 QML Bridge Layer

- File: [src/app/BackendFacade.h](C:/Users/sky20/Documents/Cards/src/app/BackendFacade.h)
- File: [src/app/BackendFacade.cpp](C:/Users/sky20/Documents/Cards/src/app/BackendFacade.cpp)
- Function:
  - exposes state to QML as `QVariantList` / `QVariantMap`
  - exposes commands for card CRUD, group CRUD, search, selection, paste mode, dark mode
  - exposes editor dialog state and group manager dialog state
  - exposes toast state
  - polls `ForegroundWindowService`
- Current implication:
  - facade schema is snippet-specific
  - dialog state model assumes only snippet cards
  - no setup dialog state
  - no view mode / card type filter state
  - no delete-undo payload state
  - no file/path execution API

### 1.5 Domain Layer

#### Card

- File: [src/domain/Card.h](C:/Users/sky20/Documents/Cards/src/domain/Card.h)
- File: [src/domain/Card.cpp](C:/Users/sky20/Documents/Cards/src/domain/Card.cpp)
- Fields:
  - `id`
  - `title`
  - `text`
  - `groupId`
  - `color`
  - `orderIndex`
  - `createdAt`
  - `updatedAt`
- Function:
  - snippet card storage and JSON conversion
- Limitation:
  - cannot represent path cards without abusing `text`

#### Group

- File: [src/domain/Group.h](C:/Users/sky20/Documents/Cards/src/domain/Group.h)
- File: [src/domain/Group.cpp](C:/Users/sky20/Documents/Cards/src/domain/Group.cpp)
- Fields:
  - `id`
  - `name`
  - `orderIndex`
- Function:
  - group storage and JSON conversion
- Limitation:
  - delete fallback currently uses `"all"`/`"All"` while UX spec expects fallback to `General`

#### AppSettings

- File: [src/domain/AppSettings.h](C:/Users/sky20/Documents/Cards/src/domain/AppSettings.h)
- Fields:
  - `darkMode`
  - `pasteMode`
  - `restoreClipboard`
- Limitation:
  - settings surface is too narrow for CardHQ

### 1.6 Persistence / Service Layer

#### CardRepository

- File: [src/services/CardRepository.h](C:/Users/sky20/Documents/Cards/src/services/CardRepository.h)
- File: [src/services/CardRepository.cpp](C:/Users/sky20/Documents/Cards/src/services/CardRepository.cpp)
- Function:
  - saves `cards.json`
  - saves `groups.json`
  - stores data in `QStandardPaths::AppDataLocation`
- Limitation:
  - repository name and schema assume one card type only
  - no import/export facility

#### SettingsService

- File: [src/services/SettingsService.h](C:/Users/sky20/Documents/Cards/src/services/SettingsService.h)
- File: [src/services/SettingsService.cpp](C:/Users/sky20/Documents/Cards/src/services/SettingsService.cpp)
- Function:
  - loads/saves `QSettings`
- Current keys:
  - `ui/darkMode`
  - `behavior/pasteMode`
  - `behavior/restoreClipboard`
- Limitation:
  - not aligned with setup dialog spec

#### ClipboardService

- File: [src/services/ClipboardService.h](C:/Users/sky20/Documents/Cards/src/services/ClipboardService.h)
- File: [src/services/ClipboardService.cpp](C:/Users/sky20/Documents/Cards/src/services/ClipboardService.cpp)
- Function:
  - snapshot/restore current clipboard
  - set plain text
  - clone generic mime data
- Reusable for CardHQ:
  - snippet copy workflow
  - generic clipboard preservation
- Missing for path cards:
  - detect file items on clipboard
  - parse text clipboard into file paths

#### ForegroundWindowService

- File: [src/services/ForegroundWindowService.h](C:/Users/sky20/Documents/Cards/src/services/ForegroundWindowService.h)
- File: [src/services/ForegroundWindowService.cpp](C:/Users/sky20/Documents/Cards/src/services/ForegroundWindowService.cpp)
- Function:
  - tracks last valid non-app foreground window
- Reusable for CardHQ:
  - only for snippet paste mode / undo shortcut
- Not needed for path card open-folder action

#### InputSimulationService

- File: [src/services/InputSimulationService.h](C:/Users/sky20/Documents/Cards/src/services/InputSimulationService.h)
- File: [src/services/InputSimulationService.cpp](C:/Users/sky20/Documents/Cards/src/services/InputSimulationService.cpp)
- Function:
  - activate target window
  - send Ctrl+V / Ctrl+Z
- Reusable for CardHQ:
  - snippet paste mode and snippet undo shortcut only

#### PasteService

- File: [src/services/PasteService.h](C:/Users/sky20/Documents/Cards/src/services/PasteService.h)
- File: [src/services/PasteService.cpp](C:/Users/sky20/Documents/Cards/src/services/PasteService.cpp)
- Function:
  - snippet activation workflow
  - set clipboard text
  - optionally activate prior window and send paste
  - optionally restore previous clipboard
  - send Ctrl+Z undo
- Limitation:
  - service semantics are snippet-specific
  - name `PasteService` will become misleading in unified app

### 1.7 UI Layer (QML)

#### Main Window

- File: [ui/qml/Main.qml](C:/Users/sky20/Documents/Cards/ui/qml/Main.qml)
- Function:
  - top header bar
  - secondary horizontal group bar
  - card count
  - card grid
  - editor dialog
  - group manager dialog
  - toast
  - drag/reorder preview
- Current layout:
  - no sidebar
  - no setup dialog
  - no system view filters
  - no unified card types
- Conflict with spec:
  - root layout must be 2-column with fixed sidebar
  - groups must move to sidebar
  - type filter becomes first-class navigation

#### Card Editor

- File: [ui/qml/components/CardEditorDialog.qml](C:/Users/sky20/Documents/Cards/ui/qml/components/CardEditorDialog.qml)
- Function:
  - create/edit snippet card
  - name field
  - group picker
  - snippet text area
  - color picker
- Limitation:
  - no card type segment
  - no path input
  - no browse button
  - no type-aware validation

#### Group Manager

- File: [ui/qml/components/GroupManagerDialog.qml](C:/Users/sky20/Documents/Cards/ui/qml/components/GroupManagerDialog.qml)
- Function:
  - add group
  - rename group inline
  - delete group
- Mostly reusable:
  - modal shell
  - inline edit behavior
- Required changes:
  - default-group fallback naming
  - move group entry point to sidebar

#### Card Tile

- File: [ui/qml/components/CardTile.qml](C:/Users/sky20/Documents/Cards/ui/qml/components/CardTile.qml)
- Function:
  - render one snippet card
  - hover/press/drag visuals
  - click to activate snippet
  - edit/delete buttons
  - tooltip shows full snippet text
- Limitation:
  - body assumes snippet text
  - primary action button semantics do not match spec
  - no support for path cards
  - footer primary action is missing separate `Copy`/`Open` button per spec

#### Theme

- File: [ui/qml/AppTheme.qml](C:/Users/sky20/Documents/Cards/ui/qml/AppTheme.qml)
- Function:
  - defines radii, theme colors, accent palette
- Reusable:
  - palette is already close to `UI.md`
- Required changes:
  - align exact panel/card colors
  - add constants for sidebar selected state, strong border, dialog styling, setup dialog

### 1.8 Tests

- Directory: [tests/unit](C:/Users/sky20/Documents/Cards/tests/unit)
- Coverage areas:
  - repository
  - settings service
  - app controller card/group logic
  - backend facade state/signal behavior
  - paste service
  - search/filter
  - reorder logic
- Strength:
  - existing C++ test harness is good base
- Limitation:
  - no path-card logic
  - no import/export
  - no delete undo
  - no view/type filtering
  - no setup/tray behavior

## 2. Existing NexusPath Python Structure and Reusable Logic

### 2.1 Core Controller

- File: [nexuspath/controllers/app_controller.py](C:/Users/sky20/Documents/NexusPath/nexuspath/controllers/app_controller.py)
- Provides:
  - path-card CRUD
  - path validation
  - open destination folder
  - paste clipboard file items to destination folder
  - drag/drop external files onto destination card
  - reorder logic
  - window topmost handling
  - tray hide/restore/exit handling
  - settings dialog behavior
- Reusable conceptually in C++:
  - all path-card behaviors
  - topmost/tray settings behavior

### 2.2 Domain / State

- File: [nexuspath/models.py](C:/Users/sky20/Documents/NexusPath/nexuspath/models.py)
- File: [nexuspath/state.py](C:/Users/sky20/Documents/NexusPath/nexuspath/state.py)
- Provides:
  - `PathCardModel`
  - settings with theme mode, topmost, close/minimize to tray, window bounds
  - UI state persistence
  - path-card reorder and touch logic
- Reusable conceptually in C++:
  - path-card schema
  - settings schema for setup dialog
  - window geometry persistence

### 2.3 Services with Strong Reuse Value

#### ValidatorService

- File: [nexuspath/services/validator_service.py](C:/Users/sky20/Documents/NexusPath/nexuspath/services/validator_service.py)
- Reusable C++ logic:
  - normalize path
  - ensure path is existing directory
  - ensure path is accessible
  - separate create validation and execute validation

#### ShellService

- File: [nexuspath/services/shell_service.py](C:/Users/sky20/Documents/NexusPath/nexuspath/services/shell_service.py)
- Reusable C++ logic:
  - open Explorer to path
  - copy shell clipboard file items to destination folder
  - shell-copy dropped files/folders to destination folder
  - set always-on-top
- Must be rewritten in C++:
  - use `QProcess`/Win32/Shell API, not Python subprocess or pywin32 wrappers

#### ClipboardService

- File: [nexuspath/services/clipboard_service.py](C:/Users/sky20/Documents/NexusPath/nexuspath/services/clipboard_service.py)
- Reusable C++ logic:
  - detect file paths in clipboard
  - handle both shell file drop data and text paths

#### DragDropService

- File: [nexuspath/services/dragdrop_service.py](C:/Users/sky20/Documents/NexusPath/nexuspath/services/dragdrop_service.py)
- Reusable C++ logic:
  - parse raw drop payload into file paths

#### TrayService

- File: [nexuspath/services/tray_service.py](C:/Users/sky20/Documents/NexusPath/nexuspath/services/tray_service.py)
- Reusable conceptually:
  - tray icon lifecycle
  - show/exit actions
- Must be rewritten with `QSystemTrayIcon`

### 2.4 Non-Reusable Python Structure

- Tkinter / CustomTkinter UI tree:
  - [nexuspath/ui/main_window.py](C:/Users/sky20/Documents/NexusPath/nexuspath/ui/main_window.py)
  - [nexuspath/ui/path_card.py](C:/Users/sky20/Documents/NexusPath/nexuspath/ui/path_card.py)
- Reason:
  - behavior reusable, implementation not reusable

## 3. Gap Analysis Against UI.md and UX.md

### 3.1 Root Product Shape

Spec requires:
- single app shell
- sidebar navigation
- unified workspace for multiple card types
- setup dialog
- add/edit dialog with type switch

Current CardHQ:
- single snippet-card feature app
- no sidebar
- no type-aware shell
- no setup dialog

Conclusion:
- current app is a feature module, not the final product shell

### 3.2 Data Model Gap

Spec requires:
- `All Items`
- `Snippet Cards`
- `Path Cards`
- unified filtering and groups across card types

Current CardHQ:
- only snippet cards

Conclusion:
- current `Card` struct is insufficient
- do not overload current `Card.text` with path data

### 3.3 Behavior Gap

Spec requires:
- snippet copy action
- path open action
- setup dialog for tray/theme/import/export
- pin/always-on-top
- delete undo
- browse-for-folder in editor

Current CardHQ:
- snippet copy/paste only
- no path workflow
- no setup dialog
- no import/export
- no delete undo
- no tray behavior

### 3.4 UI Layout Gap

Spec requires:
- fixed 240px sidebar
- top header attached to main workspace
- grid under header
- groups in sidebar

Current CardHQ:
- header + horizontal group strip above grid

Conclusion:
- `Main.qml` needs structural rewrite, not incremental patching

## 4. Recommended Target Structure

### 4.1 High-Level Principle

- Make `CardHQ` the host repository/build system.
- Replace current single-feature app structure with:
  - shell/app module
  - snippet feature module
  - path feature module
  - shared infra/services module
- Keep the code fully C++/Qt.

### 4.2 Recommended Directory Layout

```text
src/
  app/
    shell/
      AppBootstrap.h/.cpp
      ShellController.h/.cpp
      ShellFacade.h/.cpp
      NavigationState.h
      DialogState.h
      ToastState.h
    snippets/
      SnippetCardsController.h/.cpp
      SnippetActivationService.h/.cpp
    paths/
      PathCardsController.h/.cpp
      PathActivationService.h/.cpp
  domain/
    shared/
      CardType.h
      Group.h/.cpp
      AppSettings.h
      WindowState.h
    snippets/
      SnippetCard.h/.cpp
    paths/
      PathCard.h/.cpp
    view/
      CardListItem.h/.cpp
  services/
    storage/
      GroupRepository.h/.cpp
      SnippetCardRepository.h/.cpp
      PathCardRepository.h/.cpp
      ImportExportService.h/.cpp
      LegacyNexusPathImportService.h/.cpp
    settings/
      SettingsService.h/.cpp
      WindowStateService.h/.cpp
    system/
      ClipboardService.h/.cpp
      FileClipboardService.h/.cpp
      ForegroundWindowService.h/.cpp
      InputSimulationService.h/.cpp
      ExplorerService.h/.cpp
      ShellFileOperationService.h/.cpp
      PathValidatorService.h/.cpp
      TrayService.h/.cpp
      TopmostWindowService.h/.cpp
    ui/
      FileDialogService.h/.cpp
      ThemeService.h/.cpp
tests/
  unit/
    shell/
    snippets/
    paths/
    storage/
    system/
ui/qml/
  shell/
    MainWindow.qml
    Sidebar.qml
    HeaderBar.qml
    SetupDialog.qml
  cards/
    UnifiedCardTile.qml
    SnippetCardTileBody.qml
    PathCardTileBody.qml
    UnifiedCardEditorDialog.qml
  groups/
    GroupManagerDialog.qml
  common/
    ToneButton.qml
    ModeSegment.qml
    ColorPickerRow.qml
    UndoToast.qml
    SearchField.qml
  AppTheme.qml
```

## 5. Recommended Domain Changes

### 5.1 Card Types

Add enum:

```cpp
enum class CardType {
    Snippet,
    Path
};
```

Reason:
- required by sidebar filters
- required by unified editor
- required by unified grid rendering

### 5.2 Separate Domain Models

#### SnippetCard

Fields:
- `id`
- `alias`
- `content`
- `groupId`
- `accentColor`
- `orderIndex`
- `createdAt`
- `updatedAt`
- `lastUsedAt`

#### PathCard

Fields:
- `id`
- `alias`
- `path`
- `groupId`
- `accentColor`
- `orderIndex`
- `createdAt`
- `updatedAt`
- `lastUsedAt`

Reason:
- both share several fields but execute differently
- avoids nullable/ambiguous payload fields

### 5.3 View Model for Unified Grid

Add `CardListItem` projection for QML:
- `id`
- `type`
- `alias`
- `primaryText`
- `secondaryText`
- `groupId`
- `groupName`
- `accentColor`
- `orderIndex`
- `isAccessible`
- `supportsPaste`
- `supportsOpen`

Reason:
- grid can be unified without leaking raw domain structs into QML

### 5.4 Settings Expansion

Replace current `AppSettings` with:
- `themeMode` enum/string: `system`, `dark`, `light`
- `alwaysOnTop`
- `closeToTray`
- `minimizeToTray`
- `snippetPasteMode`
- `restoreClipboard`
- optional `showTooltips`

Add separate `WindowState`:
- `width`
- `height`
- `x`
- `y`
- `maximized`

Reason:
- aligns with `NexusPath` and `UI.md`/`UX.md`
- avoids mixing window geometry with behavioral settings

## 6. Recommended Controller / Facade Changes

### 6.1 Replace Current AppController Role

Current `AppController` is overloaded. Split responsibilities.

#### ShellController

Responsibilities:
- load settings/window state/groups
- own active view filter
- own global search query
- coordinate snippet/path controllers
- merge visible data for QML
- own dialog states
- own toast/undo payload state
- own setup/import/export commands
- own topmost and tray policy interactions

#### SnippetCardsController

Responsibilities:
- snippet CRUD
- snippet reorder
- snippet execution: copy or paste-to-last-window
- snippet delete undo payload generation

#### PathCardsController

Responsibilities:
- path CRUD
- path validation status
- path reorder
- open folder action
- paste clipboard file items into folder
- accept dropped external files
- path delete undo payload generation

### 6.2 Replace Current BackendFacade with ShellFacade

Expose properties:
- `visibleItems`
- `groups`
- `activeView`
- `selectedGroupId`
- `searchQuery`
- `settingsDialogOpen`
- `editorDialogOpen`
- `groupManagerOpen`
- `editingCardDraft`
- `toastVisible`
- `toastTitle`
- `toastSubtitle`
- `toastUndoAvailable`
- `themeMode`
- `alwaysOnTop`
- `closeToTray`
- `minimizeToTray`

Expose commands:
- `setActiveView(view)`
- `setSearchQuery(query)`
- `setSelectedGroupId(groupId)`
- `openCreateCardDialog(type?)`
- `openEditCardDialog(cardId, type)`
- `saveCard(payload)`
- `deleteCard(cardId, type)`
- `activateCard(cardId, type)`
- `pasteIntoPathCard(cardId)`
- `openPathCard(cardId)`
- `createGroup(name)`
- `renameGroup(groupId, newName)`
- `deleteGroup(groupId)`
- `openSetupDialog()`
- `saveSettings(payload)`
- `exportData()`
- `importData()`
- `undoLastAction()`
- `browseForFolder()`

## 7. Recommended Repository / Persistence Changes

### 7.1 Split Repositories

Replace current `CardRepository` role with:
- `SnippetCardRepository`
- `PathCardRepository`
- `GroupRepository`

Storage recommendation:
- `snippet_cards.json`
- `path_cards.json`
- `groups.json`

Reason:
- easiest migration path
- easiest test boundaries
- avoids schema churn in first large rewrite

### 7.2 Import / Export

Add `ImportExportService`.

Export payload recommendation:

```json
{
  "version": 1,
  "settings": { ... },
  "windowState": { ... },
  "groups": [ ... ],
  "snippetCards": [ ... ],
  "pathCards": [ ... ]
}
```

Import rules:
- validate schema version
- prompt before overwrite
- replace repositories atomically
- refresh UI state immediately

### 7.3 Optional Legacy Import

Add `LegacyNexusPathImportService`.

Purpose:
- one-time importer from `%APPDATA%\\NexusPath\\config.json` / `state.json`
- maps NexusPath cards/settings into new path-card repository/settings

This is optional for first CardHQ release but low-cost and useful.

## 8. Recommended System Service Changes

### 8.1 Keep Existing Snippet Services

Retain with minor renaming/re-scoping:
- `ClipboardService`
- `ForegroundWindowService`
- `InputSimulationService`
- `PasteService` -> rename to `SnippetActivationService`

### 8.2 Add Path-Specific Services

#### PathValidatorService

Functions:
- `normalizePath(QString)`
- `isExistingDirectory(QString)`
- `isAccessibleDirectory(QString)`
- `validateNewPathCard(alias, path)`
- `validateExecutionTarget(path)`

#### ExplorerService

Functions:
- `openFolder(QString path)`

Implementation:
- `QProcess::startDetached("explorer.exe", { normalizedPath })` or Win32 shell execute

#### FileClipboardService

Functions:
- `clipboardContainsFilePaths()`
- `getClipboardFilePaths()`
- `parseTextPaths(QString rawText)`

Implementation:
- use `QClipboard::mimeData()`
- inspect `urls()`, shell formats, plain text

#### ShellFileOperationService

Functions:
- `copyItemsToDirectory(QStringList sources, QString destination, HWND owner = nullptr)`
- `pasteClipboardItemsToDirectory(QString destination, HWND owner = nullptr)`

Implementation:
- Win32 shell file operation / modern shell API

#### TrayService

Functions:
- start tray icon
- show/restore app
- exit app
- handle close/minimize policy

Implementation:
- `QSystemTrayIcon`

#### TopmostWindowService

Functions:
- apply/remove always-on-top on active app window

Implementation:
- Qt `WindowStaysOnTopHint` or Win32 interop if needed

#### FileDialogService

Functions:
- browse for folder
- save export file
- open import file

Implementation:
- `QFileDialog`

## 9. Recommended UI/QML Changes

### 9.1 Replace Main.qml with Shell Layout

New root must satisfy `UI.md`:
- sidebar width `240`
- main workspace header height `64`
- search field width `320`
- card grid below header

Actions:
- create `Sidebar.qml`
- create `HeaderBar.qml`
- move group list out of horizontal strip
- add setup button
- add pin toggle
- add view filter list

### 9.2 Replace Card Tile with Unified Tile

New tile requirements:
- base geometry `250 x 146`
- shared top accent bar
- shared drag handle
- per-type body rendering
- footer left button:
  - snippet -> `Copy`
  - path -> `Open`
- click surface:
  - snippet -> copy
  - path -> open folder

Recommendation:
- `UnifiedCardTile.qml`
- embed `SnippetCardTileBody.qml` / `PathCardTileBody.qml`

### 9.3 Replace CardEditorDialog with UnifiedCardEditorDialog

Required fields:
- title `Add Card` / `Edit Card`
- type segment `Snippet Card` / `Path Card`
- alias field
- group flow picker
- content region:
  - snippet -> multiline text area
  - path -> line edit + `Browse...`
- color picker row
- cancel/save

Required logic:
- `Enter` saves
- `Escape` cancels
- type-aware validation
- browse returns folder path

### 9.4 Add SetupDialog

Required sections:
- Data Management:
  - Export
  - Import
- Window Behavior:
  - Close to tray
  - Minimize to tray
- Appearance:
  - Theme: System Default / Dark / Light

Optional additional section:
- Snippet behavior:
  - paste mode
  - restore clipboard

### 9.5 Keep and Adapt GroupManagerDialog

Changes:
- open from sidebar `+ New Group`
- fallback group rename behavior should align with spec naming
- if spec requires `General`, default group id/name should be reviewed globally

### 9.6 Toast Upgrade

Current toast only reports snippet action results.

Required support:
- snippet copied
- snippet pasted
- path opened
- delete undo for snippet/path/group
- manual dismiss

Toast state should include:
- title
- subtitle
- undo callback token/type
- timeout

## 10. Functional Changes Required

### 10.1 Search / Filter

Current:
- search filters snippet `title` and `text`, plus group name

Required:
- search across alias + content/path + group name
- filter by card type
- filter by selected group
- combine all filters

Evaluation order recommendation:
1. type filter
2. group filter
3. search query

### 10.2 Activation Semantics

#### Snippet

- click card surface -> copy
- footer button -> copy
- optional paste mode remains supported
- toast message:
  - copied
  - pasted
  - paste target unavailable fallback

#### Path

- click card surface -> open Explorer
- footer button -> open Explorer
- optional secondary action in future:
  - paste clipboard items to folder
- path validity affects cursor and disabled state

### 10.3 Delete Undo

Current:
- snippet Ctrl+Z only

Required:
- delete action should be reversible

Implementation recommendation:
- on delete, store serialized deleted entity + entity type + original index
- toast `Undo` restores entity to original repository and order

Undo entity types:
- snippet card
- path card
- group

### 10.4 Group Deletion Fallback

Current:
- cards move to `"all"`

Spec:
- cards revert to `General`

Recommendation:
- choose one canonical default group id, e.g. `"general"`
- migration layer maps old `"all"` to `"general"`
- UI label shown as `General`

### 10.5 Window Behavior

Required:
- always-on-top toggle in header
- close-to-tray
- minimize-to-tray
- theme change immediate propagation
- persist window bounds

### 10.6 Data Management

Required:
- export all repositories/settings/window state
- import same schema
- confirm overwrite
- refresh runtime state immediately

## 11. Concrete Existing Files to Replace vs Extend

### Replace / Rewrite Heavily

- [src/app/AppController.cpp](C:/Users/sky20/Documents/Cards/src/app/AppController.cpp)
- [src/app/AppController.h](C:/Users/sky20/Documents/Cards/src/app/AppController.h)
- [src/app/BackendFacade.cpp](C:/Users/sky20/Documents/Cards/src/app/BackendFacade.cpp)
- [src/app/BackendFacade.h](C:/Users/sky20/Documents/Cards/src/app/BackendFacade.h)
- [src/domain/Card.h](C:/Users/sky20/Documents/Cards/src/domain/Card.h)
- [src/domain/Card.cpp](C:/Users/sky20/Documents/Cards/src/domain/Card.cpp)
- [src/domain/AppSettings.h](C:/Users/sky20/Documents/Cards/src/domain/AppSettings.h)
- [src/services/CardRepository.h](C:/Users/sky20/Documents/Cards/src/services/CardRepository.h)
- [src/services/CardRepository.cpp](C:/Users/sky20/Documents/Cards/src/services/CardRepository.cpp)
- [ui/qml/Main.qml](C:/Users/sky20/Documents/Cards/ui/qml/Main.qml)
- [ui/qml/components/CardEditorDialog.qml](C:/Users/sky20/Documents/Cards/ui/qml/components/CardEditorDialog.qml)
- [ui/qml/components/CardTile.qml](C:/Users/sky20/Documents/Cards/ui/qml/components/CardTile.qml)

### Extend / Reuse

- [src/domain/Group.h](C:/Users/sky20/Documents/Cards/src/domain/Group.h)
- [src/domain/Group.cpp](C:/Users/sky20/Documents/Cards/src/domain/Group.cpp)
- [src/services/SettingsService.cpp](C:/Users/sky20/Documents/Cards/src/services/SettingsService.cpp)
- [src/services/ClipboardService.cpp](C:/Users/sky20/Documents/Cards/src/services/ClipboardService.cpp)
- [src/services/ForegroundWindowService.cpp](C:/Users/sky20/Documents/Cards/src/services/ForegroundWindowService.cpp)
- [src/services/InputSimulationService.cpp](C:/Users/sky20/Documents/Cards/src/services/InputSimulationService.cpp)
- [ui/qml/AppTheme.qml](C:/Users/sky20/Documents/Cards/ui/qml/AppTheme.qml)
- [ui/qml/components/GroupManagerDialog.qml](C:/Users/sky20/Documents/Cards/ui/qml/components/GroupManagerDialog.qml)
- [ui/qml/components/ColorPickerRow.qml](C:/Users/sky20/Documents/Cards/ui/qml/components/ColorPickerRow.qml)
- [ui/qml/components/ModeSegment.qml](C:/Users/sky20/Documents/Cards/ui/qml/components/ModeSegment.qml)
- [ui/qml/components/ToneButton.qml](C:/Users/sky20/Documents/Cards/ui/qml/components/ToneButton.qml)
- [ui/qml/components/UndoToast.qml](C:/Users/sky20/Documents/Cards/ui/qml/components/UndoToast.qml)

### Add New C++ Files

- `src/domain/shared/CardType.h`
- `src/domain/snippets/SnippetCard.h/.cpp`
- `src/domain/paths/PathCard.h/.cpp`
- `src/domain/view/CardListItem.h/.cpp`
- `src/domain/shared/WindowState.h`
- `src/services/storage/SnippetCardRepository.h/.cpp`
- `src/services/storage/PathCardRepository.h/.cpp`
- `src/services/storage/GroupRepository.h/.cpp`
- `src/services/storage/ImportExportService.h/.cpp`
- `src/services/storage/LegacyNexusPathImportService.h/.cpp`
- `src/services/system/FileClipboardService.h/.cpp`
- `src/services/system/ExplorerService.h/.cpp`
- `src/services/system/ShellFileOperationService.h/.cpp`
- `src/services/system/PathValidatorService.h/.cpp`
- `src/services/system/TrayService.h/.cpp`
- `src/services/system/TopmostWindowService.h/.cpp`
- `src/services/ui/FileDialogService.h/.cpp`
- `src/app/shell/ShellController.h/.cpp`
- `src/app/shell/ShellFacade.h/.cpp`
- `src/app/snippets/SnippetCardsController.h/.cpp`
- `src/app/paths/PathCardsController.h/.cpp`

### Add New QML Files

- `ui/qml/shell/MainWindow.qml`
- `ui/qml/shell/Sidebar.qml`
- `ui/qml/shell/HeaderBar.qml`
- `ui/qml/shell/SetupDialog.qml`
- `ui/qml/cards/UnifiedCardTile.qml`
- `ui/qml/cards/SnippetCardTileBody.qml`
- `ui/qml/cards/PathCardTileBody.qml`
- `ui/qml/cards/UnifiedCardEditorDialog.qml`

## 12. Migration Strategy Recommendation

### Phase 1

- introduce new domain types and repositories
- preserve existing snippet behavior
- no UI merge yet

### Phase 2

- introduce shell facade
- migrate existing snippet UI onto new shell
- add sidebar/view filters/setup dialog scaffolding

### Phase 3

- add path-card domain/services/controller
- add unified card editor
- add unified card tile rendering

### Phase 4

- add import/export
- add tray behavior
- add delete undo
- align default group naming / migration

### Phase 5

- optional legacy NexusPath import
- final test expansion and packaging updates

## 13. Non-Negotiable Design Decisions

- Do not keep one raw `Card` struct with optional `text` and `path` fields as the only domain model.
- Do not try to patch current `Main.qml` into the spec; replace the layout shell.
- Do not port Tkinter UI code. Port only behavior.
- Do not keep `darkMode` as the only appearance state. Use `themeMode`.
- Do not treat path-card open/copy/paste as variants of snippet paste logic.
- Do not leave delete undo unimplemented if aiming to satisfy `UX.md`.

## 14. Minimal Acceptance Criteria for New C++ Architecture

- app launches with sidebar + header + grid shell matching `UI.md`
- sidebar filters: `All Items`, `Snippet Cards`, `Path Cards`
- groups filter works across both card types
- unified editor can create/edit both card types
- snippet card copies content on click
- path card opens Explorer on click
- setup dialog supports theme/tray/import/export
- always-on-top toggle works from header
- delete undo works for cards
- all behavior implemented in C++/Qt only
