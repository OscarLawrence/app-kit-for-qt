# Design system

Start with Qt Quick Controls **Basic** as a predictable cross-platform base. Use Controls for interaction, focus, accessible roles and state; make the window, layout and palette distinctive with a restrained neutral surface, one accent and clear hierarchy. Use native dialogs whenever Qt's platform support provides them. Use a standard control directly until the kit can remove real duplication.

Counter applies typed `Theme` colors and spacing through `NativeAppKit.Controls.ThemedWindow`. It keeps its tally layout and keyboard-focus outline at the app layer and uses a stock Basic button for interaction. See the [inspected layouts](DEVELOPMENT.md#milestone-3-verification).

Focus applies the same tokens to a timer layout with visible enabled/disabled control palettes, focus rings for buttons and SpinBoxes, accessible names, live light/dark theme updates and in-app completion that remains visible regardless of notification availability. See [Milestone 6 verification](DEVELOPMENT.md#milestone-6-verification).

Markdown uses a themed split source/preview at wide widths and distinct
Editor/Preview controls at compact widths. Find keeps a visible source
selection even while the field has focus. Save errors appear above the
document, and Cancel initially takes focus in the unsaved-changes dialog.
See [Milestone 7 captures](DEVELOPMENT.md#markdown-build-tests-and-captures).

Image Converter keeps Open, Convert/Retry, Cancel, a progress bar, format,
quality, size bounds and output-folder controls visible above an input list
and split preview. Below 480 logical pixels it switches between Files and
Preview. Failed rows pair text with error color, preview loads are skipped
when the probe fails, and compact SpinBox widths keep values visible. See
[Milestone 8 captures](DEVELOPMENT.md#milestone-8-verification).

Desktop and future mobile views share color, typography, spacing and
interaction semantics. Use width available to the content to choose layouts;
keep primary actions visible and reachable without hover, right click, drag
and drop or a hardware keyboard. The current 36-logical-pixel desktop control
minimum is not a mobile touch target. Introduce comfortable touch hit areas
and adaptive navigation when mobile workflows demonstrate reuse. Use desktop
compact layouts to check reflow during reference-app development; use real
devices later to verify safe areas, font scaling, touch and keyboard behavior.
See the [mobile assessment](MOBILE_COMPATIBILITY.md).

`ThemedWindow` sizes and draws mobile windows edge to edge. `AdaptivePage`
scrolls content that does not fit and keeps the text cursor above the
keyboard; `AdaptivePanes` shows two views side by side or behind tabs.
`Theme.metrics.touchTarget` is 48 on mobile and 36 on desktop. On mobile the
system text size multiplies the app's text factor, up to 1.75. Give popups
translated button labels: Qt's standard buttons have no app catalog.

## Token contract (Milestone 3)

| Group | Initial roles |
|---|---|
| Color | `background`, `surface`, `foreground`, `mutedForeground`, `border`, `accent`, `accentForeground`, `focus`, `selection`, `selectionForeground` |
| Status | `success`, `warning`, `error`; accompany color with text or an accessible label |
| Type | System UI family by default, body/secondary/title sizes, scalable through an app text-size factor where needed |
| Layout | Start with spacing 4/8/12/16/24/32 logical px, small/normal radius 4/8, ordinary control minimum height 36; evaluate at large text instead of clipping to a fixed height |

Use logical units and Qt's high-DPI behavior. `Theme` notifies separately for color and type-scale changes; the window inherits the system UI font family. Auto applies the Omarchy palette only when it has an opaque, readable foreground/background pair. Otherwise Auto and System use paired kit defaults for the Qt color scheme. An unknown Qt scheme uses dark when the application palette has a dark window with light text, and light otherwise. Explicit Light and Dark use their respective kit defaults. Custom validates the app's token overrides against one fallback variant; Counter supplies a purple accent over the light variant. The resolver checks text and focus/boundary contrast, substitutes defaults or derived colors for unsuitable roles and picks readable ink on accent and selection fills.

The Omarchy adapter reads `~/.local/state/omarchy/current/theme/colors.toml` and the first line of `$XDG_CONFIG_HOME/omarchy/language` (`~/.config/omarchy/language` by default; `OMARCHY_LANGUAGE_FILE` can override it). It accepts a palette subset: six-digit hex with optional quotes and comments, common aliases, `mode`/`theme_type`, and the `light.mode` marker. Watches include `theme.generation`, lexical parents and symlink targets so swaps and atomic replacements trigger re-reads. Theme and language are independent; choosing System or a fixed palette still lets Omarchy supply the language if integration is enabled.

## Counter preferences

Counter reads `preferences.ini` in its `QStandardPaths::AppConfigLocation` at launch. On Linux that is usually `~/.config/Native App Kit/counter/preferences.ini`. Missing or invalid values use defaults. The kit's `PreferenceStore` also provides checked atomic updates for consumers that expose settings editing.

```ini
[appearance]
theme=auto
textScale=1

[integration]
omarchy=true

[interface]
language=
```

`theme` accepts `auto`, `system`, `light`, `dark` and `custom`. `textScale` accepts `0.85`–`1.75`. Set `omarchy=false` to disable both Omarchy inputs. A language tag such as `de` or `ar` overrides the desktop's language; when empty, the kit checks the enabled Omarchy file, then the system's UI language list. Qt Linguist catalogs are embedded when the build has LinguistTools. Missing translations display source text. The window mirrors for the selected RTL language; number formatting continues to use the regional locale.

## UI and verification

- Keep Tab navigation and visible focus; include accessible names for icon-only affordances. Do not copy the upstream counter's `Qt.NoFocus` button. Use window-scoped standard shortcuts; route errors and destructive actions so Escape is safe and text editing never loses key input to bare shortcuts.
- Start the shared module with a themed window and, when needed, a status or empty-state component. Introduce wrappers for buttons, dialog chrome or shortcut overlays when multiple apps need the same behavior; build on stock controls.
- Check WCAG-style contrast goals of 4.5:1 for ordinary text and 3:1 for large text and relevant control boundaries/focus. Test every foreground/background combination, especially accent/selection pairs and mixed fallback palettes. This is a design/verification goal, not an accessibility conformance claim.
- Check light/dark and minimum/normal window sizes, high-DPI and increased type size, and later long translations and RTL. Check focus, hover, pressed, disabled and modal/empty/error states as applicable. Read the actual screenshot; a successful capture and QML tests do not prove contrast or visible rendering.
- Use an explicit screenshot runner with fixture theme/locale/size, software rendering where suitable, a readiness condition and timeout, and checked image save. Store captures in ignored output, and record what was inspected. Native and software renderers can differ; inspect representative native runs where available. Do not promise pixel identity across systems/fonts.
