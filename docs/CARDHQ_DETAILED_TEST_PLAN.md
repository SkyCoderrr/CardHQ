# CardHQ Detailed Test Plan

## Purpose

This plan covers the current CardHQ implementation across:

- QML UI components
- presentation/controller flows
- application-layer use cases
- infrastructure and persistence
- Windows/native integrations
- import/export and migration
- startup, shutdown, and recovery behavior

The plan is intentionally split into:

- automated backend tests with `QtTest`
- automated QML/UI structure tests with `qmltestrunner` / `Qt Quick Test`
- manual desktop tests for native OS interactions that are difficult to automate reliably in the current app

## Current Test Toolchain

- Backend unit/integration tests: `QtTest`
- QML/UI smoke and component tests: `qmltestrunner` / `Qt Quick Test`
- Build/test orchestration: `cmake`, `ctest`, `ninja`
- Existing backend target: `CardHQBackendTests`
- Current UI smoke directory: `tests/ui/qml`

## Test Environments

### Primary

- Windows 10/11
- Qt 6.5+ runtime and build tools
- MinGW 64-bit toolchain
- SQLite-enabled build

### Secondary

- clean user profile with no existing data
- profile with migrated legacy JSON data
- profile with large datasets
- profile with inaccessible or missing path targets
- profile with tray enabled and disabled

## Test Data Sets

Prepare the following reusable datasets:

- Empty state
- One snippet card in default group
- One path card in default group
- Mixed dataset with 25-100 cards across 5-10 groups
- Group names with spaces, punctuation, duplicate-like names, and a custom group named `General`
- Snippets with multiline content, long content, Unicode, and empty/invalid values
- Paths that are:
  - valid local folders
  - valid network paths
  - missing
  - inaccessible
  - very long
- Backup snapshots for:
  - valid export/import round-trip
  - malformed JSON
  - missing fields
  - old legacy JSON migration inputs

## Test Strategy By Layer

## 1. UI Shell And Navigation

### `ui/qml/shell/MainWindow.qml`

Test objectives:

- startup window renders without QML errors
- sidebar width remains fixed at 240px
- main content expands during resize
- grid layout wraps and scrolls correctly
- footer count text stays in sync with visible and total counts
- dialogs mount without overlap or z-order issues

Test cases:

- launch with empty data
- launch with populated data
- resize from minimum width to large desktop width
- maximize, restore, and move window
- verify geometry persistence after restart

Automation:

- QML smoke tests for structure and bindings
- manual verification for actual resize feel and desktop window behavior

### `ui/qml/shell/Sidebar.qml`

Test objectives:

- active view state highlights correctly
- group selection updates immediately
- default group displays as `All`
- group list scrolls with large group counts

Test cases:

- switch among `all`, `snippet`, `path`
- select custom groups
- verify selected styling and count updates
- verify default/custom group masking behavior

### `ui/qml/shell/HeaderBar.qml`

Test objectives:

- search updates live without debounce regressions
- pin button reflects `alwaysOnTop`
- add-card button opens create dialog
- settings button opens setup dialog

Test cases:

- search by alias
- search by group name
- search by snippet/path content
- toggle topmost repeatedly
- verify header remains stable during narrow width layouts

## 2. Card Grid And Card Tile

### `ui/qml/cards/CardTile.qml`

Test objectives:

- card size, icon, accent bar, alias, and optional group chip render correctly
- hover and press scaling follow spec
- tooltip delay and content are correct
- main click activates the proper action for snippet/path cards
- drag handle starts drag only from the handle area
- edit and delete buttons invoke correct actions

Test cases:

- snippet card render
- path card render
- custom accent color render
- default-group card hides tag
- custom group named `General` is masked correctly
- long alias truncation
- long content tooltip
- drag visual feedback and reorder persistence

Automation:

- QML interaction tests for bindings, states, and signal emission
- manual verification for hover timing, drag feel, and native Explorer launch

### `ui/qml/shell/CardGridDragController.qml`

Test objectives:

- drag insertion math is correct across grid rows
- preview offsets animate correctly
- reorder command sends correct moving card, scope, anchor, and placement

Test cases:

- reorder within `all`
- reorder within `snippet`
- reorder within `path`
- drag first to last
- drag last to first
- drag across row boundaries

## 3. Dialogs

### `ui/qml/cards/AddEditCardDialog.qml`

Test objectives:

- create and edit modes populate correctly
- segment switch animates and swaps input widgets
- group pill selection persists in draft state
- scroll behavior works when group list exceeds 110px
- validation blocks save for invalid drafts
- browse button updates path input
- selected accent color persists and saves

Test cases:

- create snippet
- create path
- edit snippet
- edit path
- empty alias validation
- empty snippet validation
- invalid path validation
- browse file populate flow
- browse folder populate flow
- edit path and convert to snippet
- edit snippet and convert to path
- save closes dialog only on success

### `ui/qml/groups/GroupManagerDialog.qml`

Test objectives:

- create, rename, delete, and reorder work
- inline rename state renders correctly
- default group actions are hidden
- deleted groups reassign cards to default group
- group reorder persists

Test cases:

- add group with Enter
- add group with button
- rename valid group
- cancel rename
- delete custom group with cards attached
- verify default group is protected
- reorder multiple groups

### `ui/qml/shell/SetupDialog.qml`

Test objectives:

- settings draft loads from current settings
- export/import buttons invoke native dialogs
- theme switching behavior matches spec
- window-behavior toggles save and reload correctly

Test cases:

- switch theme between light, dark, system
- save settings and restart
- cancel settings and verify no persistence
- export valid snapshot
- import valid snapshot
- import malformed snapshot
- toggle close-to-tray and minimize-to-tray

## 4. Common Components

### `ui/qml/common/UndoToast.qml`

Test objectives:

- toast anchors bottom-right reliably
- close button does not shift between undoable and non-undoable toasts
- undo button appears only when undo is available
- auto-dismiss timing matches specification

Test cases:

- success toast
- error toast
- delete toast with undo
- undo action restores exact prior state
- auto-dismiss timeout

### `ui/qml/components/StyledButton.qml`

Test objectives:

- primary, secondary, danger, and checked states render correctly
- hover, press, and disabled visual states work
- checked-state fill/border matches design intent

### `ui/qml/components/StyledTextField.qml`

Test objectives:

- placeholder, text editing, focus border, and accepted signal work

### `ui/qml/components/StyledTextArea.qml`

Test objectives:

- multiline editing, placeholder, and text change propagation work

### `ui/qml/AppTheme.qml`

Test objectives:

- effective palette changes for light/dark/system
- dependent controls react immediately when theme changes
- system mode follows OS color scheme rather than a hardcoded palette

## 5. Presentation Layer

### `src/presentation/ShellFacade.*`

Test objectives:

- facade properties mirror controller state accurately
- invokables forward the correct parameters
- property change signals fire only when needed

Test cases:

- navigation properties
- settings properties
- dialog state properties
- toast properties
- undo properties
- model object exposure

### `src/presentation/ShellController.*`

Test objectives:

- central coordination of dialogs, navigation, toasts, undo, import/export, and rebuilds
- read models refresh after every state-changing action
- error and toast state are consistent with result objects
- close/minimize/tray/topmost hooks are correctly delegated

Test cases:

- initialize load sequence
- filter changes rebuild visible items
- successful save closes dialog and rebuilds models
- failed save leaves dialog open
- delete card/group creates undo action
- undo restores entity and ordering
- import resets undo and refreshes all models
- toast dismiss path

### `src/presentation/CatalogReadModelBuilder.*`

Test objectives:

- visible card list filtering by view, group, and search query
- group counts are correct
- path accessibility flags and warning codes are correct
- file-target icon metadata is correct
- ordering is preserved from ordering controller input

### `src/presentation/VisibleItemsModel.*`

Test objectives:

- full replace and incremental updates behave correctly
- path accessibility updates touch only affected rows
- model roles expose all expected card data

### `src/presentation/GroupsModel.*`

Test objectives:

- rows update correctly after create/rename/delete/reorder
- counts and selected-state bindings stay correct

### `src/presentation/FacadeStateObjects.*`

Test objectives:

- editor draft, settings draft, and group manager state mirror source structs/maps exactly

## 6. Application Layer

### `src/application/CardCatalogStore.*`

Test objectives:

- create/edit/delete/restore/reorder for snippet and path cards
- type conversion during edit preserves card identity and ordering
- draft validation and save-state gating
- browse-for-file/folder integration into draft
- activation feedback and toast content
- imported replacement state handling

Test cases:

- create snippet/path
- update snippet/path
- invalid save
- delete and undo
- reorder in all scopes
- replace all with imported data

### `src/application/CardOrderingController.*`

Test objectives:

- persisted canonical order is maintained across all/snippet/path scopes
- create/delete/restore normalize order correctly
- reorder edge cases do not duplicate or lose references

### `src/application/GroupStore.*`

Test objectives:

- group CRUD and reorder
- default-group protection
- cards reassigned on delete
- manager draft state correctness
- undo payload correctness

### `src/application/SettingsStore.*`

Test objectives:

- load/save settings and draft state
- topmost application
- theme application
- close/minimize intercept flags
- window geometry persistence
- import replacement behavior

### `src/application/snippets/SnippetCardsController.*`

Test objectives:

- snippet CRUD and validation
- restore from undo payload
- repository synchronization

### `src/application/snippets/SnippetActivationService.*`

Test objectives:

- copy mode writes clipboard
- paste mode targets foreground window
- optional clipboard restore behavior
- failure paths produce correct feedback

### `src/application/paths/PathCardsController.*`

Test objectives:

- path CRUD and validation
- normalize and store valid paths
- accept existing file targets as well as directories
- restore from undo payload

### `src/application/paths/PathActivationService.*`

Test objectives:

- open directory targets in Explorer
- shell-open file targets
- copy file/path payloads when required
- handle invalid or inaccessible paths cleanly

## 7. Domain Layer

### Shared/domain objects

Components:

- `AppSettings`
- `WindowState`
- `Group`
- `CardRef`
- `CardOrderState`
- `CardType`
- `OrderScope`
- `InsertPlacement`
- `ThemeMode`
- `ValidationResult`
- `SnippetCard`
- `PathCard`

Test objectives:

- serialization/deserialization
- default values
- enum/string conversion
- comparison/equality assumptions
- validation invariants

## 8. Infrastructure Layer

### Storage

Components:

- `SqliteStorage`
- `SnippetCardRepository`
- `PathCardRepository`
- `GroupRepository`
- `CardOrderRepository`
- `ImportExportService`
- `JsonUtil`
- `LegacyDataMigrationService`
- `StoragePaths`

Test objectives:

- SQLite schema initialization
- round-trip persistence for all entities
- ordering persistence
- import/export snapshot completeness
- malformed snapshot handling
- legacy JSON migration to SQLite
- storage path isolation in test mode

Test cases:

- first-run empty database
- repository save/load round-trip
- delete/update round-trip
- mixed snapshot export/import
- missing optional order state
- legacy snippet/group JSON migration

### Settings Persistence

Components:

- `SettingsService`
- `WindowStateService`
- `WindowStatePersistenceCoordinator`

Test objectives:

- `QSettings` round-trip
- debounced geometry persistence
- restoration after restart

### Native/System Integrations

Components:

- `ClipboardService`
- `FileClipboardService`
- `ForegroundWindowService`
- `InputSimulationService`
- `ExplorerService`
- `NativeFileDialogService`
- `PathValidatorService`
- `PathAccessibilityCache`
- `TopmostWindowService`
- `SystemTrayController`

Test objectives:

- clipboard copy and restore
- file clipboard payload creation
- foreground tracking lifecycle
- keyboard simulation safety
- Explorer open behavior
- native file/folder dialogs return expected values
- path normalization and accessibility status
- topmost toggle on real window handle
- tray availability, hide, restore, right-click menu, and quit flows

Automation split:

- unit tests for pure logic and return values
- manual or harness-based tests for real OS behavior

## 9. End-To-End And Regression Suites

### Smoke

- app launches
- core models load
- one snippet can be created, activated, deleted, and undone
- one folder-target path card can be created and opened
- one file-target path card can be created and opened
- settings save and reload

### Full Functional

- mixed dataset CRUD
- filtering by type, group, and search
- reorder cards and groups
- export, wipe state, import, and verify fidelity
- tray and topmost behavior
- invalid path warnings and recovery
- type conversion edit flow

### Regression Focus

- default group masking
- mixed-type reorder stability
- undo exact-position restore
- search filtering after import
- theme persistence and immediate application
- toast layout and timeout behavior

## 10. Automation Matrix

### Automate With `QtTest`

- repositories
- migration
- import/export
- ordering
- stores
- controller coordination
- read-model builder
- model role data
- enum/string conversions
- validation behavior

### Automate With `qmltestrunner`

- component creation
- property bindings
- visible states
- signal emission
- dialog mode switching
- view/group highlight state
- non-native toast and control behavior

### Keep Manual For Now

- real clipboard restore into external apps
- native Explorer launch
- native file/folder dialogs
- always-on-top at OS level
- system tray intercept behavior
- hover timing and drag feel
- exact visual styling review

## 11. Execution Order

1. Run backend unit/integration suite.
2. Run QML/UI smoke suite.
3. Run focused QML component tests.
4. Run manual desktop checklist for native integrations.
5. Run export/import and migration regression suite.
6. Run large-dataset performance and stability pass.

## 12. Exit Criteria

- all backend automated tests pass
- all QML smoke tests pass
- no blocker or critical regressions in manual native-behavior checklist
- import/export round-trip preserves cards, groups, settings, and order
- no data-loss regressions in delete/undo, group delete reassignment, or import flows

## 13. Recommended Next Automated Tests To Add

- `ShellController` integration tests with fakes for dialogs, tray, and import/export
- `SettingsStore` tests for theme/topmost/tray flags
- `GroupStore` tests for delete reassignment and rename conflicts
- `CardOrderingController` exhaustive reorder matrix tests
- `VisibleItemsModel` role/update tests
- QML tests for `CardTile`, `AddEditCardDialog`, `Sidebar`, `HeaderBar`, and `UndoToast`
