# CardHQ Unified UI/UX Specification

This document provides exact geometry, layout, behavioral specifications, and the complete color palette for the CardHQ application. It merges the features and spatial logic of Text Cards and NexusPath into a single responsive interface.

## 1. Window-Level Geometry

* **Root window minimum size:** `900 x 600`
* **Initial size:** `1360 x 860`
* **Root Layout:** 2-column layout.
    * Column `0` (Sidebar): fixed width `240`, spans `y = 0..bottom`.
    * Column `1` (Main Workspace): flexible width, spans remaining x-space.
        * Row `0` (Header): height `64`.
        * Row `1` (Card Grid): height `available - 64`.

## 2. Complete Color Palette & Shared Theme Constants

### Shared Constants
* **Border Radius:** Button `6`, Input `6`, Card `10`, Dialog `16`, Full Pill/Circular `999`.
* **Shared Accents:** * Primary Action/Blue: `#3b82f6`
    * Emerald: `#10b981`
    * Amber: `#f59e0b`
    * Rose: `#f43f5e`
    * Violet: `#8b5cf6`
    * Slate: `#64748b`

### Dark Theme Palette
* **App Background Gradient:** Top `#0f172a`, Bottom `#020617`
* **Panel Surface (Sidebar/Header/Dialogs):** `rgba(30, 41, 59, 0.95)`
* **Card Background:** `#202B34`
* **Card Hover Background:** `#26333D`
* **Card Pressed Background:** `rgba(49, 59, 68, 1.0)`
* **Primary Text:** `#f8fafc`
* **Secondary Text / Muted:** `#94a3b8`
* **Border Default:** `rgba(255, 255, 255, 0.10)`
* **Border Strong:** `#34424F`
* **Button Fill (Secondary):** `rgba(51, 65, 85, 0.50)`
* **Button Hover (Secondary):** `rgba(125, 145, 170, 0.50)`
* **Danger Button Fill:** `rgba(239, 68, 68, 0.15)`
* **Danger Text:** `#fca5a5`

### Light Theme Palette
* **App Background Gradient:** Top `#cbd5e1`, Bottom `#94a3b8`
* **Panel Surface (Sidebar/Header/Dialogs):** `rgba(203, 213, 225, 0.95)`
* **Card Background:** `#FFFFFF`
* **Card Hover Background:** `#F5F8FC`
* **Card Pressed Background:** `rgba(236, 237, 238, 1.0)`
* **Primary Text:** `#0f172a`
* **Secondary Text / Muted:** `#475569`
* **Border Default:** `rgba(0, 0, 0, 0.15)`
* **Border Strong:** `#D6DDE6`
* **Button Fill (Secondary):** `rgba(255, 255, 255, 0.60)`
* **Button Hover (Secondary):** `rgba(203, 208, 216, 0.85)`
* **Danger Button Fill:** `rgba(220, 38, 38, 0.10)`
* **Danger Text:** `#b91c1c`

## 3. Sidebar (Left Navigation)

* **Container:** `x = 0`, `y = 0`, `width = 240`, `height = parent.height`.
* **Fill:** Panel Surface. Right border width `1`.
* **Internal Padding:** `x = 16`, `y = 20`.
* **Title Block:**
    * Text: `CardHQ`
    * Font: `18 px`, `Bold`
    * Position: `y = 20`, left aligned.
* **Views Menu (y = 70):**
    * Vertical list, spacing `4`.
    * Items: `All Items`, `Snippet Cards`, `Path Cards`.
    * Item size: `208 x 36`. Radius `6`.
    * Selected fill: `rgba(59, 130, 246, 0.15)`. Selected text: `#3b82f6`.
* **Groups Menu (y = 220):**
    * Header: `GROUPS`, font `11 px`, text `Secondary Text`, top margin `24`, bottom margin `12`.
    * List items: Vertical list, spacing `4`.
    * Item size: `208 x 32`.
    * Add Group Button: Text `+ New Group`, tone `ghost`.

## 4. Top Header Bar

* **Container:** `x = 240`, `y = 0`, `width = parent.width - 240`, `height = 64`.
* **Internal Layout:** `RowLayout`, left margin `24`, right margin `24`, spacing `12`.
* **Search Field:**
    * Preferred width: `320`.
    * Height: `36`.
    * Placeholder: `Search snippets & paths...`
    * Radius: `6`.
    * Layout: Left-aligned in the flexible space.
* **Action Block (Right-aligned):**
    * Spacing: `8`.
    * `Pin Toggle`: Width `36`, Height `36`, tone `secondary`. Text/Icon: `📌`. Selected border/fill `#3b82f6`. Toggles always-on-top window property.
    * `+ Add Card`: Tone `primary`, Height `36`, implicit width `max(80, textWidth + 32)`.
    * `Setup (Gear)`: Width `36`, Height `36`, tone `secondary`. Text/Icon: `⚙`.

## 5. Main Content Area & Grid

* **Viewport:** `x = 240`, `y = 64`, `width = parent.width - 240`, `height = parent.height - 64`.
* **Grid Layout:**
    * Left/Right Margins: `24`.
    * Top/Bottom Margins: `24`.
    * Grid Spacing (X and Y): `14`.
    * Columns: `floor((availableWidth + 14) / (250 + 14))`. Base card width `250`.

## 6. Card Tile Base Geometry

* **Tile Size:** `250 x 146` (Fixed height `146`).
* **Shape:** Radius `10`.
* **Top Accent Bar:** Height `5`, width `100%`, flush to top. Fill: `card.accent_color`.
* **Internal Grid:**
    * Top/Bottom padding: `12`.
    * Left/Right padding: `14`.
* **Row 0 (Top Row):** y = `12` (below accent).
    * Left: `Alias` label. Font `15 px`, `Bold`. Max width `160`, elide right.
    * Right: `Move` drag button. Width `44`, Height `24`. Font `11 px`. Anchored top-right.
* **Row 1 (Body):** y = `42`.
    * Width: full internal width `222`.
    * Height: `44`.
    * Font `12 px`, `Secondary Text`. Max 2 lines. Word wrap.
* **Row 2 (Footer):** y = `94`.
    * Layout: Full internal width `222`, Height `28`.
    * Right-aligned block: `Edit` button, `Delete` button. Spacing `4`. Width `46`, Height `26`. Font `11 px`. `Delete` uses `Danger` palette.
    * Left-aligned block: Reserved for type-specific primary action.

## 7. Snippet Card Specifics

* **Body Content:** Displays the first 2 lines of the snippet text.
* **Primary Action (Footer Left):**
    * Button: `Copy`.
    * Width: `54`, Height `26`.
    * Tone: Secondary Button Palette.
* **Click Surface Interaction:** Clicking the main card surface executes the `Copy` action and triggers the `170 ms` click flash overlay.

## 8. Path Card Specifics

* **Body Content:** Displays the filesystem target path.
* **Primary Action (Footer Left):**
    * Button: `Open`.
    * Width: `54`, Height `26`.
    * Tone: Secondary Button Palette.
* **Click Surface Interaction:** Clicking the main card surface opens Explorer for folder targets and shell-opens file targets. Cursor is `hand2`.
* **Icon Behavior:**
    * Directory target: folder icon.
    * File target: shell-derived file/app icon.
    * Missing/inaccessible target: warning/broken-target fallback icon.

## 9. Setup Dialog

* **Frame:** Size `480 x 400`. Modal `true`. Centered `x = round((parent.width - 480) / 2)`, `y = round((parent.height - 400) / 2)`.
* **Background:** Radius `16`, Border `1`.
* **Internal Layout:** Margins `24`, vertical spacing `20`.
* **Header:** Text `Settings`, Font `18 px`, `DemiBold`. Close button top-right `[✕]`.
* **Section 1: Data Management:**
    * Label: `DATA MANAGEMENT`, Font `11 px`, `Secondary Text`.
    * Layout: `RowLayout`, spacing `12`.
    * Button `Export Data`: Tone `secondary`, Height `32`, flexible width.
    * Button `Import Data`: Tone `secondary`, Height `32`, flexible width.
* **Section 2: Window Behavior:**
    * Label: `WINDOW BEHAVIOR`.
    * Checkbox: `Close to system tray`. Height `24`.
    * Checkbox: `Minimize to system tray`. Height `24`.
    * Tray icon context menu provides `Open` and `Exit`.
* **Section 3: Appearance:**
    * Label: `APPEARANCE`.
    * OptionMenu: `Theme` (`System Default`, `Dark`, `Light`). Width `180`, Height `32`.
* **Footer:** Absolute bottom right `y = 344`. 
    * Buttons `Cancel` and `Save`, Height `32`, Width `84`, spacing `8`. 
    * Keyboard `Enter` triggers save, `Escape` closes.

## 10. Unified Add/Edit Card Dialog

* **Dialog Frame:**
  * Size: `600 x 560`.
  * Modal: `true`.
  * Position: Centered dynamically using `x = round((parent.width - 600) / 2)` and `y = round((parent.height - 560) / 2)`.
  * Background: Radius `16`, Border width `1`, full surface draggable.
* **Internal Layout:**
  * Outer margins: `24`.
  * Vertical spacing between blocks: `20`.
* **Components:**
  * **Header:** Title `Add Card` or `Edit Card`, Font size `18 px`, Weight `DemiBold`.
  * **Type Segment:** Repurposed `ModeSegment` to toggle Snippet/Path modes. Implicit size `200 x 36`.
  * **Name Field:** Width `552`, Radius `6`, Border width `1`.
  * **Group Picker:** Layout `Flow`, spacing `8`. Max height `110`, clip enabled.
  * **Content Block:** * If Snippet: Wrap mode enabled multi-line text area.
    * If Path: Single line input with `Browse File` and `Browse Folder` buttons.
  * **Validation Text:** Renders below the content block without overlapping the browse actions.
  * **Footer:** Contains a `ColorPickerRow` (spacing `12`, circular swatches `32 x 32`) on the left, and `Cancel` (ghost tone) and `Save Card` (primary tone) buttons on the right.

## 11. Group Manager Dialog

* **Dialog Frame:**
  * Size: `520 x 560`.
  * Modal: `true`.
  * Position: Centered `x = round((parent.width - 520) / 2)`, `y = round((parent.height - 560) / 2)`.
  * Background: Radius `16`, Border `1`, draggable.
* **Internal Layout:**
  * Outer margins: `24`.
  * Vertical spacing between blocks: `20`.
* **Header Row:**
  * Title: `Manage Groups`, Font `18 px`, `DemiBold`.
  * Close button: Tone `ghost`.
* **Add-Group Block:**
  * Input/button row spacing: `8`.
  * Text field: Placeholder `Group name...`, fills remaining width.
  * Add button: Tone `primary`, full-size metrics. Creates group if trimmed text is non-empty.
* **Divider Line:**
  * Width `472`, Height `1`.
* **Group List Row Card:**
  * Height: `52`, Radius `10`, Border width `1`.
  * Internal layout margins `12`, spacing `12`.
  * Default State: Name label (Font `14 px`, `Medium`), `Rename` button, `Delete` button.
  * Inline Edit State: Active border `#3b82f6`. Buttons change to `Save` (commits rename) and `Cancel` (exits edit mode).

## 12. Success / Undo Toast

* **Position:**
  * Formula anchored: `x = parent.width - width - 24`, `y = parent.height - height - 24`.
* **Container:**
  * Shape radius: `10`, Border width `1`.
  * Additional inner border width `1`.
* **Internal Layout:**
  * Content margins `12`, horizontal spacing `16`.
  * Success Icon: Size `32 x 32`, Radius `6`. Contains bold `✓` checkmark, font size `16`.
  * Text: Title font `14 px` `Medium`; Subtitle font `12 px` (hidden if empty).
  * Action Buttons: `Undo` (compact secondary, height `28`), Close `✕` (compact ghost, explicitly `32 px` wide).
* **Behavior:**
  * Dismisses automatically after `3200 ms`.
  * `Undo` appears only for card deletion toasts.
