# CardHQ Component Behavior & Interaction Specification

This document details the functional intentions, expected behaviors, and interaction models for every UI component in the CardHQ application. It serves as the behavioral companion to the geometry and color specifications, synthesizing interaction logic from Text Cards and NexusPath.

## 1. Root Window & Global Behavior

* **Intention:** Provide a stable, responsive canvas that manages global application state, window resizing, and theme propagation.
* **Expected Behavior:** * The window uses a 2-column layout that gracefully handles horizontal resizing by expanding the main workspace column while keeping the sidebar fixed at 240px.
  * Changing the theme in settings triggers an immediate re-evaluation of all color bindings across the application.
* **Interactions:**
  * Dialog overlays block interaction with the root window (modal behavior).
  * Dialog backgrounds are draggable; clicking and dragging any empty space on a dialog moves it relative to the root window.

## 2. Sidebar (Left Navigation)

* **Intention:** Serve as the persistent primary navigation for filtering the visible dataset without consuming vertical workspace.
* **Views Menu Behavior:**
  * Contains system-level filters: `All Items`, `Snippet Cards`, `Path Cards`.
  * **Interaction:** Clicking an item immediately applies a type-filter to the main grid. The clicked item adopts the selected visual state (`rgba(59, 130, 246, 0.15)` fill).
* **Groups Menu Behavior:**
  * Renders a vertically scrollable list of user-defined groups.
  * **Interaction:** Clicking a group chip highlights it and filters the main grid to show only cards tagged with that group.
* **Add Group Button:**
  * **Interaction:** Clicking `+ New Group` opens the Group Manager Dialog, automatically focusing the "Add group" text field.

## 3. Top Header Bar

* **Intention:** House global search, window management, and primary creation actions.
* **Search Field Behavior:**
  * **Interaction:** Typing into the field immediately filters the grid data based on Alias/Name or Content/Path. Updates occur on text change with no debounce.
* **Pin Toggle Behavior:**
  * **Intention:** Allow the app to function as a persistent reference tool above other windows.
  * **Interaction:** Clicking toggles the OS-level `always-on-top` window flag. Visually toggles between a secondary outline and a filled primary accent state.
* **Add Card Button Behavior:**
  * **Interaction:** Opens the Add/Edit Card Dialog in "creation" mode.
* **Setup (Gear) Button Behavior:**
  * **Interaction:** Opens the Setup Dialog modal.

## 4. Main Content Area & Grid

* **Intention:** Display the currently filtered subset of cards in an optimized, space-filling manner.
* **Expected Behavior:**
  * The grid calculates its column count dynamically: `floor((availableWidth + 14) / (250 + 14))`. Relayout occurs automatically on window resize.
  * Card count label at the bottom updates instantly when the dataset is filtered or modified.
* **Drag and Reorder Interaction:**
  * Dragging a card triggers a preview where non-dragged cards physically shift using a computed translation transform over `140 ms` to make space.
  * Releasing the mouse commits the new index position.

## 5. Card Tiles (Base Shared Component)

* **Intention:** Serve as the interactive atomic unit for a specific piece of data.
* **Hover & Press Behaviors:**
  * **Hover:** Cursor enters the tile surface. The tile scales to `1.015`, shifts Y by `-3 px` (duration `200 ms`), and the border opacity increases.
  * **Press:** Mouse button pressed down. The tile scales to `0.985` (duration `80 ms`).
* **Drag Handle (Top Right) Interaction:**
  * Hovering changes cursor to open hand; pressing changes to closed hand. Captures mouse events strictly for reordering, preventing card execution clicks.
* **Edit/Delete Button Interactions:**
  * **Edit:** Opens the Add/Edit Card Dialog populated with the card's existing data payload.
  * **Delete:** Instantly removes the card from the UI and backend, and spawns an Undo Toast notification.

## 6. Snippet Card Specifics

* **Intention:** Quick retrieval and copying of saved text blocks.
* **Expected Behavior:** Displays up to 2 lines of the snippet with an ellipsis for overflow.
* **Execution Interaction:**
  * Clicking the `Copy` footer button OR anywhere on the main card surface copies the text to the OS clipboard.
  * Triggers a visual click flash overlay (`70 ms` fade in, `170 ms` fade out).
  * Spawns a Success Toast notification saying "Snippet copied to clipboard!".

## 7. Path Card Specifics

* **Intention:** Quick navigation to filesystem targets including folders and files.
* **Expected Behavior:** Displays the raw target path string, wrapping to 2 lines.
* **Execution Interaction:**
  * Clicking the `Open` footer button OR anywhere on the main card surface opens Explorer for folder targets and shell-opens file targets.
  * Cursor displays as `hand2` when hovering over a valid path target.
* **Visual Interaction:**
  * Folder targets render with folder identity.
  * File targets render a shell-derived icon.
  * Missing or inaccessible targets render warning/broken-target state and fail with an error toast on activation.

## 8. Add/Edit Card Dialog

* **Intention:** Provide a unified form for creating and modifying both card types without needing separate dialog structures.
* **Type Segment Interaction:**
  * Clicking `Snippet Card` reveals the multi-line text area for snippet entry.
  * Clicking `Path Card` replaces the text area with a single-line input and `Browse File` plus `Browse Folder` actions.
  * When editing an existing card, changing the type converts the card instead of forcing a manual recreate flow.
* **Color Picker Interaction:**
  * Clicking one of the 6 circular swatches applies a `2 px` selected border. This sets the `accent_color` property for the card.
* **Save/Cancel Behavior:**
  * **Save:** Validates inputs (e.g., ensures Name is not empty). Closes the dialog and commits data. Triggerable via `Enter` key.
  * **Cancel:** Closes the dialog discarding all changes. Triggerable via `Escape` key.

## 9. Group Manager Dialog

* **Intention:** Centralized CRUD (Create, Read, Update, Delete) interface for organizational tags.
* **Creation Behavior:**
  * Typing into the top text field and pressing `Enter` or clicking `Add` creates a new group if the trimmed text is not empty.
* **Inline Edit Interaction:**
  * Clicking `Rename` on a group row transitions the text label into a focused `LineEdit` field.
  * Buttons change to `Save` and `Cancel`. Clicking `Save` commits the rename; `Cancel` aborts back to the label state.
* **Deletion Behavior:**
  * Clicking `Delete` immediately removes the group tag from the system. Cards holding only this group tag revert to `General`.

## 10. Setup Dialog

* **Intention:** Manage application lifecycle behavior and perform data backups.
* **Data Management Interaction:**
  * **Export:** Triggers an OS save dialog to write all cards, groups, and settings to a JSON file.
  * **Import:** Triggers an OS open dialog to read a JSON file, prompting the user before overwriting existing data.
* **Window Behavior Interaction:**
  * **Close to tray / Minimize to tray:** Toggling these checkboxes immediately updates the intercept logic for OS-level window close/minimize events.
  * The tray icon exposes a right-click menu with `Open` and `Exit`.
* **Appearance Interaction:**
  * Selecting from the OptionMenu (`System Default`, `Dark`, `Light`) immediately propagates the selected theme constants across all UI components.

## 11. Success / Undo Toast

* **Intention:** Provide non-blocking, transient feedback for user actions, with a safety net for destructive commands.
* **Expected Behavior:**
  * Renders dynamically at the bottom right corner of the root window (`24 px` offset).
  * Auto-dismisses completely after `3200 ms` if not interacted with.
* **Interactions:**
  * **Undo Button:** If triggered by a card delete action, clicking `Undo` executes the inverse payload to restore the item, immediately dismissing the toast.
  * **Close (✕) Button:** Dismisses the popup visually before the timeout without triggering undo.
