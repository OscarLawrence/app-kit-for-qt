# Design system

Start with Qt Quick Controls **Basic** as a predictable cross-platform base. Use Controls for interaction, focus, accessible roles and state; make the window, layout and palette distinctive with a restrained neutral surface, one accent and clear hierarchy. Use native dialogs whenever Qt's platform support provides them. Use a standard control directly until the kit can remove real duplication.

The Milestone 2 Counter uses a fixed dark palette scoped to its window, a stock Basic button with a cyan fill and a visible amber keyboard-focus border, and a centered tally that keeps its label close as the window grows. See the [inspected layouts](DEVELOPMENT.md#milestone-2-verification). Live palettes and reusable tokens start in Milestone 3.

## Token contract (Milestone 3)

| Group | Initial roles |
|---|---|
| Color | `background`, `surface`, `foreground`, `mutedForeground`, `border`, `accent`, `accentForeground`, `focus`, `selection`, `selectionForeground` |
| Status | `success`, `warning`, `error`; accompany color with text or an accessible label |
| Type | System UI family by default, body/secondary/title sizes, scalable through an app text-size factor where needed |
| Layout | Start with spacing 4/8/12/16/24/32 logical px, small/normal radius 4/8, ordinary control minimum height 36; evaluate at large text instead of clipping to a fixed height |

Use logical units and Qt's high-DPI behavior. Apply tokens through the root palette and normal bindings; expose a typed theme object with change notifications. Define paired light/dark kit defaults. Use `QStyleHints::colorSchemeChanged`; for unknown scheme choose based on usable system palette or a documented light fallback. Apply a valid Omarchy palette in Auto when the adapter is active. Explicit System, Light, Dark or Custom choices take precedence over Auto. Custom themes use a validated app-provided token set over one complete fallback variant; default to token-by-token fallback only where the resulting color pairs still meet contrast requirements.

The Omarchy adapter reads the palette from `~/.local/state/omarchy/current/theme/colors.toml` and reads the language preference from the installed integration's config path. Support the upstream palette subset (hex, aliases, optional quotes/comments and mode metadata); do not advertise a general TOML parser. Re-arm on directory swaps and file replacements. `theme.generation`, where available, is a useful additional change signal. Keep control geometry independent of compositor rounding initially.

## UI and verification

- Keep Tab navigation and visible focus; include accessible names for icon-only affordances. Do not copy the upstream counter's `Qt.NoFocus` button. Use window-scoped standard shortcuts; route errors and destructive actions so Escape is safe and text editing never loses key input to bare shortcuts.
- Start the shared module with a themed window and, when needed, a status or empty-state component. Introduce wrappers for buttons, dialog chrome or shortcut overlays when multiple apps need the same behavior; build on stock controls.
- Check WCAG-style contrast goals of 4.5:1 for ordinary text and 3:1 for large text and relevant control boundaries/focus. Test every foreground/background combination, especially accent/selection pairs and mixed fallback palettes. This is a design/verification goal, not an accessibility conformance claim.
- Check light/dark and minimum/normal window sizes, high-DPI and increased type size, and later long translations and RTL. Check focus, hover, pressed, disabled and modal/empty/error states as applicable. Read the actual screenshot; a successful capture and QML tests do not prove contrast or visible rendering.
- Use an explicit screenshot runner with fixture theme/locale/size, software rendering where suitable, a readiness condition and timeout, and checked image save. Store captures in ignored output, and record what was inspected. Native and software renderers can differ; inspect representative native runs where available. Do not promise pixel identity across systems/fonts.
