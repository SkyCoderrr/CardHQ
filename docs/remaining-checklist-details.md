# Remaining Checklist Details

This document explains the remaining major checklist items after the current reconstruction work.

## 1. Deepen the New `domain / application / infrastructure / presentation` Split

### Current state

The source tree has now been reorganized into the target top-level layers:

- `src/domain`
- `src/application`
- `src/infrastructure`
- `src/presentation`

That structural split is now in place, but there is still architectural cleanup left inside those layers.

### What still remains inside this item

- define explicit application-layer ports/interfaces instead of depending directly on concrete infrastructure classes
- move more orchestration logic out of stores into narrower use-case classes
- reduce `ShellController` further so it acts only as a presentation coordinator
- tighten dependency direction so presentation depends on application contracts rather than concrete implementations wherever possible

### Why it still matters

- improves test isolation
- makes infrastructure replacement easier
- reduces coupling between presentation and backend implementation details

## 2. Make Path Accessibility/Validation Asynchronous

### Current state

Done.

Path checks now return last-known values immediately, run background probes through `PathAccessibilityCache`, and patch only affected rows in `VisibleItemsModel` when results arrive.

## 3. Debounce Settings Persistence

### Current state

Window geometry writes are already debounced through `WindowStatePersistenceCoordinator`.
Settings persistence is still immediate when settings are saved.

### Problem

This is not the biggest current bottleneck, but it is still inconsistent with the more careful persistence model now used elsewhere.

### Target

- centralize settings persistence scheduling
- optionally support staged save/apply flows more cleanly

### Why it matters

- keeps persistence strategy consistent
- makes future live settings changes safer
- reduces unnecessary writes if settings become more dynamic

## Recommended Order

Recommended next sequence:

1. Debounced settings persistence
2. Deepen the new layer split with ports/use-case extraction

Reasoning:

- The top-level layer reorganization and async path checks are now done.
- Settings debounce is the last checklist item with clear backend value and low risk.
- Deeper contract extraction inside the new layers is still useful, but it is a second-phase architecture cleanup rather than the next broad checklist milestone.
