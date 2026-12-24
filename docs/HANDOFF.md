# Handoff: Milestone 12 complete

- **Repository:** `/home/vindao/Work/native-app-kit`, `main`, private.
- **Milestone 12 is done:** shared mobile QML and services and
  `examples/mobile-probe/`. See
  [verification](DEVELOPMENT.md#milestone-12-verification) and
  [ADR 0014](decisions/0014-mobile-platform-services.md). Not covered: API
  28–29, third-party or cloud document providers, grant revocation on a device,
  reminders across reboot and iOS devices. The debug probe is still installed
  on the phone.
- **Milestone 12.1 is done**:
  [ADR 0015](decisions/0015-framework-licensing.md) (proposed),
  [audit](QT_LICENSING_AUDIT.md) and
  [comparison plan](FOCUS_COMPARISON.md). Open legal questions are at the end
  of the ADR. Owner decisions pending: legal review, and whether to run the
  comparison (12.2) before Milestone 13.
- **Later:** Milestone 13 refreshes the vendored kit snapshot so the reference
  apps get these changes. iOS device work stays deferred
  ([ADR 0013](decisions/0013-ios-device-work-last.md)).
- **Local Android tools:** `source out/m12/android/env.sh` sets the SDK path
  override and defines `deploy`, `ui`, `tap` and `shot` helpers for the
  emulator on private adb port 5038.

## Fresh session: Milestone 13

```text
Continue App Kit on main in /home/vindao/Work/native-app-kit. Read AGENTS.md,
docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md, docs/DEVELOPMENT.md,
docs/ANDROID.md and docs/decisions/0014-mobile-platform-services.md. Check Git
status and history and run the documented desktop and scaffold baseline.
Start Milestone 13: mobile validation of the reference apps. Local Android
tools: source out/m12/android/env.sh. Ask for approval before pushes, hosted
runs, system or user configuration changes, signing or publishing.
```

## Fresh session: framework comparison (Milestone 12.2)

```text
Work in /home/vindao/Work/native-app-kit on main. Start Milestone 12.2: the
Flutter Focus comparison. Read AGENTS.md, docs/HANDOFF.md, docs/STATUS.md,
docs/decisions/0015-framework-licensing.md, docs/FOCUS_COMPARISON.md,
docs/decisions/0007-focus-timer-clock-and-notifications.md, examples/focus/
and docs/DEVELOPMENT.md. Check git status and history and run the desktop and
scaffold baseline. Ask me before downloading the Flutter
SDK or packages; keep everything under out/m12.2/ with analytics disabled.
Build only in experiments/focus-flutter/. Do stages 1 and 2 (Linux, Android),
report against the gates and measures, and stop. No migration, purchases,
pushes, hosted runs or system or user configuration changes without approval.
```
