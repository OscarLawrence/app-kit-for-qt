# 0014: Mobile platform services

Date: 2026-12-24. Status: accepted; verified on the Android emulator, an
ARM64 Android phone and the iOS Simulator. iOS device verification is deferred.

Qt 6.12.1 was probed first (source and the API 36 emulator).

| Capability | Qt behaviour | Kit decision |
|---|---|---|
| Document pickers | Native Android SAF and iOS document picker through `QtQuick.Dialogs.FileDialog`; `QFile` opens `content://` and security-scoped URLs | Use Qt. No native picker adapter. |
| Writing a picked document | The Android content engine opens with `"w"`, which providers need not truncate; `QSaveFile` cannot replace a provider document | `nak::exportDocument` writes in place, truncates and reads back. It is not atomic, so apps keep a private draft. |
| Notifications | No API; `QPermission` has no notification type | `nak::Notifications`: Android receiver plus inexact alarm, iOS `UserNotifications`, `Unsupported` elsewhere. Separate `nak_notifications` library, linked only by apps that notify. |
| System text size | Android application font stayed 14 px at any font scale | `nak::systemTextScale()`, applied by `MobileAppearance`, capped at the kit's 1.75. |
| System bars | Content was inset over the activity theme's light bar backing | Edge-to-edge window flags on both mobile platforms; bar icons and navigation contrast follow the app theme (API 30+). |
| Keyboard | Window is not resized; `keyboardRectangle` is in physical pixels on Android | `AdaptivePage` converts and scrolls the cursor into view. |
| Pending composition | A word the keyboard is composing is not in `TextArea.text` | `onLeavingForeground` commits the input method before the app saves. |
| Lifecycle | `applicationStateChanged` | `nak::onLeavingForeground`. |

Shared QML is limited to what two existing workflows need: `AdaptivePanes`
(the compact two-view switch of Markdown and Image Converter), `AdaptivePage`
(scrolling and keyboard), mobile window setup in `ThemedWindow` and
`Theme.metrics.touchTarget`. Desktop focus and shortcuts stay with the apps.

`examples/mobile-probe/` is the fixture for these services. Its backend takes
injected document functions and a `Notifications` object so that failures,
denial and cancellation are tested with fakes on the host.

Limits: reminders do not survive reboot or force-stop, and are inexact unless
the app declares an exact-alarm permission ([ADR 0018](0018-reference-apps-on-mobile.md)). Android cannot tell a dismissed
permission prompt from a denial, so the app does not ask again. The reference
apps and generated projects still use snapshot `0.1.0-git.7530b84` and do not
have these changes until Milestone 13 refreshes it.

## iOS behaviour found during verification

- Qt iOS pans the window while the text cursor is hidden and reports the
  keyboard rectangle shifted by that pan, so `AdaptivePage` measures from the
  keyboard height.
- A label that only gains text later is missing from Qt's iOS accessibility
  tree; show it only once it has text.
- Both Android and iOS take the exported document's name from the file
  dialog's `selectedFile`.
