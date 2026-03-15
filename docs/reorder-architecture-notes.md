# Reorder Architecture Notes

## Runtime entry path

- Executable entry: `src/main.cpp`
- Active UI loaded at runtime: `engine.loadFromModule("CardHQ", "MainWindow")`
- Active facade/context property exposed to QML: `ShellFacade`
- Therefore, the active reorder path is the `ShellFacade` / `ShellController` / `SnippetCardsController` / `PathCardsController` stack.
- The older `BackendFacade` / `AppController` / `ui/qml/Main.qml` stack is not the runtime path for the shipped shell app.

## Relevant runtime objects

### QML / UI layer

- `ui/qml/shell/MainWindow.qml`
  - Owns card drag state for the active shell UI.
  - Hosts `Flow { id: cardGrid }` with `Repeater { id: cardRepeater model: ShellFacade.visibleItemsModel }`.
  - Computes drag insertion and preview offsets for visible cards.
- `ui/qml/cards/CardTile.qml`
  - Visual delegate for one visible card in the shell UI.
  - Emits drag lifecycle signals upward.
  - Contains:
    - `property string cardId`
    - `property string cardType`
    - `property int orderIndex`
    - `signal dragStarted(string cardId, string cardType, int orderIndex)`
    - `signal dragMoved(real sceneX, real sceneY)`
    - `signal dragReleased()`

### QML facade layer

- `src/app/shell/ShellFacade.h/.cpp`
  - QML-callable bridge.
  - Exposes:
    - `QAbstractListModel *visibleItemsModel()`
    - `QVariantMap reorderCard(const QVariantMap &reorderInput)`
    - `QVariantMap reorderGroup(const QString &groupId, int targetOrderIndex)`
  - `reorderCard()` forwards:
    - `"id"` -> card id
    - `"type"` -> `"snippet"` or `"path"`
    - `"targetTypeIndex"` -> integer passed to controller

### Controller layer

- `src/app/shell/ShellController.h/.cpp`
  - Aggregates two separate card domains:
    - `SnippetCardsController *m_snippets`
    - `PathCardsController *m_paths`
  - Builds one combined visible read model in `rebuildVisibleItems()`
  - Reorder function:
    - `bool reorderCard(const QString &id, const QString &type, int targetTypeIndex)`
  - Implementation:
    - if `type == "path"` -> `m_paths->reorderCard(id, targetTypeIndex)`
    - else -> `m_snippets->reorderCard(id, targetTypeIndex)`
  - No cross-type reorder code exists here.

### Per-type storage/controller layer

- `src/app/snippets/SnippetCardsController.h/.cpp`
  - Owns `QVector<SnippetCard> m_cards`
  - Reorder function:
    - `bool reorderCard(const QString &id, int newTypeLocalIndex)`
  - Implementation:
    - find snippet card inside snippet vector only
    - clamp target to snippet vector bounds only
    - `m_cards.move(sourceIndex, targetIndex)`
    - normalize snippet `orderIndex`
    - persist snippet repository only

- `src/app/paths/PathCardsController.h/.cpp`
  - Owns `QVector<PathCard> m_cards`
  - Reorder function:
    - `bool reorderCard(const QString &id, int newTypeLocalIndex)`
  - Implementation:
    - find path card inside path vector only
    - clamp target to path vector bounds only
    - `m_cards.move(sourceIndex, targetIndex)`
    - normalize path `orderIndex`
    - persist path repository only

### Read model layer

- `src/models/VisibleItemsModel.h/.cpp`
  - Flat view model consumed by shell QML.
  - Stores `QVector<CardListItem> m_items`
  - This is a read model only; it is not the authoritative ordering store.

### Domain/view DTOs

- `src/domain/view/CardListItem.h`
  - Combined visible card DTO for shell UI.
  - Contains:
    - `id`
    - `type`
    - `orderIndex`
    - plus alias/group/accent/etc
- `orderIndex` inside visible items is copied from the source-type controller object, not from a unified mixed list ordering system.

## Important structural fact

- There is no single persistent card collection for shell mode.
- There are two independent persistent ordered collections:
  - snippet cards
  - path cards
- The shell UI merges them into one visible list for display only.
- Reordering is performed only inside the originating collection.

## Exact reason snippet cards cannot swap positions with path cards

### Cause 1: controller API is explicitly type-local

- `ShellFacade.reorderCard()` accepts `"targetTypeIndex"`, not a mixed visible index.
- `ShellController::reorderCard()` chooses exactly one controller based on `type`.
- That selected controller reorders inside one vector only.
- No API exists for:
  - moving snippet card into path vector
  - moving path card into snippet vector
  - changing relative order between a snippet and a path item in one shared sequence

### Cause 2: data storage is split by type

- Snippets persist through `SnippetCardRepository`
- Paths persist through `PathCardRepository`
- Each card type has its own `orderIndex` namespace
- Therefore:
  - snippet `orderIndex == 0` means first snippet
  - path `orderIndex == 0` means first path
- Those numbers are not globally comparable across types

### Cause 3: visible mixed order is reconstructed, not stored

- `ShellController::rebuildVisibleItems()` appends items in two phases:
  1. if active view is not `"path"`, append all snippets
  2. if active view is not `"snippet"`, append all paths
- In `"all"` view, combined order is therefore structurally:
  - all visible snippets first
  - then all visible paths
- This ordering is regenerated every rebuild.
- There is no persistent mixed-order field to preserve an interleaved sequence like:
  - snippet A
  - path X
  - snippet B
  - path Y

### Cause 4: reorder target semantics are per-type local index

- `targetTypeIndex` is interpreted by per-type controller as:
  - new snippet-local index in snippet vector
  - or new path-local index in path vector
- It is not interpreted as:
  - visible mixed-grid index
  - global order slot
  - insertion before/after arbitrary card regardless of type

## Consequence in active shell UI

- In `"all"` view:
  - a snippet card may reorder among snippets only
  - a path card may reorder among paths only
  - snippet vs path relative position is fixed by `rebuildVisibleItems()` phase order
- Therefore:
  - snippet can never be placed after some path but before another path by backend reorder
  - path can never be inserted into snippet region by backend reorder
  - snippet/path cannot "swap positions" in the true backend sense

## Relevant function map

### Entry and facade

- `src/main.cpp`
  - `engine.loadFromModule("CardHQ", "MainWindow")`
- `src/app/shell/ShellFacade.cpp`
  - `QVariantMap ShellFacade::reorderCard(const QVariantMap &reorderInput)`

### Controller dispatch

- `src/app/shell/ShellController.cpp`
  - `bool ShellController::reorderCard(const QString &id, const QString &type, int targetTypeIndex)`
  - `void ShellController::rebuildVisibleItems()`

### Type-local reorder

- `src/app/snippets/SnippetCardsController.cpp`
  - `bool SnippetCardsController::reorderCard(const QString &id, int newTypeLocalIndex)`
- `src/app/paths/PathCardsController.cpp`
  - `bool PathCardsController::reorderCard(const QString &id, int newTypeLocalIndex)`

## Current combined list construction order

- In `ShellController::rebuildVisibleItems()`:
  - snippets appended first when active view != `"path"`
  - paths appended second when active view != `"snippet"`
- This means current mixed visible order policy is deterministic and hard-coded.
- Cross-type swapping is impossible without changing this construction model and adding a global ordering model.

## What would be required to support snippet/path cross-type reorder

- Introduce one unified persistent ordering model for all visible cards, for example:
  - a global card ordering table keyed by `(type, id)`
  - or a shared base card entity with common global order index
- Change `VisibleItemsModel` source construction to sort by that unified order instead of appending by type blocks
- Change reorder API from `targetTypeIndex` to something global, for example:
  - `targetVisibleIndex`
  - or insertion before `(targetType, targetId)`
- Update `ShellController::reorderCard()` to reorder across a unified ordering store, not per-type vectors only
- Keep snippet/path repositories responsible for type-specific data only, not mixed ordering

## Short conclusion

- Snippet cards cannot swap positions with path cards because the current backend does not implement a unified cross-type order.
- The shell app has:
  - two independent ordered stores
  - one merged read model
  - one reorder API that dispatches into exactly one type-local store
- Therefore cross-type reorder is not a bug in one function; it is a direct consequence of the current architecture.
