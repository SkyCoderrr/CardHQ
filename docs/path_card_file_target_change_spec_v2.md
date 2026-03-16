# PathCard Filesystem Target + Shell Icon Spec v2

## Scope
- Existing product: `Path` cards are filesystem destinations opened in Explorer.
- New product semantic: `Path` cards are generic filesystem target cards.
- Activation:
  - target is directory -> open in Explorer
  - target is file -> invoke standard Windows shell-open
  - target invalid/missing/inaccessible at activation time -> no launch, failure toast
- Visual identity:
  - target is directory -> folder icon
  - target is file -> actual Windows shell icon for that file target
  - target missing/inaccessible -> broken target fallback icon
  - unresolved async state -> temporary generic/folder fallback until probe returns
- Allowed target types: all
- Confirmation: none
- Security guardrails: none beyond validation/access failure

## Architectural Decision
- Do not add new card type.
- Keep `CardType = snippet | path` unchanged.
- Keep `OrderScope = all | snippet | path` unchanged.
- Keep `PathCardRepository` as the same repository family.
- Extend existing path vertical slice already present in current architecture:
  - domain: `PathCard`
  - application: `PathCardsController`, `PathActivationService`
  - infrastructure: `ExplorerService`, `NativeFileDialogService`, `PathValidatorService`, `PathAccessibilityCache`, `PathCardRepository`
  - presentation: `CardCatalogStore`, `ShellController`, `ShellFacade`, `CatalogReadModelBuilder`, `VisibleItemsModel`, `CardListItem`, `EditorDraft`, `CardTile.qml`, `AddEditCardDialog.qml`
- Add two new infrastructure services:
  - `ShellOpenService` for file activation
  - `ShellIconService` for shell icon extraction
- Use async target probe + icon resolution pipeline; do not do shell icon extraction synchronously in QML.

## Non-Goals
- No `OpenFileCard` type.
- No new ordering/filtering scope for file-target path cards.
- No launch arguments.
- No working directory option.
- No run-as-admin option.
- No shell verb picker.
- No extension blacklist.
- No prompt before launch.
- No grid layout redesign.
- No drag/drop behavior change.
- No snippet-card behavior change.
- No schema expansion unless repository or import/export currently encode folder-only assumptions.

## Semantic Redefinition
- Old semantic: `PathCard = folder destination`
- New semantic: `PathCard = filesystem target`
- Stored type identity remains `path`.
- Search/filter/order behavior remains identical; file-target path cards stay inside path family.
- Import/export payload shape should remain stable unless absolutely required.

## Current Architecture Constraints
- Current app is explicit `domain / application / infrastructure / presentation` layered architecture.
- Existing path flow already covers controller, activation, validator, repository, async accessibility updates, read-model projection, tile rendering, and add/edit UI.
- Current docs identify:
  - `PathCard.h/.cpp`
  - `PathCardsController.h/.cpp`
  - `PathActivationService.h/.cpp`
  - `PathCardRepository.h/.cpp`
  - `ExplorerService.h/.cpp`
  - `NativeFileDialogService.h/.cpp`
  - `PathValidatorService.h/.cpp`
  - `PathAccessibilityCache.h/.cpp`
  - `CatalogReadModelBuilder.h/.cpp`
  - `VisibleItemsModel.h/.cpp`
  - `CardListItem.h`
  - `EditorDraft.h`
  - `CardTile.qml`
  - `AddEditCardDialog.qml`
- `VisibleItemsModel` already supports incremental row updates and targeted async path accessibility updates; reuse this mechanism for kind/icon updates.

## Resulting Target Behavior Matrix
| Runtime target state | Validation save-time | Tile icon | Tile state | Click behavior |
|---|---:|---|---|---|
| existing directory | pass | folder icon | normal | `ExplorerService.openFolder()` |
| existing file | pass | shell icon from target | normal | `ShellOpenService.open()` |
| missing target | fail on save; can exist in old imported/stale data | broken icon | warning/disabled-looking | no launch, failure toast |
| inaccessible target | fail on save if detected; may appear later due to environment change | broken icon | warning/disabled-looking | no launch, failure toast |
| invalid path syntax | fail | broken/generic icon only if legacy data loaded | invalid | no launch |
| unresolved async state on visible item | n/a | temporary fallback | loading-neutral | normal click path re-checks before launch |

## Final Structure

### Domain
```text
src/domain/paths/
  PathCard.h/.cpp

src/domain/shared/
  CardType.h                     // unchanged
  OrderScope.h                   // unchanged
  CardRef.h                      // unchanged
  ValidationResult.h             // reused
```

### Application
```text
src/application/
  AppBootstrap.h/.cpp            // wiring update
  CardCatalogStore.h/.cpp        // path edit/activate update

src/application/paths/
  PathCardsController.h/.cpp     // validation + create/edit rules update
  PathActivationService.h/.cpp   // directory/file dispatch update
```

### Infrastructure
```text
src/infrastructure/storage/
  PathCardRepository.h/.cpp      // semantics update; likely no schema change
  ImportExportService.h/.cpp     // semantics update
  SqliteStorage.h/.cpp           // only if migration needed; default no schema change

src/infrastructure/system/
  ExplorerService.h/.cpp         // unchanged responsibility: directories only
  NativeFileDialogService.h/.cpp // add file picker
  PathValidatorService.h/.cpp    // validate + normalize + classify
  PathAccessibilityCache.h/.cpp  // async probe now returns kind/access/icon metadata
  ShellOpenService.h/.cpp        // new, file shell-open
  ShellIconService.h/.cpp        // new, shell icon extraction/cache adapter
```

### Presentation
```text
src/presentation/
  ShellController.h/.cpp         // toast + async update handling
  ShellFacade.h/.cpp             // browse-file invokable + model exposure
  CatalogReadModelBuilder.h/.cpp // map path kind/icon state into item data
  VisibleItemsModel.h/.cpp       // new roles for kind/icon/status
  FacadeStateObjects.h/.cpp      // only if draft QObject wrappers need new fields

src/presentation/view/
  CardListItem.h                 // add path kind/icon/status fields
  EditorDraft.h                  // add path browse mode / validation fields if needed

ui/qml/cards/
  CardTile.qml                   // render folder vs shell icon vs broken icon
  AddEditCardDialog.qml          // browse file + browse folder affordances
```

### Tests
```text
tests/current/
  tst_SqliteStorage.cpp
  tst_CatalogReadModelBuilder.cpp
  + path activation/validator/icon service tests (new or existing test file)
```

## Data Model
- Persisted entity remains `PathCard`.
- Persisted fields should remain:
  - `id`
  - `groupId`
  - `title`
  - `targetPath`
  - any current timestamps already present
- Do not persist icon binary payload.
- Do not persist icon path-kind as authoritative state.
- Runtime-derived state only:
  - `TargetKind`
  - accessibility flags
  - icon cache key/provider key
- Optional persisted field `preferredPickerMode` is not recommended.

## Runtime Types

### `TargetKind`
```cpp
enum class TargetKind {
    Invalid,
    Missing,
    Inaccessible,
    Directory,
    File
};
```

### `PathValidationErrorCode`
```cpp
enum class PathValidationErrorCode {
    None,
    Empty,
    Malformed,
    Missing,
    Inaccessible,
    UnsupportedType
};
```
`UnsupportedType` should not normally occur if files + directories are both accepted.

### `PathValidationResult`
```cpp
struct PathValidationResult {
    bool isValid;
    QString normalizedPath;
    TargetKind kind;
    PathValidationErrorCode code;
    QString message;
};
```

### `PathProbeResult`
```cpp
struct PathProbeResult {
    QString normalizedPath;
    TargetKind kind;
    bool exists;
    bool accessible;
    bool iconAvailable;
    QString iconKey;
    qint64 generation;
};
```

### `OpenResult`
```cpp
struct OpenResult {
    bool success;
    QString message;
    int nativeErrorCode;
};
```

### `ShellIconResult`
```cpp
struct ShellIconResult {
    bool success;
    QString iconKey;
    QSize logicalSize;
    bool isDefaultFallback;
};
```

## Save-Time Validation Rules
- Input sources:
  - manual text entry
  - file picker
  - folder picker
- Validation pass rules:
  - non-empty
  - syntactically valid after normalization
  - target exists at save time
  - target is either filesystem file or directory
- Validation reject rules:
  - empty
  - malformed
  - target missing
  - target inaccessible at save time
- No reject by extension.
- No reject by executability.
- No reject by shell risk.
- Normalization:
  - trim surrounding whitespace
  - normalize separators to platform-conventional string
  - preserve user-meaningful absolute path
  - do not over-canonicalize if canonicalization destroys inaccessible-but-legit targets

## Activation Rules
1. receive `PathCard`
2. resolve current target state
3. if `Directory` -> `ExplorerService.openFolder(targetPath)`
4. if `File` -> `ShellOpenService.open(targetPath)`
5. else -> failure result, no launch
6. caller shows toast/log on failure only
- No prompt.
- No safety interstitial.
- No alternate shell verb.

## Icon Rules
- Directory target icon source: current folder icon/folder asset or optional shell folder icon; default keep current folder icon.
- File target icon source: resolved Windows shell icon for file target.
- `.exe`: use executable embedded icon via shell lookup.
- `.lnk`: use shell-resolved shortcut icon.
- associated file types (`.txt`, `.docx`, `.pdf`, etc.): use shell association icon.
- unknown extension: generic file icon from shell.
- missing/inaccessible target: fallback broken/invalid icon, not stale cached prior target icon unless cache policy explicitly permits while stale.
- Icon extraction must be asynchronous relative to tile rendering.
- UI fallback sequence:
  1. initial visible load -> generic path/folder placeholder
  2. async probe returns directory -> folder icon
  3. async probe returns file + icon success -> shell icon
  4. async probe returns missing/inaccessible -> broken icon

## Component Behavior Deltas

### `src/domain/paths/PathCard.h/.cpp`
- Keep entity type.
- Internal comments/docs rename from folder semantics to target semantics.
- Serialization shape unchanged if current storage already stores only path string.
- No subtype split.

### `src/application/paths/PathCardsController.h/.cpp`
- Accept both files and directories.
- Delegate normalization/classification to validator.
- Save/update path cards with generic target terminology.
- Validation messages stop implying folder-only.
- No behavior change for delete/restore/reload.

### `src/application/paths/PathActivationService.h/.cpp`
- Add dependency on `ShellOpenService`.
- Activation dispatch:
  - `Directory` -> explorer open
  - `File` -> shell-open
  - else -> failure
- Must return explicit structured result if not already.
- Should not know QML/icon details.

### `src/application/CardCatalogStore.h/.cpp`
- Still one path-card editor flow.
- Supports browse-file and browse-folder commands.
- Save path card using generic target validation.
- Card click still activates through same path-card code path.
- No order/filter change.

### `src/application/AppBootstrap.h/.cpp`
- Instantiate `ShellOpenService`.
- Instantiate `ShellIconService`.
- Inject services into path application/presentation components.
- If `PathAccessibilityCache` now depends on icon service, wire it there.

### `src/infrastructure/system/ExplorerService.h/.cpp`
- Responsibility unchanged: directories only.
- Should not be overloaded to launch files.

### `src/infrastructure/system/ShellOpenService.h/.cpp`
- New service.
- Single responsibility: standard Windows shell-open for file targets.
- Recommended API:
```cpp
class ShellOpenService {
public:
    OpenResult open(const QString& targetPath) const;
};
```
- Must preserve default OS file association behavior.
- Must not prompt.
- Must not implement extension policy.

### `src/infrastructure/system/ShellIconService.h/.cpp`
- New service.
- Single responsibility: resolve shell icon for file target and publish a cacheable key/payload.
- Responsibilities:
  - query Windows shell icon for file path
  - convert native icon to Qt-friendly payload (`QIcon`, `QPixmap`, or provider-managed image)
  - generate cache key stable enough for model use
  - optionally maintain in-memory cache keyed by normalized path + size + last modified metadata if desired
- Recommended API:
```cpp
class ShellIconService {
public:
    ShellIconResult resolveFileIcon(const QString& targetPath, const QSize& logicalSize);
    QIcon iconForKey(const QString& iconKey) const;
};
```
- Do not expose native handles into QML.
- Do not extract icons in QML.
- Cache invalidation can be simple v1: per-process memory cache, no persistence.

### `src/infrastructure/system/NativeFileDialogService.h/.cpp`
- Add existing-file picker.
- Keep folder picker.
- Recommended API:
```cpp
QString pickExistingFile(...);
QString pickExistingFolder(...);
```
- Optional unified API:
```cpp
enum class TargetPickerMode { File, Folder };
QString pickFilesystemTarget(TargetPickerMode mode, ...);
```

### `src/infrastructure/system/PathValidatorService.h/.cpp`
- Validate + normalize + classify both files and directories.
- Return `PathValidationResult` with `TargetKind`.
- No extension guardrails.
- No executable restrictions.

### `src/infrastructure/system/PathAccessibilityCache.h/.cpp`
- Expand from accessibility-only to richer async probe cache.
- Probe result should include:
  - normalized path
  - exists
  - accessible
  - target kind
  - icon availability/key for file targets
- For directories, icon key optional and usually unnecessary.
- For file targets, call `ShellIconService` asynchronously.
- Must retain incremental targeted-update design.
- Must debounce/avoid redundant repeated icon extraction for same visible target.
- Suggested internal caches:
  - path -> last `PathProbeResult`
  - iconKey -> in-memory icon payload if service does not already own it

### `src/infrastructure/storage/PathCardRepository.h/.cpp`
- Likely no schema change.
- Update semantics/comments/tests from folder-only to target.
- If existing import/export or migration code mentions folder-only, update wording.

### `src/infrastructure/storage/ImportExportService.h/.cpp`
- Serialized `path` entries now semantically support files and directories.
- Preferred JSON shape unchanged.
- Backward-compatible with old folder-only exports.

### `src/presentation/view/CardListItem.h`
- Add fields:
```cpp
TargetKind pathTargetKind;
bool pathAccessible;
bool brokenTarget;
QString pathStatusText;
QString iconKey;
bool useShellIcon;
```
- For non-path cards, existing icon/title/body semantics unchanged.

### `src/presentation/CatalogReadModelBuilder.h/.cpp`
- Consume richer path probe state.
- Map to tile-facing item fields:
  - `pathTargetKind`
  - `pathAccessible`
  - `brokenTarget`
  - `iconKey`
  - `useShellIcon`
- Rules:
  - directory -> `useShellIcon = false`, folder icon route
  - file + icon success -> `useShellIcon = true`, icon key set
  - file + icon failure -> `useShellIcon = false`, generic file fallback
  - missing/inaccessible -> broken fallback state
- Must not change sorting/filtering semantics.

### `src/presentation/VisibleItemsModel.h/.cpp`
- Existing incremental row updates remain.
- Add roles for icon/kind/status, e.g.:
  - `PathTargetKindRole`
  - `PathAccessibleRole`
  - `BrokenTargetRole`
  - `IconKeyRole`
  - `UseShellIconRole`
  - optional `PathStatusTextRole`
- Async updates should refresh only affected rows when probe/icon resolution completes.

### `src/presentation/view/EditorDraft.h`
- Continue using single path-card draft.
- Suggested fields:
  - `QString targetPath`
  - `QString validationMessage`
  - optional transient `TargetPickerMode lastPickerMode`
  - optional transient `TargetKind resolvedKind`
- No new top-level card-type enum.

### `src/presentation/ShellController.h/.cpp`
- Handle async path/icon update events from cache/service.
- Apply targeted model row refreshes.
- Show failure toast on activation failure.
- Expose browse-file flow if currently only browse-folder exists.

### `src/presentation/ShellFacade.h/.cpp`
- Expose browse-file invokable if needed.
- Expose any icon-provider hookup if QML requires resolver access.
- Keep card-click activation API unchanged.

### `ui/qml/cards/AddEditCardDialog.qml`
- Path card editor controls:
  - target text field
  - `Browse File` button
  - `Browse Folder` button
- Use generic copy `Target` instead of folder-only wording.
- Validation messages use target terminology.
- No extra file-options controls.

### `ui/qml/cards/CardTile.qml`
- Render logic for path cards:
  - if `pathTargetKind == Directory` -> folder icon
  - if `pathTargetKind == File && useShellIcon && iconKey != ''` -> render shell icon by key/provider
  - if `pathTargetKind == File && !useShellIcon` -> generic file fallback icon
  - if `brokenTarget == true` -> broken icon/warning styling
- Keep layout unchanged.
- Keep click action unchanged.
- Icon rendering should not synchronously compute shell icon.

## UI/UX Delta
- Maintain current shell layout, grid, sidebar, header, drag/drop, dialogs, counts.
- Path card visual delta only:
  - directories keep folder identity
  - files look like actual file/app targets due to shell icon
  - broken targets visibly broken
- Add/edit dialog delta only:
  - two browse affordances: file/folder
  - generic `Target` label
- No change to add-card taxonomy: still `Snippet` and `Path`.
- No confirmation dialog before launching executables/scripts.

## Recommended UI Copy
- field label: `Target`
- buttons:
  - `Browse File`
  - `Browse Folder`
- validation:
  - `Target is required`
  - `Target path is invalid`
  - `Target does not exist`
  - `Target is not accessible`
- activation failure toast:
  - `Unable to open target`
- optional tooltip:
  - directory -> `Open folder`
  - file -> `Open file`

## Detailed File-Level Change Set

### Modify
- `src/domain/paths/PathCard.h`
- `src/domain/paths/PathCard.cpp`
- `src/application/AppBootstrap.h`
- `src/application/AppBootstrap.cpp`
- `src/application/CardCatalogStore.h`
- `src/application/CardCatalogStore.cpp`
- `src/application/paths/PathCardsController.h`
- `src/application/paths/PathCardsController.cpp`
- `src/application/paths/PathActivationService.h`
- `src/application/paths/PathActivationService.cpp`
- `src/infrastructure/system/NativeFileDialogService.h`
- `src/infrastructure/system/NativeFileDialogService.cpp`
- `src/infrastructure/system/PathValidatorService.h`
- `src/infrastructure/system/PathValidatorService.cpp`
- `src/infrastructure/system/PathAccessibilityCache.h`
- `src/infrastructure/system/PathAccessibilityCache.cpp`
- `src/infrastructure/storage/PathCardRepository.h`
- `src/infrastructure/storage/PathCardRepository.cpp`
- `src/infrastructure/storage/ImportExportService.h`
- `src/infrastructure/storage/ImportExportService.cpp`
- `src/presentation/ShellController.h`
- `src/presentation/ShellController.cpp`
- `src/presentation/ShellFacade.h`
- `src/presentation/ShellFacade.cpp`
- `src/presentation/CatalogReadModelBuilder.h`
- `src/presentation/CatalogReadModelBuilder.cpp`
- `src/presentation/VisibleItemsModel.h`
- `src/presentation/VisibleItemsModel.cpp`
- `src/presentation/view/CardListItem.h`
- `src/presentation/view/EditorDraft.h`
- `src/presentation/FacadeStateObjects.h`
- `src/presentation/FacadeStateObjects.cpp` (if QObject wrappers mirror new fields)
- `ui/qml/cards/CardTile.qml`
- `ui/qml/cards/AddEditCardDialog.qml`
- `tests/current/tst_SqliteStorage.cpp`
- `tests/current/tst_CatalogReadModelBuilder.cpp`

### Add
- `src/infrastructure/system/ShellOpenService.h`
- `src/infrastructure/system/ShellOpenService.cpp`
- `src/infrastructure/system/ShellIconService.h`
- `src/infrastructure/system/ShellIconService.cpp`
- `tests/current/tst_PathTargetServices.cpp` or equivalent new test file if preferred

### Keep Unchanged by Intention
- `src/domain/shared/CardType.h`
- `src/domain/shared/OrderScope.h`
- `src/application/CardOrderingController.h/.cpp`
- `src/infrastructure/system/ExplorerService.h/.cpp` responsibility split
- `ui/qml/shell/MainWindow.qml`
- `ui/qml/shell/CardGridDragController.qml`
- `ui/qml/shell/Sidebar.qml`
- `ui/qml/shell/HeaderBar.qml`
- `ui/qml/shell/SetupDialog.qml`

## Async Data Flow
1. path cards loaded from repository
2. `CatalogReadModelBuilder` builds initial items with fallback icon state
3. `VisibleItemsModel` displays visible rows
4. visible-path update mechanism requests `PathAccessibilityCache` probe for visible rows
5. `PathAccessibilityCache` probes filesystem state
6. if file target -> `ShellIconService.resolveFileIcon()`
7. probe returns `TargetKind`, accessibility flags, `iconKey`
8. `ShellController` applies targeted model update
9. `VisibleItemsModel` emits row-changed for affected item only
10. `CardTile.qml` rerenders icon/state from roles

## Performance Constraints
- Never shell-extract icons on QML render path.
- Never block grid population waiting for icon extraction.
- Cache icon results in-process.
- Avoid repeated icon extraction on every visibility change for same target.
- Visible-row targeted probing remains preferred strategy.
- Accept temporary fallback icon before async icon arrives.

## Failure Handling
- Validation failure: block save, show inline message.
- Activation failure: do not launch, show toast.
- Shell icon extraction failure: still allow activation; show generic file icon fallback.
- Probe failure: mark item broken/unavailable if target cannot be resolved/accessed.
- Old imported data pointing to removed file/folder: item still loads, displays broken state, cannot activate.

## Tests

### `tst_SqliteStorage.cpp`
- round-trip path card with directory target
- round-trip path card with file target
- import/export retains file target path without type conversion

### `tst_CatalogReadModelBuilder.cpp`
- directory target -> folder icon route metadata
- file target -> shell icon route metadata
- file target + icon failure -> generic file fallback metadata
- missing target -> broken target metadata

### New service tests
- `PathValidatorService` accepts existing file
- `PathValidatorService` accepts existing directory
- `PathValidatorService` rejects missing path
- `PathActivationService` routes directory to `ExplorerService`
- `PathActivationService` routes file to `ShellOpenService`
- `PathActivationService` returns failure for missing/inaccessible target
- `ShellIconService` returns icon success for representative known file target
- `PathAccessibilityCache` coalesces repeated requests for same visible target and returns icon metadata

## Acceptance Criteria
- user can create/edit one `Path` card pointing to a folder or file
- user can edit an existing card and convert between `Snippet` and `Path` types without losing card identity/order
- clicking folder target opens Explorer
- clicking file target shell-opens file immediately
- file-target path card displays file shell icon on card
- folder-target path card displays folder icon on card
- broken target displays broken/warning visual state
- no new card type introduced
- no order/filter scope changes introduced
- no UI grid layout regression
- icon extraction does not noticeably block grid rendering

## Post-Spec Implementation Notes
- The shipped editor copy uses `Name` instead of `Alias`.
- The shipped path-card editor exposes both `Browse File` and `Browse Folder`.
- Undo toast visibility is restricted to card deletion toasts.
