# Focus comparison plan: Qt and Flutter

**Status:** proposed as Milestone 12.2, not started. See
[ADR 0015](decisions/0015-framework-licensing.md). This is an experiment, not
a migration.

## Isolation

- All source in `experiments/focus-flutter/`. It is not part of the CMake
  build, the generator or the snapshot. Removing the directory removes it.
- SDKs, caches and build output under ignored `out/m12.2/`. Downloading the
  Flutter SDK or packages needs the owner's approval; no system packages or
  user configuration changes without it.
- Disable Flutter and Dart analytics within that isolated environment.
- Do not modify `examples/focus/` behavior. It is the reference.

## Scope

Reimplement Focus as specified by
[ADR 0007](decisions/0007-focus-timer-clock-and-notifications.md) and its
tests: focus and break states, pause, resume and reset, durations, deadline
based timing across sleep, restart restore, one notification per completion,
in-app status when notification fails, light and dark, keyboard shortcuts.
Include existing-settings import so data compatibility is tested. Use German,
Arabic (RTL) and large text for layout checks.

Stages:

1. Linux x86-64 (local).
2. Android emulator and ARM64 phone (local). The Qt side needs a minimal
   mobile entry point for Focus, kept inside the experiment.
3. macOS, Windows and iOS Simulator (hosted; each run needs approval).

Report after stage 2 before spending hosted minutes.

## Gates

A failed gate rules the candidate out, whatever its score.

| Gate | Pass condition |
|---|---|
| Licensing | No paid requirement; no GPL; no LGPL in the shipped payload except system libraries; every component mapped |
| Platforms | Release builds for all five targets (may be provisional until stage 3) |
| Behavior | Focus state scenarios pass, including restart and clock cases |
| Accessibility | Keyboard-only use, visible focus, labels read by Orca and TalkBack |
| Runtime | No browser runtime, no telemetry or network traffic from the app |
| Data | Existing Focus settings import without loss |

## Measurements

Release builds, stripped, one architecture per package, same machine or
device, same Focus features. Record commands and raw values.

| Area | Measure | Method | Threshold | Weight |
|---|---|---|---|---|
| Performance | Cold and warm start to first interactive frame | 10 runs, median and worst; same external timer for both | Median within 1.5× Qt | 10 |
| Performance | Idle and running-timer memory and CPU | PSS after 60 s and 10 min | PSS within 1.5× Qt | 5 |
| Size | Download and installed size per target | Package and extracted bytes; on Linux report with and without system Qt/GTK | Within 2× Qt where both bundle the runtime | 10 |
| Interface | Layout, theming, RTL, scaling, platform feel | Matched screenshot set; 1–5 rubric by owner, unlabeled where possible | No item below 3 | 20 |
| Integrations | Notifications, lifecycle, system theme, file picking, safe areas, window/keyboard behavior, Wayland | Checklist per platform; count custom native lines | No missing required item | 15 |
| Development | Toolchain disk size, clean and incremental build time, edit-to-screen time, app and native lines, test support | Timed scripted steps | Report | 10 |
| Packaging | Desktop entry/Arch, DMG, Windows installer, APK/AAB, iOS; offline and repeatable builds; install and uninstall | Run from a clean directory | Each target has a working path | 10 |
| Licensing | Components, copyleft items, manual steps per release, automated notice coverage | Inventory of the final payload | Gates above | 20 |

Score each row 1–5, multiply by weight. A lead under 10% of the maximum
score does not justify migration.

## Output

A results section or new document with raw numbers, screenshots, unverified
targets, the gate table and a recommendation back into ADR 0015. Stop there.
