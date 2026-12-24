# ADR 0007: Focus timer clock, persistence and notifications

**Status:** Implemented in Milestone 6 in `examples/focus/`.
Linux x86-64 verification is recorded in
[Milestone 6 verification](../DEVELOPMENT.md#milestone-6-verification);
macOS, Windows and mobile remain unverified for Focus.

**Decision:** Generate Focus with the Milestone 4 generator and its pinned
`0.1.0-git.7530b84` kit snapshot, then keep Focus-specific policy in app-owned
C++. The kit, snapshot, technical IDs and licensing stay unchanged.

- **State and policy:** `FocusTimer` owns duration validation, phase/status
  transitions, remaining-time calculation, persistence and notification
  requests. `FocusStore` validates and saves the INI snapshot with checked
  writes. Durations are whole minutes from 1 to 180; invalid input is rejected,
  invalid persisted fields fall back to defaults, and a failed save keeps the
  previous file and exposes an error.
- **Injected seams:** `FocusClock` supplies monotonic and wall time plus a boot
  identity; `FocusNotifier` supplies availability and notification delivery.
  The app entry point injects `SystemClock` and `DesktopNotifier`; tests inject
  fakes. The timer has no dependency on a window or a notification service.
- **Clock and reconciliation:** Remaining time comes from a deadline and
  elapsed time, not from counting callbacks. `SystemClock` uses
  `CLOCK_BOOTTIME` on Linux, `mach_continuous_time()` on macOS and
  `QueryInterruptTime()` on Windows, so suspend time counts as elapsed.
  Running sessions persist remaining time, a monotonic reference, a wall-clock
  reference and a boot token. On cold restart, the same boot uses the
  monotonic delta so wall-clock changes do not affect the session; a changed
  boot (or a downward clock reset) uses the wall-clock delta clamped at zero.
  Paused sessions do not elapse across suspend or restart. Other unsupported
  targets fall back to steady time and have no boot token.
- **Transitions:** Completing focus switches to break and starts it
  automatically; completing break returns to an idle focus phase. One
  completion notification request is made per transition when a notifier is
  available. Delayed callbacks and suspend-sized gaps process elapsed
  transitions in order with bounded overflow.
- **Notifications and in-app completion:** The UI always exposes completion
  state through the timer properties and QML text. On Linux, the app-owned
  `DesktopNotifier` uses Qt DBus to call
  `org.freedesktop.Notifications.Notify` when the session bus reports that
  service. Without that service, and on desktop targets without a verified
  provider, notifications are reported unavailable and in-app completion is
  used. The kit has no notification dependency.
- **UI:** QML provides visible Start/Resume, Pause and Reset buttons, duration
  SpinBoxes, window shortcuts (`Ctrl+Return`, `Ctrl+P`, `Ctrl+R` or `F5`),
  focus rings, accessible names, theme-driven colors and explicit readable
  enabled/disabled palettes. Every timer action is reachable without a
  shortcut.

**Constraints:** No upstream notification source was copied. Focus has no
translation catalogs yet and keeps the generated placeholder icon. Real
desktop notification presentation, macOS/Windows clock and notification
branches, and mobile lifecycle behavior are not verified by Milestone 6.
