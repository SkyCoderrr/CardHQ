# CardHQ Code Structure and Implementation Plan for Codex

Status: proposed implementation blueprint
Audience: Codex / implementation agent
Scope: internal C++/Qt code structure, service boundaries, persistence, bootstrap, and implementation sequence
Source basis: `CARDHQ_CPP_RESTRUCTURE_SPEC.md`, `UI.md`, `UX.md`, and the previously generated backend interface contract

## 0. Hard target constraints

### 0.1 Platform and toolchain

- Primary OS target: Windows 11 x64
- Windows-specific shell/tray/Explorer behavior is allowed and expected
- Language standard: C++17
- Build system baseline: CMake 3.24
- Qt baseline: Qt 6.5 minimum
- Use `qt_standard_project_setup(REQUIRES 6.5)` compatibility baseline
- Do not require Qt APIs introduced after 6.5 unless the toolchain is upgraded first

### 0.2 Qt modules safe to assume today

Only assume these existing modules are already configured and safe to rely on in the current project:

- `Qt6::Core`
- `Qt6::Gui`
- `Qt6::Qml`
- `Qt6::Quick`
- `Qt6::QuickControls2`
- `Qt6::QuickLayouts`
- `Qt6::Test`

Implication:
- do not make the implementation depend on `Qt6::Widgets` by default
- do not make the implementation depend on `Qt6::QuickDialogs2` by default
- do not assume later Qt 6 minor-only APIs

### 0.3 QML compatibility constraints

- QML runtime is Qt Quick on Qt 6.5+
- Quick Controls style is currently forced to `Basic` in `src/main.cpp`
- All new QML must remain compatible with Basic style unless the style strategy is intentionally changed
- Continue using versionless Qt 6 imports:
  - `import QtQuick`
  - `import QtQuick.Controls`
  - `import QtQuick.Layouts`
- Continue importing the local module as `import CardHQ`
- Do not introduce Qt 5 style pinned imports such as `import QtQuick 2.15`

### 0.4 Coding boundary for other AI

- Prefer declarative state exposed from C++ facade over JS business logic in QML
- Keep reorder animation math and purely visual transforms in QML if UI-local
- Keep validation, persistence, import/export, shell operations, tray behavior, and execution logic in C++

## 1. What this rewrite is

This is a shell-level product rewrite inside the current CardHQ host repository, not a small patch to the old snippet-only application. The current `AppController`, `BackendFacade`, legacy `Card`, and current `Main.qml` are built around a single-card-type app, while the target product requires a unified shell with multiple card types, sidebar filtering, settings/setup flows, import/export, tray logic, and delete undo. 顖€filecite顖倀urn2file0顖?
Required product shape:

- one application shell
- shared groups across snippet cards and path cards
- sidebar views: `All Items`, `Snippet Cards`, `Path Cards`
- unified add/edit dialog with type switch
- setup dialog with data management, appearance, and window behavior
- always-on-top toggle in the header
- path card open action
- snippet copy action
- delete undo
- fully C++/Qt implementation only

Those behaviors and layout constraints are explicit in the design and UX specs. 顖€filecite顖倀urn2file0顖倀urn2file1顖倀urn2file2顖?
## 2. Non-negotiable design decisions

1. Keep separate domain models for `SnippetCard` and `PathCard`. Do not overload one legacy `Card` struct with optional `text` and `path`. 顖€filecite顖倀urn2file0顖?2. Replace the current top-header-plus-group-strip QML layout with the new two-column shell. The root must be sidebar 240px fixed + header 64px + responsive card grid. 顖€filecite顖倀urn2file1顖倀urn2file2顖?3. Expose a single UI-facing facade object, but keep the backend internally split into shell, snippet, and path controllers. 顖€filecite顖倀urn2file0顖?4. Do not expose repositories or raw domain structs directly to QML.
5. Use a unified read model (`CardListItem`) for the grid so QML does not need to understand domain-specific rules.
6. Canonical default group id is `general`; legacy `all`/`All` must migrate to `general`. Group delete fallback goes to `General`. 顖€filecite顖倀urn2file0顖倀urn2file2顖?7. Keep snippet execution and path execution as separate service stacks.
8. Because the currently safe Qt module set does not include Widgets, do not make the default implementation depend on `QSystemTrayIcon` or `QFileDialog`. `QSystemTrayIcon` lives in Qt Widgets, and `QFileDialog` is also part of Qt Widgets. 顖€cite顖倀urn842107search1顖倀urn842107search2顖?9. Since Windows-specific behavior is explicitly allowed, prefer Win32 implementations for tray and native file/folder dialogs unless the project is intentionally upgraded to add `Qt6::Widgets`.
10. Persist order per card type. For v1, reorder only inside type-filtered views (`Snippet Cards`, `Path Cards`). Disable reorder in mixed `All Items` view unless a shared global order layer is added.

## 3. Architecture overview

Target architecture layers:

```text
QML UI
  -> ShellFacade (QObject, UI-facing API only)
    -> ShellController (orchestrator / state owner)
      -> SnippetCardsController
      -> PathCardsController
      -> settings + theme + topmost + tray + dialogs + import/export services
      -> VisibleItemsModel + GroupsModel
        -> repositories + system services + storage services
          -> domain entities / value objects
```

Dependency direction:

- `domain/*`: no dependency on UI, repositories, or controllers
- `services/*`: may depend on domain + Qt/Win32 APIs
- `app/snippets` and `app/paths`: may depend on domain + services
- `app/shell`: may depend on domain + services + feature controllers + list models
- `ShellFacade`: depends on `ShellController`
- QML depends only on `ShellFacade` and QML-local presentation components

Forbidden direct dependencies:

- QML -> repositories
- QML -> Win32 APIs
- `PathCardsController` -> snippet activation stack
- `SnippetCardsController` -> path execution stack
- repositories -> QML-facing view models

## 4. Recommended repository tree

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
      UndoAction.h
      ErrorCodes.h
    snippets/
      SnippetCardsController.h/.cpp
      SnippetActivationService.h/.cpp
    paths/
      PathCardsController.h/.cpp
      PathActivationService.h/.cpp
  domain/
    shared/
      CardType.h
      ThemeMode.h
      Group.h/.cpp
      AppSettings.h/.cpp
      WindowState.h/.cpp
      ValidationResult.h/.cpp
    snippets/
      SnippetCard.h/.cpp
    paths/
      PathCard.h/.cpp
    view/
      CardListItem.h/.cpp
      GroupListItem.h/.cpp
      EditorDraft.h/.cpp
      SettingsDraft.h/.cpp
  models/
    VisibleItemsModel.h/.cpp
    GroupsModel.h/.cpp
  services/
    storage/
      StoragePaths.h/.cpp
      JsonUtil.h/.cpp
      SnippetCardRepository.h/.cpp
      PathCardRepository.h/.cpp
      GroupRepository.h/.cpp
      ImportExportService.h/.cpp
      LegacyDataMigrationService.h/.cpp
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
      NativeFileDialogService.h/.cpp
    ui/
      ThemeService.h/.cpp
  qmlbridge/
    FacadeRegistration.h/.cpp
    EnumRegistration.h/.cpp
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
tests/
  unit/
    shell/
    models/
    snippets/
    paths/
    storage/
    settings/
    system/
```

This matches the restructure spec鈥檚 high-level split while tightening two areas that matter for implementation:

- typed list models get their own `src/models/` directory
- platform-specific tray and file dialogs move under `services/system/` because the current safe Qt module set does not guarantee Widgets-based APIs 顖€filecite顖倀urn2file0顖?
## 5. Core domain types

### 5.1 `CardType`

```cpp
namespace cardhq {
enum class CardType {
    Snippet,
    Path
};
}
```

Serialized strings:
- `snippet`
- `path`

### 5.2 `ThemeMode`

```cpp
namespace cardhq {
enum class ThemeMode {
    System,
    Dark,
    Light
};
}
```

Serialized strings:
- `system`
- `dark`
- `light`

### 5.3 `Group`

```cpp
struct Group {
    QString id;
    QString name;
    int orderIndex = 0;
    bool isDefault = false;

    QJsonObject toJson() const;
    static Group fromJson(const QJsonObject& obj);
};
```

Rules:
- `general` always exists
- `general` cannot be deleted
- UI label for `general` is `General`

### 5.4 `SnippetCard`

```cpp
struct SnippetCard {
    QString id;
    QString alias;
    QString content;
    QString groupId;
    QString accentColor;
    int orderIndex = 0;
    QDateTime createdAt;
    QDateTime updatedAt;
    QDateTime lastUsedAt;

    QJsonObject toJson() const;
    static SnippetCard fromJson(const QJsonObject& obj);
};
```

### 5.5 `PathCard`

```cpp
struct PathCard {
    QString id;
    QString alias;
    QString path;
    QString groupId;
    QString accentColor;
    int orderIndex = 0;
    QDateTime createdAt;
    QDateTime updatedAt;
    QDateTime lastUsedAt;

    QJsonObject toJson() const;
    static PathCard fromJson(const QJsonObject& obj);
};
```

### 5.6 `AppSettings`

```cpp
struct AppSettings {
    ThemeMode themeMode = ThemeMode::System;
    bool alwaysOnTop = false;
    bool closeToTray = false;
    bool minimizeToTray = false;
    bool snippetPasteMode = false;
    bool restoreClipboard = true;
    bool showTooltips = true;

    QJsonObject toJson() const;
    static AppSettings fromJson(const QJsonObject& obj);
};
```

This expands the old settings surface exactly where the restructure spec says the legacy `darkMode`/paste settings are too narrow for CardHQ. 顖€filecite顖倀urn2file0顖?
### 5.7 `WindowState`

```cpp
struct WindowState {
    int width = 1360;
    int height = 860;
    int x = -1;
    int y = -1;
    bool maximized = false;

    QJsonObject toJson() const;
    static WindowState fromJson(const QJsonObject& obj);
};
```

Initial size and minimum size must match the UI spec. 顖€filecite顖倀urn2file1顖?
### 5.8 `ValidationResult`

```cpp
struct ValidationResult {
    bool ok = true;
    QStringList errorCodes;
    QStringList errorMessages;
};
```

Use for editor validation, path validation, import validation, and command-level failures.

## 6. QML read models

Use `QAbstractListModel` subclasses instead of `QVariantList`. Qt鈥檚 model/view docs for `QAbstractListModel` and `QAbstractItemModel` are the right baseline here: implement `rowCount()`, `data()`, and `roleNames()`, and use the proper begin/end notifications for insert/remove/move operations. 顖€cite顖倀urn842107search0顖倀urn856647search0顖?
### 6.1 `CardListItem`

This is the unified grid row shape.

```cpp
struct CardListItem {
    QString id;
    CardType type;
    QString alias;
    QString groupId;
    QString groupName;
    QString accentColor;
    int orderIndex = 0;
    QDateTime createdAt;
    QDateTime updatedAt;
    QDateTime lastUsedAt;
    QString primaryText;
    QString secondaryText;
    bool isAccessible = true;
    bool supportsCopy = false;
    bool supportsOpen = false;
    bool supportsPasteInto = false;
    bool hasWarning = false;
    QString warningCode;
    QString warningText;
};
```

Semantics:
- snippet: `primaryText = content`, `supportsCopy = true`, `supportsOpen = false`
- path: `primaryText = normalized path`, `supportsOpen = isAccessible`, `supportsPasteInto` based on clipboard/destination validity
- do not pre-elide or pre-wrap text in C++; QML does truncation/wrap according to the UI spec. 顖€filecite顖倀urn2file1顖倀urn2file2顖?
### 6.2 `GroupListItem`

```cpp
struct GroupListItem {
    QString id;
    QString name;
    int orderIndex = 0;
    bool isDefault = false;
    bool isSelected = false;
    int itemCountVisible = 0;
    int itemCountTotal = 0;
    int snippetCount = 0;
    int pathCount = 0;
};
```

### 6.3 `VisibleItemsModel`

```cpp
class VisibleItemsModel final : public QAbstractListModel {
    Q_OBJECT
public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        TypeRole,
        AliasRole,
        GroupIdRole,
        GroupNameRole,
        AccentColorRole,
        OrderIndexRole,
        CreatedAtRole,
        UpdatedAtRole,
        LastUsedAtRole,
        PrimaryTextRole,
        SecondaryTextRole,
        IsAccessibleRole,
        SupportsCopyRole,
        SupportsOpenRole,
        SupportsPasteIntoRole,
        HasWarningRole,
        WarningCodeRole,
        WarningTextRole
    };

    explicit VisibleItemsModel(QObject* parent = nullptr);
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    void replaceAll(QVector<CardListItem> items);
    void clear();
    const QVector<CardListItem>& items() const;
};
```

Implementation note:
- for first pass, full `beginResetModel()/endResetModel()` refresh is acceptable
- optimize later only if profiling shows grid churn is expensive

### 6.4 `GroupsModel`

```cpp
class GroupsModel final : public QAbstractListModel {
    Q_OBJECT
public:
    enum Roles {
        IdRole = Qt::UserRole + 1,
        NameRole,
        OrderIndexRole,
        IsDefaultRole,
        IsSelectedRole,
        ItemCountVisibleRole,
        ItemCountTotalRole,
        SnippetCountRole,
        PathCountRole
    };

    explicit GroupsModel(QObject* parent = nullptr);
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    void replaceAll(QVector<GroupListItem> items);
    void clear();
};
```

## 7. Persistence layer

The restructure spec already recommends splitting card repositories by type and using separate JSON files. Keep that. 顖€filecite顖倀urn2file0顖?
### 7.1 Files

Under `QStandardPaths::AppDataLocation`:

- `snippet_cards.json`
- `path_cards.json`
- `groups.json`
- settings in `QSettings`
- window geometry in `QSettings`

Snapshot import/export serializes all of the above into one JSON file.

### 7.2 Repositories

#### `SnippetCardRepository`

```cpp
class SnippetCardRepository final {
public:
    QVector<SnippetCard> loadAll() const;
    void saveAll(const QVector<SnippetCard>& cards) const;
};
```

#### `PathCardRepository`

```cpp
class PathCardRepository final {
public:
    QVector<PathCard> loadAll() const;
    void saveAll(const QVector<PathCard>& cards) const;
};
```

#### `GroupRepository`

```cpp
class GroupRepository final {
public:
    QVector<Group> loadAll() const;
    void saveAll(const QVector<Group>& groups) const;
};
```

Repository guarantees:
- default `general` group exists after load
- missing or duplicate order values are normalized on load
- invalid group ids on cards are remapped to `general`
- repositories never perform search/filter logic

### 7.3 `ImportExportService`

```cpp
class ImportExportService final {
public:
    bool exportSnapshot(const QString& filePath,
                        const AppSettings& settings,
                        const WindowState& windowState,
                        const QVector<Group>& groups,
                        const QVector<SnippetCard>& snippetCards,
                        const QVector<PathCard>& pathCards,
                        QString* errorOut = nullptr) const;

    bool importSnapshot(const QString& filePath,
                        AppSettings* settingsOut,
                        WindowState* windowStateOut,
                        QVector<Group>* groupsOut,
                        QVector<SnippetCard>* snippetCardsOut,
                        QVector<PathCard>* pathCardsOut,
                        QString* errorOut = nullptr) const;
};
```

Snapshot shape:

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

This matches the restructure recommendation and should remain the single overwrite import/export format. 顖€filecite顖倀urn2file0顖?
### 7.4 `LegacyDataMigrationService`

Responsibilities:
- migrate old CardHQ `cards.json` into `snippet_cards.json`
- migrate old `all`/`All` group id/name to `general`
- migrate `darkMode` setting to `themeMode`
- run once before normal boot
- write a migration sentinel in `QSettings`

### 7.5 `LegacyNexusPathImportService`

Optional first-release add-on. Only implement after the core shell merge is stable. This is already marked optional in the restructure spec. 顖€filecite顖倀urn2file0顖?
## 8. System services

### 8.1 Snippet execution stack

The existing clipboard/foreground/input stack is still relevant for snippet copy/paste mode. The restructure spec explicitly says keep it with minor renaming/re-scoping. 顖€filecite顖倀urn2file0顖?
#### `ClipboardService`

```cpp
class ClipboardService final {
public:
    std::unique_ptr<QMimeData> cloneCurrentMimeData() const;
    void restoreMimeData(std::unique_ptr<QMimeData> mimeData) const;
    void setPlainText(const QString& text) const;
};
```

#### `ForegroundWindowService`

```cpp
class ForegroundWindowService final {
public:
    void startTracking();
    HWND lastNonAppWindow() const;
};
```

#### `InputSimulationService`

```cpp
class InputSimulationService final {
public:
    bool activateWindow(HWND hwnd) const;
    bool sendCtrlV(HWND hwnd) const;
    bool sendCtrlZ(HWND hwnd) const;
};
```

#### `SnippetActivationService`

```cpp
struct SnippetActivationResult {
    bool success = false;
    bool pasted = false;
    QString toastTitle;
    QString toastSubtitle;
    QString errorCode;
};

class SnippetActivationService final {
public:
    SnippetActivationService(ClipboardService* clipboard,
                             ForegroundWindowService* foreground,
                             InputSimulationService* input);

    SnippetActivationResult activate(const SnippetCard& card,
                                     bool pasteMode,
                                     bool restoreClipboard);
};
```

### 8.2 Path execution stack

#### `PathValidatorService`

```cpp
class PathValidatorService final {
public:
    QString normalizePath(const QString& raw) const;
    bool isExistingDirectory(const QString& path) const;
    bool isAccessibleDirectory(const QString& path) const;
    ValidationResult validateNewPathCard(const QString& alias,
                                         const QString& path) const;
    ValidationResult validateExecutionTarget(const QString& path) const;
};
```

#### `ExplorerService`

The restructure spec鈥檚 direction is correct: use Explorer/shell execution for open-folder action. On Windows 11 primary target, that is expected behavior. 顖€filecite顖倀urn2file0顖?
```cpp
class ExplorerService final {
public:
    bool openFolder(const QString& normalizedPath) const;
};
```

Implementation:
- first choice: `ShellExecuteW` or `explorer.exe` detached launch
- keep return type simple: success/failure
- keep validation outside this class

#### `FileClipboardService`

```cpp
class FileClipboardService final {
public:
    bool clipboardContainsFilePaths() const;
    QStringList getClipboardFilePaths() const;
    QStringList parseTextPaths(const QString& rawText) const;
};
```

#### `ShellFileOperationService`

The restructure spec already identifies shell file copy operations as a Windows shell concern. Because Windows-specific behavior is allowed and the current Qt module baseline does not guarantee Widgets, use Win32 shell APIs directly. Microsoft documents `IFileOperation` as the modern Shell file operation interface with advantages over older `SHFileOperation`; use `IFileOperation` for copy/paste-into-folder behavior. 顖€filecite顖倀urn2file0顖?顖€cite顖倀urn842107search3顖?
```cpp
class ShellFileOperationService final {
public:
    bool copyItemsToDirectory(const QStringList& sources,
                              const QString& destination,
                              HWND owner = nullptr) const;
    bool pasteClipboardItemsToDirectory(const QString& destination,
                                        HWND owner = nullptr) const;
};
```

#### `PathActivationService`

```cpp
struct PathActivationResult {
    bool success = false;
    bool opened = false;
    bool pasted = false;
    QString toastTitle;
    QString toastSubtitle;
    QString errorCode;
};

class PathActivationService final {
public:
    PathActivationService(PathValidatorService* validator,
                          ExplorerService* explorer,
                          FileClipboardService* fileClipboard,
                          ShellFileOperationService* shellFileOps);

    PathActivationResult open(const PathCard& card);
    PathActivationResult pasteClipboardItems(const PathCard& card);
};
```

### 8.3 Tray, topmost, and native file dialogs

This is where the user鈥檚 toolchain constraints materially change the implementation plan.

#### 8.3.1 Tray service recommendation

The earlier restructure note suggested `QSystemTrayIcon`, but `QSystemTrayIcon` is in Qt Widgets, while the current safe dependency list does not include `Qt6::Widgets`. 顖€cite顖倀urn842107search1顖?
Default implementation path for this repo:
- keep `QGuiApplication`
- do not add `Qt6::Widgets` by default
- implement tray behavior using Win32 notification area APIs

Microsoft documents `Shell_NotifyIconW` and `NOTIFYICONDATA` for adding, modifying, and deleting notification area icons. That is an acceptable Windows-11-primary implementation path here. 顖€cite顖倀urn915395search0顖倀urn915395search2顖?
```cpp
class TrayService final : public QObject {
    Q_OBJECT
public:
    explicit TrayService(QObject* parent = nullptr);

    bool initialize(HWND appWindowHandle, HICON iconHandle);
    void showIcon();
    void hideIcon();
    void showWindow();
    void hideWindow();
    void exitApplication();
    void showBalloon(const QString& title, const QString& message);

signals:
    void restoreRequested();
    void exitRequested();
};
```

Alternative path only if the project intentionally adds `Qt6::Widgets`:
- switch main app class to `QApplication`
- use `QSystemTrayIcon`
- document the dependency bump in CMake

But that is not the default recommendation for this repo as currently constrained.

#### 8.3.2 Topmost service

```cpp
class TopmostWindowService final {
public:
    void applyAlwaysOnTop(QWindow* window, bool enabled) const;
};
```

Implementation:
- first try `Qt::WindowStaysOnTopHint`
- if needed, add a Win32 fallback with `SetWindowPos`

#### 8.3.3 Native file/folder dialog recommendation

The earlier restructure note suggested `QFileDialog`, but `QFileDialog` also belongs to Qt Widgets. 顖€cite顖倀urn842107search2顖?
Because Widgets are not in the current safe dependency list, default implementation path:
- use Win32 Common Item Dialog COM APIs (`IFileDialog`, `IFileOpenDialog`, `IFileSaveDialog`) for import/export file pickers and folder browsing
- this is acceptable because Windows-specific behavior is allowed and Windows 11 x64 is the primary target

Microsoft documents `IFileDialog` and the Common Item Dialog as the modern native file open/save dialog system. 顖€cite顖倀urn405578search0顖倀urn405578search3顖?
```cpp
class NativeFileDialogService final {
public:
    QString browseForFolder(HWND owner = nullptr) const;
    QString openImportFile(HWND owner = nullptr) const;
    QString saveExportFile(HWND owner = nullptr) const;
};
```

If the team later decides to add Widgets, this service can be swapped behind the same interface.

### 8.4 Theme service

```cpp
class ThemeService final : public QObject {
    Q_OBJECT
public:
    explicit ThemeService(QObject* parent = nullptr);

    void applyThemeMode(ThemeMode mode);
    bool isDarkEffective(ThemeMode mode) const;

signals:
    void themeChanged();
};
```

Theme changes must propagate immediately across the application. That is explicit in the UX spec. 顖€filecite顖倀urn2file2顖?
## 9. Feature controllers

### 9.1 `SnippetCardsController`

```cpp
class SnippetCardsController final : public QObject {
    Q_OBJECT
public:
    explicit SnippetCardsController(SnippetCardRepository* repo,
                                    GroupRepository* groups,
                                    SnippetActivationService* activation,
                                    QObject* parent = nullptr);

    const QVector<SnippetCard>& cards() const;
    std::optional<SnippetCard> findById(const QString& id) const;

    ValidationResult validateCreateOrUpdate(const QString& alias,
                                            const QString& content,
                                            const QString& groupId) const;

    SnippetCard createCard(const EditorDraft& draft);
    SnippetCard updateCard(const EditorDraft& draft);
    bool deleteCard(const QString& id, UndoAction* undoOut);
    bool reorderCard(const QString& id, int newTypeLocalIndex);
    SnippetActivationResult activate(const QString& id,
                                     bool pasteMode,
                                     bool restoreClipboard);

    void reassignGroup(const QString& fromGroupId, const QString& toGroupId);
    void reload();
    void persist();

private:
    QVector<SnippetCard> m_cards;
};
```

Responsibilities:
- snippet CRUD
- snippet-only validation
- snippet-only reorder
- activation via clipboard/paste stack
- delete undo payload generation
- group fallback reassignment

### 9.2 `PathCardsController`

```cpp
class PathCardsController final : public QObject {
    Q_OBJECT
public:
    explicit PathCardsController(PathCardRepository* repo,
                                 GroupRepository* groups,
                                 PathValidatorService* validator,
                                 PathActivationService* activation,
                                 FileClipboardService* fileClipboard,
                                 QObject* parent = nullptr);

    const QVector<PathCard>& cards() const;
    std::optional<PathCard> findById(const QString& id) const;

    ValidationResult validateCreateOrUpdate(const QString& alias,
                                            const QString& path,
                                            const QString& groupId) const;

    PathCard createCard(const EditorDraft& draft);
    PathCard updateCard(const EditorDraft& draft);
    bool deleteCard(const QString& id, UndoAction* undoOut);
    bool reorderCard(const QString& id, int newTypeLocalIndex);
    PathActivationResult open(const QString& id);
    PathActivationResult pasteClipboardItems(const QString& id);

    void refreshAccessFlags();
    void reassignGroup(const QString& fromGroupId, const QString& toGroupId);
    void reload();
    void persist();

private:
    QVector<PathCard> m_cards;
};
```

Responsibilities:
- path CRUD
- path normalization/validation
- path-only reorder
- open-folder action
- future paste-clipboard-items action
- capability flags for read model projection
- delete undo payload generation

## 10. Shell state and orchestration

### 10.1 `NavigationState`

```cpp
struct NavigationState {
    QString activeView = "all";      // all|snippet|path
    QString selectedGroupId = "general";
    QString searchQuery;
};
```

### 10.2 `EditorDraft`

```cpp
struct EditorDraft {
    QString mode;          // create|edit
    QString cardId;
    QString cardType;      // snippet|path
    QString alias;
    QString groupId;
    QString accentColor;
    QString snippetContent;
    QString pathValue;
    bool isValid = false;
    QStringList validationErrors;
    QStringList validationMessages;
    bool canSave = false;
};
```

### 10.3 `SettingsDraft`

```cpp
struct SettingsDraft {
    ThemeMode originalThemeMode = ThemeMode::System;
    bool originalCloseToTray = false;
    bool originalMinimizeToTray = false;
    bool originalAlwaysOnTop = false;
    bool originalSnippetPasteMode = false;
    bool originalRestoreClipboard = true;

    ThemeMode themeMode = ThemeMode::System;
    bool closeToTray = false;
    bool minimizeToTray = false;
    bool alwaysOnTop = false;
    bool snippetPasteMode = false;
    bool restoreClipboard = true;

    bool isDirty = false;
    bool canSave = true;
};
```

### 10.4 `ToastState`

```cpp
struct ToastState {
    bool visible = false;
    QString kind;          // success|error|undoable|info
    QString title;
    QString subtitle;
    bool undoAvailable = false;
    QString undoLabel = "Undo";
};
```

### 10.5 `UndoAction`

```cpp
enum class UndoEntityType {
    SnippetCard,
    PathCard,
    Group
};

struct UndoAction {
    UndoEntityType entityType;
    QByteArray serializedEntityJson;
    int originalIndex = -1;
    QString auxiliaryId;
    QHash<QString, QString> extraMap;
};
```

Use `extraMap` only for group delete undo, where previous card->group assignment mapping may be needed.

### 10.6 `ShellController`

This is the orchestrator and the single source of truth for UI-visible state.

```cpp
class ShellController final : public QObject {
    Q_OBJECT
public:
    explicit ShellController(SnippetCardsController* snippets,
                             PathCardsController* paths,
                             GroupRepository* groupsRepo,
                             SettingsService* settingsService,
                             WindowStateService* windowStateService,
                             ImportExportService* importExport,
                             LegacyNexusPathImportService* legacyNexusImport,
                             TrayService* tray,
                             TopmostWindowService* topmost,
                             NativeFileDialogService* fileDialogs,
                             ThemeService* theme,
                             VisibleItemsModel* visibleItems,
                             GroupsModel* groupsModel,
                             QObject* parent = nullptr);

    void initialize();

    const VisibleItemsModel* visibleItemsModel() const;
    const GroupsModel* groupsModel() const;
    const NavigationState& navigation() const;
    const EditorDraft& editorDraft() const;
    const SettingsDraft& settingsDraft() const;
    const ToastState& toastState() const;
    const AppSettings& settings() const;
    const WindowState& windowState() const;

    void setActiveView(const QString& view);
    void setSelectedGroupId(const QString& groupId);
    void setSearchQuery(const QString& query);

    void openCreateCardDialog(const QString& type = QString());
    void openEditCardDialog(const QString& id, const QString& type);
    void updateEditorDraftField(const QString& field, const QVariant& value);
    bool saveEditorDraft();
    void closeEditorDialog();

    void openSettingsDialog();
    void updateSettingsDraftField(const QString& field, const QVariant& value);
    bool saveSettingsDraft();
    void closeSettingsDialog();

    bool activateCard(const QString& id, const QString& type);
    bool deleteCard(const QString& id, const QString& type);
    bool reorderCard(const QString& id, const QString& type, int targetTypeIndex);
    bool pasteIntoPathCard(const QString& id);

    bool createGroup(const QString& name);
    bool renameGroup(const QString& id, const QString& newName);
    bool deleteGroup(const QString& id);

    bool exportData();
    bool importData();
    bool undoLastAction();
    QString browseForFolder();

    void onWindowGeometryChanged(const QRect& geometry, bool maximized);
    bool shouldInterceptCloseToTray() const;
    bool shouldInterceptMinimizeToTray() const;

private:
    void rebuildVisibleItems();
    void rebuildGroups();
    void rebuildAllReadModels();
    void validateEditorDraft();
    void applySettingsToRuntime();
    void loadGroups();
    void persistGroups();
    void showToastSuccess(const QString& title, const QString& subtitle = {});
    void showToastError(const QString& title, const QString& subtitle = {});
    void showUndoToast(const QString& title, const QString& subtitle = {});

private:
    QVector<Group> m_groups;
    NavigationState m_nav;
    EditorDraft m_editorDraft;
    SettingsDraft m_settingsDraft;
    ToastState m_toast;
    AppSettings m_settings;
    WindowState m_windowState;
    std::optional<UndoAction> m_lastUndo;
};
```

Responsibilities:
- initialize all persisted state
- own filters/search/dialog open states
- project domain entities into QML read models
- own undo slot and toast state
- coordinate settings/theme/topmost/tray/import/export behavior
- coordinate window close/minimize interception policy

### 10.7 `ShellFacade`

`ShellFacade` is a thin QObject adapter over `ShellController`. Keep it UI-facing and stable. It should not contain business logic.

Rules:
- all user mutations exposed as `Q_INVOKABLE`
- all QML-readable state exposed as `Q_PROPERTY`
- models exposed as QObject pointers or typed model pointers
- facade forwards into controller and emits notify signals when controller state changes

This keeps the backend interface flat for UI generation while preserving internal modularity.

### 10.8 `AppBootstrap`

Responsibilities:
- create repositories, services, list models, controllers, and shell controller/facade
- run migrations before normal state load
- register QML enums if needed
- expose the facade into the engine context or as a singleton

## 11. Main execution flows

### 11.1 Startup

1. create `QGuiApplication`
2. set organization/app name
3. set Quick Controls style `Basic`
4. run legacy migration service
5. build service/controller graph in `AppBootstrap`
6. load settings and window state
7. initialize shell controller
8. apply theme and always-on-top runtime state
9. initialize tray if enabled/available
10. load `ui/qml/shell/MainWindow.qml`
11. restore geometry
12. render models

The restructure spec explicitly notes that startup must grow beyond the old single-facade boot because the new app needs tray/bootstrap/import/export/migration responsibilities. 顖€filecite顖倀urn2file0顖?
### 11.2 Create/edit snippet card

1. `openCreateCardDialog("snippet")`
2. populate `EditorDraft`
3. QML updates draft fields through facade methods
4. controller validates on every change
5. `saveEditorDraft()` routes to `SnippetCardsController`
6. repository persists
7. shell rebuilds list models
8. close dialog

### 11.3 Create/edit path card

Same structure, except:
- `pathValue` used instead of `snippetContent`
- `Browse...` button calls `browseForFolder()`
- validation uses `PathValidatorService`
- `supportsOpen` and warning fields are refreshed after save

### 11.4 Snippet activation

UX requires card-surface click and footer `Copy` button to do the same thing. On success, show the success toast. Optional paste mode remains supported from the restructure spec. 顖€filecite顖倀urn2file2顖倀urn2file0顖?
### 11.5 Path activation

UX requires card-surface click and footer `Open` button to do the same thing. Cursor/enable state reflect path validity. 顖€filecite顖倀urn2file2顖倀urn2file1顖?
### 11.6 Delete with undo

1. remove entity from in-memory vector immediately
2. persist repository immediately
3. store opaque `UndoAction`
4. rebuild models
5. show undo toast
6. if `undoLastAction()` occurs before expiry, restore entity to original index, persist, rebuild, dismiss toast

Delete undo is mandatory in the target behavior. 顖€filecite顖倀urn2file0顖倀urn2file2顖?
### 11.7 Group delete

1. reject delete for `general`
2. reassign all cards in that group to `general`
3. delete group
4. if selected group was deleted, select `general`
5. rebuild models
6. optionally create undo payload that restores group plus prior card-group membership map

### 11.8 Search/filter recomputation

Evaluation order should be:
1. type filter
2. group filter
3. search query

Search targets:
- snippet alias
- snippet content
- path alias
- path string
- group name

This matches the restructure recommendation and UX requirement for immediate no-debounce updates. 顖€filecite顖倀urn2file0顖倀urn2file2顖?
## 12. Reorder rules

The UI spec describes drag/reorder visuals and the UX spec describes commit on release. 顖€filecite顖倀urn2file1顖倀urn2file2顖?
Backend rule set for v1:

- reorder only when `activeView == snippet` or `activeView == path`
- disable reorder in `all`
- drag indices are type-local indices, not filtered mixed-view indices
- after reorder, normalize `orderIndex` sequentially from 0..N-1 in that card type
- persist immediately
- rebuild visible items model

Reason:
- there is no shared cross-type canonical ordering layer in the data model
- mixed-view reorder would otherwise have ambiguous persistence semantics

## 13. CMake and bootstrap guidance

### 13.1 Keep baseline compatible with current project

- keep C++17
- keep Qt 6.5 minimum baseline
- keep versionless QML imports
- keep Basic style compatibility
- keep `CardHQ` QML module URI and `1.0` module version

### 13.2 Recommended CMake changes

- split sources into shell/snippets/paths/storage/system/models folders
- add new headers/sources to the existing target structure
- keep `qt_add_qml_module(CardHQApp URI CardHQ VERSION 1.0 ...)`
- add new QML files under the same module
- do not require Widgets in the default plan
- if Widgets are intentionally added later, document that explicitly as a dependency change rather than silently assuming it

### 13.3 Main app class

Default recommendation:
- stay on `QGuiApplication`
- use Win32 native tray + file dialog services

Only switch to `QApplication` if the team explicitly approves a `Qt6::Widgets` dependency.

## 14. QML implementation guardrails for Codex

- Use only Qt 6.5-safe APIs
- Keep imports versionless
- Keep local module import `CardHQ`
- Avoid JS business logic beyond local animation math and tiny helpers
- Bind everything meaningful to facade state or facade commands
- Do not put persistence or validation in QML
- Keep dialog shells compatible with Basic style
- Use `Loader` or conditional bodies for type-specific card/editor content only when that keeps the component simpler; do not split application state itself into QML-only state

## 15. Tests to add

### 15.1 Storage tests

- repository load/save round-trip for snippet cards
- repository load/save round-trip for path cards
- default `general` group insertion
- legacy `all` -> `general` migration
- import/export snapshot round-trip
- import invalid version handling

### 15.2 Snippet tests

- create/update/delete snippet card
- snippet validation failures
- snippet reorder
- snippet activation copy mode
- snippet activation paste mode fallback when target window missing

### 15.3 Path tests

- create/update/delete path card
- path normalization
- invalid/inaccessible path validation
- reorder path cards
- open-folder action guard on invalid path
- clipboard file path detection parsing

### 15.4 Shell tests

- active view filter
- selected group filter
- search query filter
- combined filter ordering
- delete undo for snippet, path, and group
- selected group fallback after group delete
- settings draft dirty/save behavior
- immediate theme setting propagation state

### 15.5 Model tests

- `VisibleItemsModel` roles
- `GroupsModel` roles
- replace/reset behavior
- role values for snippet vs path rows

## 16. Recommended implementation order

### Phase 1: domain + storage

- add enums/value objects
- add split repositories
- add migration service
- add import/export service
- keep old app running if possible

### Phase 2: shell backend without final UI

- implement typed list models
- implement feature controllers
- implement shell controller + shell facade
- wire settings/theme/topmost state
- verify filter/search/group logic by tests first

### Phase 3: new shell QML

- add `shell/MainWindow.qml`, `Sidebar.qml`, `HeaderBar.qml`
- bind to `ShellFacade`
- render snippet cards first through unified tile
- replace old `Main.qml` routing

### Phase 4: path feature integration

- path domain + controller + validation + open-folder
- unified editor path mode
- path card tile body
- capability flags and warning states

### Phase 5: destructive flows and lifecycle

- delete undo
- settings dialog save/cancel behavior
- import/export UX
- tray close/minimize interception
- final window-state persistence

### Phase 6: polish and test hardening

- reorder visuals + backend persistence
- counts in sidebar
- final theme constants alignment
- packaging verification

## 17. Concrete decisions Codex should follow unless a human overrides them

1. Keep `QGuiApplication` baseline.
2. Keep default module set to the currently safe Qt modules.
3. Implement tray with Win32 `Shell_NotifyIconW` wrapper, not `QSystemTrayIcon`, unless `Qt6::Widgets` is intentionally added. 顖€cite顖倀urn842107search1顖倀urn915395search0顖?4. Implement folder/import/export dialogs with Win32 Common Item Dialog wrapper, not `QFileDialog`, unless `Qt6::Widgets` is intentionally added. 顖€cite顖倀urn842107search2顖倀urn405578search0顖倀urn405578search3顖?5. Use typed `QAbstractListModel` subclasses for grid and groups models. 顖€cite顖倀urn842107search0顖倀urn856647search0顖?6. Use separate `SnippetCard` and `PathCard` entities. 顖€filecite顖倀urn2file0顖?7. Use a single `ShellFacade` for QML, but keep business logic in `ShellController` + feature controllers. 顖€filecite顖倀urn2file0顖?8. Disable reorder in mixed `All Items` view for v1.
9. Keep `general` as the only default fallback group id. 顖€filecite顖倀urn2file0顖倀urn2file2顖?10. Keep all significant business logic out of QML.

## 18. Acceptance criteria for the code structure

The code structure is correct when all of the following are true:

- build remains compatible with C++17, CMake 3.24, and Qt 6.5 baseline
- no default dependency on Qt Widgets is required
- app boots through `ShellFacade`/`ShellController`, not legacy `BackendFacade`/`AppController`
- snippet and path features are separated internally but unified externally
- QML reads through typed models and scalar facade properties only
- shell/search/filter/group logic does not live in QML
- import/export, tray, topmost, and dialogs are routed through explicit services
- delete undo is a backend-owned capability, not a QML payload trick
- the resulting structure is sufficient for another AI to generate the full C++ and QML implementation without inventing architecture

