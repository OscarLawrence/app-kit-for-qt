# Handoff: Milestone 12 — iOS Simulator run and phone check remain

- **Repository:** `/home/vindao/Work/native-app-kit`, `main`. The repository is
  private. The Milestone 12 commits are not pushed.
- **Done:** shared mobile QML and services, `examples/mobile-probe/`, desktop
  and Android emulator checks. See
  [verification](DEVELOPMENT.md#milestone-12-verification-in-progress) and
  [ADR 0014](decisions/0014-mobile-platform-services.md).
- **Remaining, same milestone:**
  1. With approval, push `main` and dispatch `ios.yml`. The kit's `.mm` files
     and the probe's XCUITests have never been compiled; expect fixes. Check
     in particular keyboard scrolling (Qt iOS also pans), the document picker
     element names and RTL.
  2. With the ARM64 phone connected: keyboard, export/import, permission,
     reminder, text size and light-theme navigation icons.
- **Uncommitted work by someone else:** `docs/QT_LICENSING_AUDIT.md` and its
  links in `README.md` and `docs/UPSTREAM_SOURCES.md` appeared during the
  Milestone 12 session. They were left untouched.
- **Later:** Milestone 13 refreshes the vendored kit snapshot so the reference
  apps get these changes. iOS device work stays deferred
  ([ADR 0013](decisions/0013-ios-device-work-last.md)).
- **Local Android tools:** `source out/m12/android/env.sh` sets the SDK path
  override and defines `deploy`, `ui`, `tap` and `shot` helpers for the
  emulator on private adb port 5038.

## Paste into a fresh session

```text
Continue App Kit on main in /home/vindao/Work/native-app-kit. Read AGENTS.md,
docs/HANDOFF.md, docs/STATUS.md, docs/ROADMAP.md, docs/DEVELOPMENT.md,
docs/ANDROID.md and docs/decisions/0014-mobile-platform-services.md. Check Git
status and history and run the documented desktop and scaffold baseline.
Finish Milestone 12: hosted iOS Simulator verification and the ARM64 phone
check. Ask for approval before pushes, hosted runs, system or user
configuration changes, signing or publishing.
```
