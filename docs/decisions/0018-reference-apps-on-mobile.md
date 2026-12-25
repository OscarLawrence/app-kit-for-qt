# 0018: Reference apps on mobile

Date: 2026-12-25. Status: accepted; verified on the Android emulator. iOS
Simulator and physical-device verification of these apps is pending.

- Each app has its own `mobile_main.cpp`, chosen by CMake for Android and iOS.
  Desktop entry points, CLIs, shortcuts and file behaviour are unchanged.
- **Markdown** keeps a private `draft.json` (text, last exported bytes,
  location and name), written one second after a change and when the app
  leaves the foreground. Saving is an export through `nak::exportDocument`,
  which is not atomic; the draft survives a failed or cancelled export. A
  damaged draft is renamed aside, not overwritten.
- **Image Converter** copies picked images into a private session, converts
  there and exports one result at a time. Source documents are only read.
  Interrupted conversions return to pending on restart. **Clear** asks first
  and removes only the private copies.
- **Focus** schedules the end of focus and break as system notifications when
  it starts running, cancels them on pause or reset, and asks for permission
  on the first start. A force-stop drops Android alarms; reopening the app
  schedules them again.
- Android reminders use exact alarms when allowed. The inexact alarm of
  [ADR 0014](0014-mobile-platform-services.md) had a window of about 19 minutes
  on a 25 minute delay, which is unusable for a timer. Focus declares
  `USE_EXACT_ALARM` (and `SCHEDULE_EXACT_ALARM` up to API 32). Google Play
  restricts `USE_EXACT_ALARM` to alarm, timer and calendar apps. Apps without
  the permission keep the inexact behaviour.
