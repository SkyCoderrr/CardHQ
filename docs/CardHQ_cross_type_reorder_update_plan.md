# CardHQ Cross-Type Reorder Update Plan

Status: proposed backend/frontend migration plan
Audience: Codex / implementation agent
Goal: support drag reorder between snippet and path cards in `All Items` while preserving independent ordering in `Snippet Cards` and `Path Cards`

## 1. Problem statement

Current shell reorder is type-local only:
- `ShellFacade.reorderCard()` forwards `targetTypeIndex`
- `ShellController` dispatches to exactly one type controller
- `SnippetCardsController` reorders only inside snippet vector
- `PathCardsController` reorders only inside path vector
- `rebuildVisibleItems()` reconstructs `All Items` as `all snippets` then `all paths`

Result:
- cross-type swaps are impossible in `All Items`
- `VisibleItemsModel` is only a read model and cannot persist mixed ordering

## 2. Required product behavior

Required reorder behavior after change:

1. In `All Items`:
   - user may drag snippet before/after path
   - user may drag path before/after snippet
   - mixed order persists across restart

2. In `Snippet Cards`:
   - user may reorder snippets only
   - snippet-only order persists independently from mixed order

3. In `Path Cards`:
   - user may reorder paths only
   - path-only order persists independently from mixed order

4. In filtered states:
   - search/group filters show a subset of one logical order scope
   - reorder updates the active scope only
   - hidden items keep their relative order unless directly crossed by the explicit insertion anchor logic

## 3. Core design decision

Introduce **three persisted order scopes**:

- `all`
- `snippet`
- `path`

These scopes are independent.

Meaning:
- `all` controls order used by `All Items`
- `snippet` controls order used by `Snippet Cards`
- `path` controls order used by `Path Cards`

Do **not** attempt to derive all three from one set of per-card `orderIndex` fields.

## 4. Data model changes

## 4.1 New shared key type

Add a stable card reference type:

```cpp
struct CardRef {
    CardType type;      // Snippet or Path
    QString id;
};
```

Comparison key:
- `type + id`

## 4.2 New order scope enum

```cpp
enum class OrderScope {
    All,
    Snippet,
    Path
};
```

Serialized strings:
- `all`
- `snippet`
- `path`

## 4.3 New persisted order state

Add `src/domain/shared/CardOrderState.h/.cpp`:

```cpp
struct ScopedOrder {
    OrderScope scope;
    QVector<CardRef> items;
};

struct CardOrderState {
    int version = 1;
    QVector<CardRef> allOrder;
    QVector<CardRef> snippetOrder;
    QVector<CardRef> pathOrder;
};
```

## 4.4 New repository

Add `src/services/storage/CardOrderRepository.h/.cpp`

Responsibilities:
- load/save `CardOrderState`
- normalize order arrays
- remove stale refs
- append missing refs
- enforce scope validity

Recommended file:
- `card_order_state.json`

Recommended schema:

```json
{
  "version": 1,
  "all": [
    { "type": "snippet", "id": "s1" },
    { "type": "path", "id": "p3" }
  ],
  "snippet": [
    { "type": "snippet", "id": "s1" },
    { "type": "snippet", "id": "s2" }
  ],
  "path": [
    { "type": "path", "id": "p3" },
    { "type": "path", "id": "p4" }
  ]
}
```

## 4.5 Scope validity rules

- `all` may contain both types
- `snippet` may contain only snippet refs
- `path` may contain only path refs
- each scope may contain each valid ref at most once
- missing cards are appended to end during normalization
- stale refs are removed during normalization

## 5. Controller architecture changes

## 5.1 Add ordering service/controller

Add `src/app/shell/CardOrderingController.h/.cpp` or `src/services/storage/CardOrderingService.h/.cpp`

Responsibilities:
- own in-memory `CardOrderState`
- reorder inside a chosen scope
- update scopes on card create/delete/restore/import
- return ordered `QVector<CardRef>` for a scope
- normalize using known live cards
- persist via `CardOrderRepository`

Recommended public API:

```cpp
class CardOrderingController : public QObject {
public:
    bool load(const QVector<CardRef> &allLiveCards);

    QVector<CardRef> orderedRefs(OrderScope scope) const;

    bool reorder(
        OrderScope scope,
        const CardRef &moving,
        std::optional<CardRef> anchor,
        InsertPlacement placement);

    void onCardCreated(const CardRef &ref);
    void onCardDeleted(const CardRef &ref);
    void onCardRestored(const CardRef &ref,
                        std::optional<int> allIndex,
                        std::optional<int> snippetIndex,
                        std::optional<int> pathIndex);

    void normalizeAgainst(const QVector<CardRef> &allLiveCards);
    bool save();
};
```

## 5.2 Remove authoritative ordering from type controllers

Keep `SnippetCardsController` and `PathCardsController` responsible for:
- create/update/delete data
- validation
- activation/open actions
- repository persistence for card payload data

Stop treating them as the authoritative ordering source for shell mode.

Transition approach:
- keep legacy `orderIndex` fields temporarily if needed for migration
- do not use them as the primary source once `CardOrderState` exists

## 5.3 Update `ShellController`

Current:
- dispatches reorder directly to one type-local controller

Target:
- owns/uses `CardOrderingController`
- resolves active `OrderScope`
- rebuilds visible items by ordered refs from active scope
- maps refs to snippet/path card objects

Recommended method changes:

```cpp
bool reorderCard(
    const QString &id,
    const QString &type,
    const QString &scope,
    const QVariantMap &anchor,
    const QString &placement);
```

or preferably internal typed version:

```cpp
bool reorderCard(
    const CardRef &moving,
    OrderScope scope,
    std::optional<CardRef> anchor,
    InsertPlacement placement);
```

## 5.4 Update `rebuildVisibleItems()`

Old behavior:
- append snippets
- append paths

New behavior:
1. determine active scope from sidebar mode
2. ask ordering controller for ordered refs in that scope
3. apply current group/search filters to that ordered sequence
4. materialize `CardListItem` in that order
5. publish to `VisibleItemsModel`

Important:
- filtering must preserve the relative order from the active scope
- `VisibleItemsModel` remains read-only, but now reflects authoritative scope order

## 6. Backend reorder API redesign

## 6.1 Replace type-local input

Remove semantic dependency on:
- `targetTypeIndex`

Replace with anchor-based request.

Recommended QML-facing request:

```json
{
  "moving": { "id": "card-1", "type": "snippet" },
  "scope": "all",
  "placement": "before",
  "anchor": { "id": "card-9", "type": "path" }
}
```

Allowed placements:
- `before`
- `after`
- `prepend`
- `append`

Why anchor-based is better than raw visible index:
- robust under filtering
- robust under future virtualization/grid layout changes
- avoids off-by-one errors when dragged item is already inside visible list
- explicit across mixed-type reorder

## 6.2 Validation rules

- moving card must exist
- scope must be valid
- in `snippet` scope, moving and anchor must both be snippet
- in `path` scope, moving and anchor must both be path
- in `all` scope, moving and anchor may be either type
- moving == anchor is a no-op
- missing anchor is allowed only for `prepend` / `append`

## 6.3 Return payload

Recommended result shape:

```json
{
  "ok": true,
  "scope": "all",
  "changed": true,
  "error": ""
}
```

Optional debug fields:
- `normalizedPlacement`
- `newVisibleIndex`

## 7. Order mutation rules

## 7.1 Reorder in `All Items`

Update only `allOrder`.

Do not mutate:
- `snippetOrder`
- `pathOrder`

## 7.2 Reorder in `Snippet Cards`

Update only `snippetOrder`.

Do not mutate:
- `allOrder`
- `pathOrder`

## 7.3 Reorder in `Path Cards`

Update only `pathOrder`.

Do not mutate:
- `allOrder`
- `snippetOrder`

This is the key rule that preserves separate-view ordering.

## 8. Create/delete/undo rules

## 8.1 Create snippet card

Insert new ref into:
- `allOrder`
- `snippetOrder`

Do not insert into:
- `pathOrder`

Default insertion policy:
- append to end of each applicable scope

## 8.2 Create path card

Insert new ref into:
- `allOrder`
- `pathOrder`

## 8.3 Delete card

Remove ref from every applicable scope.

- snippet card: remove from `allOrder` and `snippetOrder`
- path card: remove from `allOrder` and `pathOrder`

## 8.4 Undo restore

Undo payload must store prior positions per applicable scope:

```cpp
struct DeletedCardOrderPositions {
    std::optional<int> allIndex;
    std::optional<int> snippetIndex;
    std::optional<int> pathIndex;
};
```

On restore:
- restore card payload data first
- reinsert into order scopes at stored indices if valid
- otherwise append to end

## 9. Import/export changes

Export must include:
- snippet cards
- path cards
- groups
- settings
- order scopes

Import must:
1. load cards/groups/settings
2. load order scopes if present
3. normalize against imported live cards
4. if order scopes missing, derive default order
5. persist normalized order scopes

Backward-compatible default derivation:
- `snippetOrder`: use legacy snippet `orderIndex`
- `pathOrder`: use legacy path `orderIndex`
- `allOrder`: default to current legacy visible behavior unless a better migration source exists
  - first all snippets in snippet order
  - then all paths in path order

## 10. Frontend/QML changes

## 10.1 Drag payload

Current tile signals:
- `dragStarted(string cardId, string cardType, int orderIndex)`

Recommended new payload at shell level:
- moving card ref
- current scope
- target anchor ref
- placement

Tile can still emit basic drag lifecycle signals, but the shell should compute anchor/placement.

## 10.2 Scope resolution in QML

Map sidebar view to scope:
- `All Items` -> `all`
- `Snippet Cards` -> `snippet`
- `Path Cards` -> `path`

Use the active scope in every reorder call.

## 10.3 Drop target computation

In `MainWindow.qml`:
- continue computing insertion slot from current visual grid geometry
- after slot is determined, translate that slot into:
  - `placement = before` and `anchor = visibleItemAt(slot)`
  - or `placement = after` and `anchor = lastVisibleItem`
  - or `prepend`/`append` for empty/boundary cases

Do not send type-local indices anymore.

## 10.4 Visual behavior in `All Items`

Remove any visual assumption that:
- snippets occupy a snippet-only block first
- paths occupy a path-only block second

The grid should render exactly in `visibleItemsModel` order.

## 10.5 Delegate roles

Ensure each visible item exposes at least:
- `id`
- `type`
- `visibleOrderIndex`
- `canDrag`

Optional convenience roles:
- `scope`
- `isDropAnchor`
- `isDragging`

## 10.6 Minimal UI API change

Recommended facade method from QML:

```qml
ShellFacade.reorderCard({
    moving: { id: movingId, type: movingType },
    scope: shellScope,
    placement: placement,
    anchor: anchorValid ? { id: anchorId, type: anchorType } : undefined
})
```

## 11. Filtering semantics

This is important.

When the user is filtered by group or search:
- the visible list is a subset of the active scope order
- reorder must operate relative to visible anchors in that same subset
- hidden items must keep their original relative order

Implementation rule:
- never rebuild the underlying scope order from scratch using only filtered visible items
- instead, splice the moving item in the full scope order relative to the resolved anchor card in the full scope sequence

This prevents hidden cards from being scrambled.

## 12. Migration strategy

## Phase 1: add order infrastructure
- add `CardRef`, `OrderScope`, `CardOrderState`
- add `CardOrderRepository`
- add `CardOrderingController`
- keep legacy per-type reorder APIs temporarily

## Phase 2: switch shell read model
- change `ShellController::rebuildVisibleItems()` to use `CardOrderingController`
- in `All Items`, stop appending by type blocks
- preserve filters/search/group semantics

## Phase 3: switch reorder API
- replace `targetTypeIndex` requests with scope + anchor + placement
- update QML drag/drop mapping
- keep a compatibility shim temporarily if needed

## Phase 4: card lifecycle integration
- create/delete/undo/import/export update all applicable order scopes
- add normalization on app startup

## Phase 5: remove legacy ordering authority
- remove type-local reorder authority from snippet/path controllers
- optionally keep `orderIndex` only as derived/debug data or remove it entirely

## 13. Recommended test matrix

## 13.1 Backend unit tests

1. load migration with legacy snippet/path order only
2. normalize removes stale refs
3. normalize appends missing refs
4. reorder snippet before path in `all`
5. reorder path before snippet in `all`
6. reorder snippet inside `snippet` does not change `all`
7. reorder path inside `path` does not change `all`
8. delete snippet removes from `all` and `snippet` only
9. delete path removes from `all` and `path` only
10. undo restore reinserts at prior indices
11. filtered reorder preserves hidden relative order

## 13.2 QML integration tests

1. drag snippet over path in `All Items` -> persisted mixed order changes
2. drag snippet in `Snippet Cards` -> only snippet order changes
3. drag path in `Path Cards` -> only path order changes
4. restart app -> all three scopes restored correctly
5. search active -> drag/drop still inserts at correct anchor
6. group filter active -> drag/drop still inserts at correct anchor

## 14. Recommended implementation notes for Codex

1. Do not make `VisibleItemsModel` authoritative.
2. Do not teach `SnippetCardsController` how to move relative to a path card.
3. Do not overload one numeric `orderIndex` to represent both mixed and type-specific order.
4. Use a dedicated ordering layer and keep card payload repositories type-specific.
5. Prefer anchor-based reorder requests over raw index-based requests.
6. For first shipping version, full model reset after reorder is acceptable; optimize to row moves later only if needed.

## 15. Short answer

To support cross-type reorder without losing separate-view order, the app needs **one additional persistent ordering layer**, not a patch to the current per-type move functions.

The correct shape is:
- keep snippet data separate
- keep path data separate
- add independent persisted order scopes: `all`, `snippet`, `path`
- make `ShellController` build visible items from the active order scope
- make QML send reorder requests as `scope + moving card + anchor + placement`
