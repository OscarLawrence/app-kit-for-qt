# ADR 0003: Typed appearance and read-only desktop integration

**Status:** Accepted and implemented in Milestone 3.

**Decision:** Publish tokens through the static `NativeAppKit.Controls` module and inject application-owned `Theme` and `UiLanguage` state into its `ThemedWindow`. Use Basic controls directly. Resolve precedence and contrast in C++, with no per-control platform lookup. Counter is the first client and leaves its tally layout and behavior app-owned.

**Desktop inputs:** Let Qt supply the generic system scheme and keep Linux-only Omarchy reads behind an optional adapter. Palette and language remain independent. Qt Linguist catalogs carry QML translations; the UI language and layout direction are independent of regional formatting. Builds without LinguistTools display source strings and still support directional layout.

**Persistence and capture:** Use explicit INI stores for preferences with `QSettings` atomic sync and checked status. Use `QSaveFile` without direct-write fallback for file output. A capture launch uses explicit fixture options, waits for the real window and checks PNG encoding and save. This lets future consumers use the same capture runner with their own readiness criteria.

**Tradeoff:** Omarchy state is file-based and can disappear temporarily during a swap; debounced watch re-arming and the Qt fallback keep the app usable. Color validation may replace low-contrast roles even in a valid palette. The shared surface is deliberately limited to one window component until more apps establish genuine reuse.
