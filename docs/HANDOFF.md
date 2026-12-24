# Handoff: Milestone 12 — iOS Simulator run and phone check remain

- **Repository:** `/home/vindao/Work/native-app-kit`, `main`. The repository is
  private. `origin/main` is at `d32dcbe`; the iOS workflow fix is local.
- **Done:** shared mobile QML and services, `examples/mobile-probe/`, desktop
  and Android emulator checks. See
  [verification](DEVELOPMENT.md#milestone-12-verification-in-progress) and
  [ADR 0014](decisions/0014-mobile-platform-services.md).
- **Remaining, same milestone:**
  1. Run 51677068106 compiled the kit's `.mm` files and both apps and passed
     Counter, but no probe UI test ran (see
     [the record](DEVELOPMENT.md#hosted-ios-run-51677068106)). With approval,
     push and dispatch `ios.yml` with `-f device=false`. The probe's XCUITests
     have never been compiled; expect fixes. Check keyboard scrolling (Qt iOS
     also pans), document picker element names and RTL.
  2. With the ARM64 phone connected: keyboard, export/import, permission,
     reminder, text size and light-theme navigation icons.
- **Milestone 12.1 is done** (local commit, not pushed):
  [ADR 0015](decisions/0015-framework-licensing.md) (proposed),
  [audit](QT_LICENSING_AUDIT.md) and
  [comparison plan](FOCUS_COMPARISON.md). Open legal questions are at the end
  of the ADR. Owner decisions pending: legal review, and whether to run the
  comparison (12.2) before or after finishing Milestone 12.
- **Later:** Milestone 13 refreshes the vendored kit snapshot so the reference
  apps get these changes. iOS device work stays deferred
  ([ADR 0013](decisions/0013-ios-device-work-last.md)).
- **Local Android tools:** `source out/m12/android/env.sh` sets the SDK path
  override and defines `deploy`, `ui`, `tap` and `shot` helpers for the
  emulator on private adb port 5038.

## Fresh session: finish Milestone 12

```text
Continue App Kit on main in /home/vindao/Work/native-app-kit. Read AGENTS.md,
docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md, docs/DEVELOPMENT.md,
docs/ANDROID.md, docs/decisions/0014-mobile-platform-services.md and
docs/decisions/0015-framework-licensing.md. Check Git
status and history and run the documented desktop and scaffold baseline.
Finish Milestone 12: hosted iOS Simulator verification and the ARM64 phone
check. Do not start a framework migration. Ask for approval before pushes,
hosted runs, system or user configuration changes, signing or publishing.
```

## Fresh session: framework comparison (Milestone 12.2)

```text
Work in /home/vindao/Work/native-app-kit on main. Start Milestone 12.2: the
Flutter Focus comparison. Read AGENTS.md, docs/HANDOFF.md, docs/STATUS.md,
docs/decisions/0015-framework-licensing.md, docs/FOCUS_COMPARISON.md,
docs/decisions/0007-focus-timer-clock-and-notifications.md, examples/focus/
and docs/DEVELOPMENT.md. Check git status and history and run the desktop and
scaffold baseline. Milestone 12 is still in progress (hosted iOS run and
phone check remain); leave it as it is. Ask me before downloading the Flutter
SDK or packages; keep everything under out/m12.2/ with analytics disabled.
Build only in experiments/focus-flutter/. Do stages 1 and 2 (Linux, Android),
report against the gates and measures, and stop. No migration, purchases,
pushes, hosted runs or system or user configuration changes without approval.
```
