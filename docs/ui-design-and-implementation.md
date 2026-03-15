# Text Cards UI Specification

This document describes only the implemented UI. It is intended to be precise enough for another model to reconstruct the interface visually and behaviorally from the shipped QML.

## 1. Root Window

Source: [ui/qml/Main.qml](C:/Users/sky20/Documents/Cards/ui/qml/Main.qml)

- Root type: `ApplicationWindow`
- Fixed initial size: `1360 x 860`
- Title: `Text Cards`
- Root background fills the full window
- Background is a vertical gradient with 2 stops:
  - Dark mode:
    - top `#0f172a`
    - bottom `#020617`
  - Light mode:
    - top `#cbd5e1`
    - bottom `#94a3b8`

The window is divided vertically into 3 horizontal regions:

1. Top command bar: full width, height `64`, y-range `0..63`
2. Group filter bar: full width, height `56`, y-range `64..119`
3. Main content area: full width, remaining height `740`, y-range `120..859`

## 2. Shared Theme Constants

Source: [ui/qml/AppTheme.qml](C:/Users/sky20/Documents/Cards/ui/qml/AppTheme.qml)

### Radius values

- Button radius: `6`
- Input radius: `6`
- Card radius: `10`
- Dialog radius: `16`
- Full pill / circular radius: `999`

### Animation timing

- Standard hover color animation duration: `200 ms`
- Card reorder preview translation animation duration: `140 ms`
- Card position animation duration: `160 ms`
- Card press-down scale animation duration: `80 ms`
- Card hover/release scale animation duration: `160 ms`
- Group bar horizontal scroll animation duration: `150 ms`
- Toast auto-hide: `3200 ms`

### Dark theme colors

- App background top: `#0f172a`
- App background bottom: `#020617`
- Panel surface: `rgba(30, 41, 59, 0.95)`
- Card surface: `rgba(30, 41, 59, 0.50)`
- Raised surface: `rgba(51, 65, 85, 0.80)`
- Border: `rgba(255, 255, 255, 0.10)`
- Hover border: `rgba(255, 255, 255, 0.28)`
- Primary text: `#f8fafc`
- Muted text: `#94a3b8`
- Secondary button fill: `rgba(51, 65, 85, 0.50)`
- Secondary button hover fill: `rgba(125, 145, 170, 0.50)`
- Ghost fill: `rgba(255, 255, 255, 0.06)`
- Ghost hover fill: `rgba(255, 255, 255, 0.16)`
- Ghost border: `rgba(255, 255, 255, 0.24)`
- Danger hover soft fill: `rgba(239, 68, 68, 0.0625)`
- Danger default soft fill: `rgba(239, 68, 68, 0.15)`
- Danger text: `#fca5a5`

### Light theme colors

- App background top: `#cbd5e1`
- App background bottom: `#94a3b8`
- Panel surface: `rgba(203, 213, 225, 0.95)`
- Card surface: `rgba(226, 232, 240, 0.80)`
- Raised surface: `rgba(241, 245, 249, 0.90)`
- Border: `rgba(0, 0, 0, 0.15)`
- Hover border: `rgba(15, 23, 42, 0.26)`
- Primary text: `#0f172a`
- Muted text: `#475569`
- Secondary button fill: `rgba(255, 255, 255, 0.60)`
- Secondary button hover fill: `rgba(203, 208, 216, 0.85)`
- Ghost fill: `rgba(15, 23, 42, 0.05)`
- Ghost hover fill: `rgba(15, 23, 42, 0.10)`
- Ghost border: `rgba(15, 23, 42, 0.18)`
- Danger hover soft fill: `rgba(220, 38, 38, 0.05)`
- Danger default soft fill: `rgba(220, 38, 38, 0.10)`
- Danger text: `#b91c1c`

### Shared accent colors

- Primary action: `#3b82f6`
- Primary hover: `#3478ea`
- Card accent `blue`: `#3b82f6`
- Card accent `emerald`: `#10b981`
- Card accent `amber`: `#f59e0b`
- Card accent `rose`: `#f43f5e`
- Card accent `violet`: `#8b5cf6`
- Card accent fallback `slate`: `#64748b`

## 3. Top Command Bar

Source: [ui/qml/Main.qml](C:/Users/sky20/Documents/Cards/ui/qml/Main.qml)

### Container

- Position: `x = 0`, `y = 0`
- Size: `1360 x 64`
- Fill color:
  - dark: `rgba(30, 41, 59, 0.95)`
  - light: `rgba(203, 213, 225, 0.95)`
- Bottom border:
  - position: bottom edge of bar
  - height: `1`
  - color:
    - dark: `rgba(255, 255, 255, 0.10)`
    - light: `rgba(0, 0, 0, 0.15)`

### Internal layout

The bar content is a `RowLayout` filling the bar with:

- left margin `24`
- right margin `24`
- horizontal spacing `16`

This gives an internal content frame:

- left edge `x = 24`
- right edge `x = 1336`
- vertical span `y = 0..63`

### Child order from left to right

1. Title text
2. Fixed spacer item width `16`
3. Mode segment
4. Flexible spacer consuming remaining width
5. Search field
6. Theme toggle button
7. Add Card button

### Title text

- Text: `Text Cards`
- Font size: `18 px`
- Font weight: `Bold`
- Color:
  - dark: `#f8fafc`
  - light: `#0f172a`
- Positioning: left-aligned in row, vertically centered in the 64 px bar
- Width is content-driven, not fixed

### Mode segment

Source: [ui/qml/components/ModeSegment.qml](C:/Users/sky20/Documents/Cards/ui/qml/components/ModeSegment.qml)

- Fixed implicit size: `200 x 36`
- Outer background:
  - radius `6`
  - border width `1`
  - border color:
    - dark: `rgba(255, 255, 255, 0.10)`
    - light: `rgba(0, 0, 0, 0.15)`
  - fill:
    - dark: `rgba(51, 65, 85, 0.80)`
    - light: `rgba(241, 245, 249, 0.90)`
- Internal content margins: `3` on all sides
- Internal spacing between the 2 segments: `2`

This yields 2 equal-width segment buttons inside a 194 px inner width:

- inner width = `200 - 3 - 3 = 194`
- gap between segments = `2`
- each segment width = `(194 - 2) / 2 = 96`
- each segment height = `36 - 3 - 3 = 30`

Segment states:

- Selected segment fill:
  - dark: `rgba(30, 41, 59, 0.95)`
  - light: `rgba(203, 213, 225, 0.95)`
- Unselected hover fill:
  - dark: `rgba(125, 145, 170, 0.50)`
  - light: `rgba(203, 208, 216, 0.85)`
- Unselected idle fill: transparent
- Selected border width: `1`
- Selected text color:
  - dark: `#f8fafc`
  - light: `#0f172a`
- Unselected text color:
  - dark: `#94a3b8`
  - light: `#475569`
- Label font size: `13 px`
- Label weight: `Medium`

### Search field

- Preferred width: `260`
- Height is style-driven by `TextField`; background rectangle fills control bounds
- Placeholder text: `Search...`
- Text color:
  - dark: `#f8fafc`
  - light: `#0f172a`
- Placeholder color:
  - dark: `#94a3b8`
  - light: `#475569`
- Background:
  - radius `6`
  - border width `1`
  - border color:
    - dark: `rgba(255, 255, 255, 0.10)`
    - light: `rgba(0, 0, 0, 0.15)`
  - fill:
    - dark: `rgba(51, 65, 85, 0.80)`
    - light: `rgba(241, 245, 249, 0.90)`

### Theme toggle button and Add Card button

Source: [ui/qml/components/ToneButton.qml](C:/Users/sky20/Documents/Cards/ui/qml/components/ToneButton.qml)

Standard button metrics:

- Height: `36`
- Min width: `80`
- Actual width formula: `max(80, textWidth + 32)`
- Radius: `6`
- Font size: `13 px`
- Font weight: `Medium`

Theme toggle:

- Text is dynamic:
  - dark mode shows `Light`
  - light mode shows `Dark`
- Tone: `secondary`

Add Card:

- Text: `Add Card`
- Tone: `primary`

Standard tone colors:

- Secondary idle fill:
  - dark: `rgba(51, 65, 85, 0.50)`
  - light: `rgba(255, 255, 255, 0.60)`
- Secondary hover fill:
  - dark: `rgba(125, 145, 170, 0.50)`
  - light: `rgba(203, 208, 216, 0.85)`
- Secondary border idle:
  - dark: `rgba(255, 255, 255, 0.10)`
  - light: `rgba(0, 0, 0, 0.15)`
- Secondary border hover:
  - dark: `rgba(255, 255, 255, 0.28)`
  - light: `rgba(15, 23, 42, 0.26)`
- Secondary text:
  - dark: `#f8fafc`
  - light: `#0f172a`

Primary tone colors:

- Idle fill: `#3b82f6`
- Hover fill: `#3478ea`
- Border color: `#3b82f6`
- Text color: `#ffffff`

## 4. Group Filter Bar

Source: [ui/qml/Main.qml](C:/Users/sky20/Documents/Cards/ui/qml/Main.qml)

### Container

- Position: `x = 0`, `y = 64`
- Size: `1360 x 56`
- Fill:
  - dark: `rgba(30, 41, 59, 0.95)`
  - light: `rgba(203, 213, 225, 0.95)`
- Bottom border:
  - height: `1`
  - dark `rgba(255, 255, 255, 0.10)`
  - light `rgba(0, 0, 0, 0.15)`

### Internal layout

- Left margin: `24`
- Right margin: `24`
- Spacing between major children: `12`

Child order from left to right:

1. Horizontally scrollable group chip area
2. Left scroll button
3. Right scroll button
4. Manage Groups button

### Group chip scroll area

- Fills remaining width before the 3 right-side buttons
- Height fills the 56 px bar
- Content is clipped
- Horizontal scrolling only
- Wheel handler converts vertical wheel motion into horizontal movement

Inside the scroll area:

- Child row spacing: `8`
- Top padding: `12`
- Row height is tied to parent height
- Chips are vertically centered

### Group chip

Source: [ui/qml/components/GroupChip.qml](C:/Users/sky20/Documents/Cards/ui/qml/components/GroupChip.qml)

- Height: `32`
- Width formula: `max(72, textWidth + 24)`
- Shape: full pill (`radius 999`)
- Border width: `1`
- Font size: `13 px`
- Font weight: `Medium`

Inactive chip, dark mode:

- Fill idle: `rgba(51, 65, 85, 0.50)`
- Fill hover: `rgba(125, 145, 170, 0.50)`
- Border idle: `rgba(255, 255, 255, 0.10)`
- Border hover: `rgba(255, 255, 255, 0.28)`
- Text: `#f8fafc`

Inactive chip, light mode:

- Fill idle: `rgba(255, 255, 255, 0.60)`
- Fill hover: `rgba(203, 208, 216, 0.85)`
- Border idle: `rgba(0, 0, 0, 0.15)`
- Border hover: `rgba(15, 23, 42, 0.26)`
- Text: `#0f172a`

Active chip:

- Fill: `#3b82f6`
- Border: `#3b82f6`
- Text: `#ffffff`

### Scroll buttons

They are compact `ToneButton`s.

- Text: `<` and `>`
- Height: `28`
- Width explicitly forced to `32`
- Tone: `secondary`
- Radius: `6`
- Font size: `12 px`

### Manage Groups button

- Tone: `secondary`
- Compact mode: `true`
- Height: `28`
- Width formula: `max(40, textWidth + 20)`
- Label: `Manage Groups`

## 5. Main Content Area

Source: [ui/qml/Main.qml](C:/Users/sky20/Documents/Cards/ui/qml/Main.qml)

### Outer content frame

- Position: `x = 0`, `y = 120`
- Size: `1360 x 740`
- Transparent background

Inner `ColumnLayout`:

- fills full content area
- outer margins: `24` on all sides
- resulting usable frame:
  - x-range `24..1336`
  - y-range `144..836`
- vertical spacing between header text and scroll area: `14`

### Card count label

- Text: `<N> cards`
- Font size: `13 px`
- Color:
  - dark: `#94a3b8`
  - light: `#475569`
- Position: top-left of inner content frame

### ScrollView and grid

The `ScrollView` fills the remaining width and height below the count label.

The card layout is a `Grid` with:

- width equal to `cardsScroll.availableWidth`
- spacing: `14`
- column count formula:
  - `max(1, floor((width + 14) / (240 + 14)))`

At the default 1360 px window width, ignoring internal `ScrollView` chrome, the inner frame width is approximately `1312`. That yields:

- columns = `floor((1312 + 14) / 254) = floor(1326 / 254) = 5`

So the default layout is 5 columns.

With 5 columns:

- total tile width = `5 * 240 = 1200`
- total inter-column spacing = `4 * 14 = 56`
- total occupied width = `1256`
- unused horizontal slack inside the 1312 px frame = about `56`

The `Grid` is left-aligned; it does not center remaining slack.

## 6. Card Tile

Source: [ui/qml/components/CardTile.qml](C:/Users/sky20/Documents/Cards/ui/qml/components/CardTile.qml)

### Tile box

- Fixed size: `240 x 140`
- Shape radius: `10`
- Stacking order:
  - normal: `z = 0`
  - dragging: `z = 2`

### Base surface

- Full-tile background fill:
  - dark: `rgba(30, 41, 59, 0.50)`
  - light: `rgba(226, 232, 240, 0.80)`
- Dragging opacity: `0.84`
- Idle opacity: `1.0`

### Top accent strip

- Anchored to top, left, right
- Height: `6`
- Radius: `10`
- Fill color: selected card accent

The strip includes a second rectangle under it:

- anchored left/right/bottom
- height `10`
- same fill color

This visually rounds the strip into the card corners rather than leaving a hard 6 px band.

### Hover overlay

Full-tile overlay with:

- radius `10`
- border width `1`

Dark mode border colors:

- idle: accent color at `0.05 alpha`
- hover/drag: accent color at `0.15 alpha`

Light mode border colors:

- same alpha logic, same accent source

Hover tint overlay fill:

- dark mode: accent color at `0.02 alpha`
- light mode: accent color at `0.0125 alpha`

### Press and hover motion

- Pressed and not dragging:
  - scale `0.985`
- Hovered and not dragging:
  - scale `1.015`
  - inner card surface y offset `-3`
- Otherwise:
  - scale `1.0`
  - inner card surface y offset `0`

Animations:

- scale press in: `80 ms`, `OutQuad`
- scale release/hover: `160 ms`, `OutBack`
- hover lift y animation: `200 ms`, `OutCubic`
- x/y position animation when grid reflows: `160 ms`, `OutCubic`

### Click flash

Overlay rectangle fill is the accent color with animated opacity.

Animation sequence:

1. opacity `0.0 -> 0.16` in dark mode or `0.0 -> 0.10` in light mode over `70 ms`
2. opacity back to `0.0` over `170 ms`

### Tile internal content layout

The tile uses a `ColumnLayout` with:

- left margin `16`
- right margin `16`
- top margin `18`
- bottom margin `12`
- vertical spacing `6`

This yields a content box of:

- width `240 - 16 - 16 = 208`
- height `140 - 18 - 12 = 110`

### Title text

- Width: full content width
- Font size: `14 px`
- Weight: `DemiBold`
- Color:
  - dark: `#f8fafc`
  - light: `#0f172a`
- Wrap mode: word wrap
- Maximum line count: `2`
- Elide mode: right
- Line height: `1.2`

### Group text

- Visible only if group name is neither `All` nor empty
- Font size: `12 px`
- Color:
  - dark: `#94a3b8`
  - light: `#475569`
- Elide mode: right

### Footer controls

Footer row:

- width fills content box
- spacing `8`

Left:

- Drag button container sized to button implicit size

Middle:

- flexible spacer

Right:

- Edit button
- Delete button

Compact `ToneButton` metrics used here:

- Height `28`
- Width formula `max(40, textWidth + 20)`
- Font size `12 px`

Delete button uses tone `danger`:

- dark fill idle: `rgba(239, 68, 68, 0.15)`
- dark fill hover: `rgba(239, 68, 68, 0.0625)`
- dark text: `#fca5a5`
- light fill idle: `rgba(220, 38, 38, 0.10)`
- light fill hover: `rgba(220, 38, 38, 0.05)`
- light text: `#b91c1c`
- border width: `0`

### Tooltip

- Visible only when hovered and not dragging
- Delay before showing: `450 ms`
- Timeout: `6000 ms`
- Text content: full card snippet text

## 7. Drag and Reorder Visualization

Source: [ui/qml/Main.qml](C:/Users/sky20/Documents/Cards/ui/qml/Main.qml)

Each visible card delegate is wrapped in a `DropArea`.

### Grid step assumptions used by drag math

- Tile width: `240`
- Tile height: `140`
- Grid spacing: `14`
- Horizontal step: `240 + 14 = 254`
- Vertical step: `140 + 14 = 154`

### Drag insertion rule

During drag:

- pointer scene position is mapped into grid-local coordinates
- row index = `floor((y + 77) / 154)` because `stepY / 2 = 77`
- column index = `floor(x / 254)`
- insertion index = `row * columns + column`
- if pointer x exceeds grid width, insertion index becomes end of list

### Preview behavior

Non-dragged cards shift position by a computed translate transform:

- x offset = horizontal difference between current index and preview index multiplied by `254`
- y offset = row difference between current index and preview index multiplied by `154`

Those offsets animate over `140 ms` with `OutCubic`.

## 8. Card Editor Dialog

Source: [ui/qml/components/CardEditorDialog.qml](C:/Users/sky20/Documents/Cards/ui/qml/components/CardEditorDialog.qml)

### Dialog frame

- Size: `600 x 560`
- Modal: `true`
- Padding: `0`
- Centered on overlay by:
  - `x = round((parent.width - 600) / 2)`
  - `y = round((parent.height - 560) / 2)`

At default window size `1360 x 860`, the initial dialog position is:

- `x = round((1360 - 600) / 2) = 380`
- `y = round((860 - 560) / 2) = 150`

### Dialog background

- Radius: `16`
- Border width: `1`
- Border color:
  - dark: `rgba(255, 255, 255, 0.10)`
  - light: `rgba(0, 0, 0, 0.15)`
- Fill gradient:
  - dark top `#0f172a`, bottom `#020617`
  - light top `#cbd5e1`, bottom `#94a3b8`

The full background is draggable. Pointer delta is added directly to `root.x` and `root.y`.

### Internal layout

- Outer margins: `24`
- Inner content box: `552 x 512`
- Vertical spacing between major rows: `20`

Rows from top to bottom:

1. Header row
2. Card name field block
3. Group picker block
4. Snippet text block
5. Footer row

### Header row

- Full width
- Title text:
  - `Add Card` or `Edit Card`
  - font size `18 px`
  - weight `DemiBold`
  - color:
    - dark `#f8fafc`
    - light `#0f172a`

### Label styling inside dialog

All field labels use:

- font size `12 px`
- weight `Medium`
- color:
  - dark `#f8fafc`
  - light `#0f172a`

Block-internal label-to-field spacing: `6`

### Card name field

- Width: full content width `552`
- Background:
  - radius `6`
  - border width `1`
  - border color:
    - dark `rgba(255, 255, 255, 0.10)`
    - light `rgba(0, 0, 0, 0.15)`
  - fill:
    - dark `rgba(51, 65, 85, 0.80)`
    - light `rgba(241, 245, 249, 0.90)`

### Group picker area

- Width: full content width `552`
- Preferred height formula: `min(110, max(36, groupFlow.implicitHeight))`
- Maximum height: `110`
- Clip enabled
- Layout type: `Flow`
- Group chip spacing: `8`
- Only non-`all` groups appear here

### Snippet text area

- Width: full content width `552`
- Fills remaining vertical space between group picker and footer
- Wrap mode: enabled
- Background styling same as the name field

### Footer row

Left:

- `ColorPickerRow`

Center:

- flexible spacer

Right:

- `Cancel` button, tone `ghost`
- `Save Card` button, tone `primary`

Standard full-size button metrics:

- height `36`
- width formula `max(80, textWidth + 32)`

## 9. Color Picker Row

Source: [ui/qml/components/ColorPickerRow.qml](C:/Users/sky20/Documents/Cards/ui/qml/components/ColorPickerRow.qml)

- Layout: `RowLayout`
- Spacing: `12`
- Number of swatches: `6`
- Swatch colors, left to right:
  - `slate`
  - `blue`
  - `emerald`
  - `amber`
  - `rose`
  - `violet`

Each swatch button:

- Size: `32 x 32`
- Shape: full circle
- Fill: exact accent color
- Border:
  - selected width `2`
  - unselected width `1`
  - selected border color:
    - dark `#ffffff`
    - light `#0f172a`
  - unselected border color `rgba(0, 0, 0, 0.10)`

## 10. Group Manager Dialog

Source: [ui/qml/components/GroupManagerDialog.qml](C:/Users/sky20/Documents/Cards/ui/qml/components/GroupManagerDialog.qml)

### Dialog frame

- Size: `520 x 560`
- Modal: `true`
- Padding: `0`
- Centered on overlay by:
  - `x = round((parent.width - 520) / 2)`
  - `y = round((parent.height - 560) / 2)`

At default window size:

- `x = round((1360 - 520) / 2) = 420`
- `y = round((860 - 560) / 2) = 150`

Background styling matches the card editor dialog:

- radius `16`
- border width `1`
- same dark/light border colors
- same dark/light background gradient
- full-surface drag support

### Internal layout

- Outer margins: `24`
- Inner content box: `472 x 512`
- Vertical spacing between blocks: `20`

Rows:

1. Header row
2. Add-group block
3. Divider line
4. Scrollable group list

### Header row

- Title: `Manage Groups`
- Title font: `18 px`, `DemiBold`
- Close button:
  - tone `ghost`
  - full-size metrics

### Add-group block

- Block spacing: `6`
- Input/button row spacing: `8`

Text field:

- fills remaining width
- placeholder `Group name...`
- same styling as other text fields

Add button:

- tone `primary`
- full-size metrics

### Divider line

- Width: full content width `472`
- Height: `1`
- Color:
  - dark `rgba(255, 255, 255, 0.10)`
  - light `rgba(0, 0, 0, 0.15)`

### Group list row card

Each group entry is a rounded rectangle:

- Height: `52`
- Width: full available list width
- Radius: `10`
- Border width: `1`
- Border color:
  - dark `rgba(255, 255, 255, 0.10)`
  - light `rgba(0, 0, 0, 0.15)`
- Fill:
  - dark `rgba(51, 65, 85, 0.80)`
  - light `rgba(241, 245, 249, 0.90)`

Internal row layout:

- margins `12`
- spacing `12`

Contents from left to right:

1. Name label or edit field
2. Rename/Save compact button
3. Delete/Cancel compact button

Name label:

- font size `14 px`
- weight `Medium`
- color:
  - dark `#f8fafc`
  - light `#0f172a`

Inline edit field:

- fill:
  - dark `rgba(30, 41, 59, 0.95)`
  - light `rgba(203, 213, 225, 0.95)`
- border:
  - dark active border `#3b82f6`
  - light border `rgba(0, 0, 0, 0.15)`
- radius `6`

List scrollbar:

- width `6`
- thumb radius `3`
- thumb color:
  - dark `#94a3b8`
  - light `#475569`
- thumb opacity:
  - pressed `0.8`
  - when scrollable but idle `0.3`
  - no overflow `0.0`

## 11. Toast

Source: [ui/qml/components/UndoToast.qml](C:/Users/sky20/Documents/Cards/ui/qml/components/UndoToast.qml)

### Position

The popup is anchored by formula, not fixed width:

- `x = parent.width - width - 24`
- `y = parent.height - height - 24`

So it always sits `24 px` from the right and bottom edges of the overlay.

### Container

- Shape radius: `10`
- Border width: `1`
- Outer border color:
  - dark `rgba(255, 255, 255, 0.10)`
  - light `rgba(0, 0, 0, 0.15)`
- Fill:
  - dark `rgba(51, 65, 85, 0.80)`
  - light `rgba(241, 245, 249, 0.90)`
- Additional inner border:
  - width `1`
  - color `rgba(0, 0, 0, 0.10)`

### Internal layout

- content margins `12`
- horizontal spacing `16`

Child order from left to right:

1. success icon box
2. title/subtitle column
3. fixed spacer width `8`
4. Undo button
5. close button

### Success icon box

- Size `32 x 32`
- Radius `6`
- Fill:
  - dark `rgba(16, 185, 129, 0.20)`
  - light `rgba(16, 185, 129, 0.15)`
- Border width `1`
- Border:
  - dark `rgba(16, 185, 129, 0.50)`
  - light `rgba(16, 185, 129, 0.30)`

Checkmark:

- character `鉁揱
- font size `16`
- bold
- color:
  - dark `#34d399`
  - light `#059669`

### Text

Title:

- font size `14 px`
- weight `Medium`
- color:
  - dark `#f8fafc`
  - light `#0f172a`

Subtitle:

- font size `12 px`
- color:
  - dark `#94a3b8`
  - light `#475569`
- hidden if empty

### Buttons

Undo button:

- compact secondary button
- height `28`
- width formula `max(40, textWidth + 20)`

Close button:

- compact ghost button
- height `28`
- width explicitly set to `32`
- text character `鉁昤

## 12. Interaction Behavior Summary

### Global

- Dark/light theme switch updates all colors immediately through bindings
- Overlays appear on top of the window content
- Dialogs are draggable by grabbing any point on the dialog background

### Top bar

- Search field updates filtering on every text change, no debounce
- Mode segment toggles between `Copy` and `Paste`
- Theme button flips mode immediately
- Add Card opens the centered card editor dialog

### Group bar

- Clicking a chip makes it active and recolors it to blue
- Mouse wheel over the chip strip scrolls horizontally
- `<` and `>` buttons animate the chip strip by `200 px` per click
- Manage Groups opens the group dialog

### Card grid

- Hovering a tile:
  - increases tile scale to `1.015`
  - shifts inner card surface upward by `3 px`
  - shows subtle accent tint and stronger accent border
- Pressing a tile:
  - scales tile to `0.985`
- Clicking a tile:
  - runs click flash animation
  - activates copy/paste action
- Hover tooltip appears after `450 ms`

### Dragging a card

- Drag starts only from the `Drag` button region
- Cursor changes:
  - idle over drag handle: open hand
  - while pressed: closed hand
- Dragged tile moves freely
- Other tiles animate into preview positions
- Releasing commits reorder and snaps dragged tile local x/y back to `0`

### Dialog actions

- Card editor `Cancel` closes dialog without saving
- Card editor `Save Card` closes dialog immediately after emitting save payload
- Group manager `Add` creates group if trimmed text is non-empty
- Group row `Rename` enters inline edit mode
- Group row `Save` commits rename if trimmed text is non-empty
- Group row `Delete` deletes group when not editing
- Group row `Cancel` exits edit mode when editing

### Toast

- Toast appears in bottom-right corner
- Dismisses automatically after `3200 ms`
- `Undo` sends undo action
- `鉁昤 closes the popup visually
