# About this build

A personal continuation of krisgfx9/Wireless-Device-Battery-Monitor (BatteryHub) with its own interface. It split off
at `632f204` (21 November 2026), when the original went offline for a while. BatteryHub is back and has the most
device support, so its drivers are merged in here; the interface stays this project's own.

## Keeping up with BatteryHub

Last merged: `c46ba83` (24 December 2026, version 1.1.5).

    python scripts/sync-batteryhub.py

fetches BatteryHub and merges it without committing. It takes over the drivers, device tables, HID code, languages,
driver tests and the README's device list, keeps this project's interface files, and leaves out BatteryHub's own
interface, updater and release tools. Files both sides changed are listed at the end, to be merged by hand (usually a
few in `src/drivers`). Then build, check `WirelessBattery.exe --list`, update the commit named above and commit.

What this project adds to files that come from BatteryHub, and must still be there after a merge:

- `src/devices.cpp`: no `PollLogitechG435*` calls (unreliable readings); `diagnostics::DumpExtras` for `report::DumpExtras`.
- `src/drivers/razer_headset.cpp`, `logitech.cpp`, `drivers.h`: `RazerBus()` and `LogitechBus()`, held while the
  poll or the settings panel talks to a device.
- `src/drivers/logitech.cpp`: `ApplyChargeEstimate` (`headset_charge_estimate.h`) for headsets without a charging curve.
- `src/drivers/kysona.cpp`: the Redragon King Pro 4K (`IsKingPro`).

`src/main.cpp` does what the drivers expect of the app: it leaves out `unsupported` entries, holds back readings with
`retryAfterMs`, corrects levels marked `percentFromVoltage`, and calls `ShutdownDevices()` at the end.

## Added here

| Change | Notes |
|---|---|
| A longer wait for sleeping Logitech receiver mice | was part of PR #93, never merged |
| *On the left (Windows 11 with centred icons)*: the widget between the taskbar's left edge (or the Widgets button) and the Start button | |
| *Charge rings instead of percentages*: a ring around each device icon shows the charge; exact values stay in the tooltip | from our old Customize menu; device order and left placement already exist |
| Click panel and settings window, replacing the right-click menu: Direct2D on the Mica (or Acrylic / Clear glass) backdrop, following light and dark mode; settings laid out like the Windows Settings app | `src/flyout.cpp`, `src/app_settings.cpp`, `src/fluent.cpp`; needs Windows 11 22H2 |
| Desktop widget: the click panel as a draggable window on the desktop, in five fixed sizes, with glass, frosted glass or solid background (Mica needs a focused window), following light and dark mode; settings page *Desktop* | `src/flyout.cpp` (a second view of the same drawing), `src/app_settings.cpp` |
| *Start with Windows* is a per-user Task Scheduler logon task (ten seconds after sign-in), migrated from the Run value at startup; the Run value is the fallback | `src/main.cpp` (`InitAutostart`) |
| Visual Studio build (`build-msvc.cmd`), and a one-line MSVC compile fix in `razer_headset.cpp` | |

## Removed here

The update checker and installer-update path, the *Request support for a device* window (it posted to
krisgfx.com), *Support the project*, release signing, the Discord release announcement and the funding config.
The app makes no network connections (it links the Windows socket library only because some headsets are read over
a Bluetooth socket). The `--dump` diagnostics that lived in the request window's code are
kept in `src/dump_extras.cpp`.

## Building

- **Visual Studio 2022+** (C++ desktop workload): run `build-msvc.cmd`. It generates `build/version.h` as a
  `dev` build.
- **MinGW-w64** (MSYS2): `make` or `build.bat`, as in the README.

Then run `WirelessBattery.exe --list` to see what it finds, and `WirelessBattery.exe` for the taskbar widget.
The file name stays `WirelessBattery.exe` so existing installs keep their *Start with Windows* entry.

## Settings

Stored under `HKCU\Software\WirelessBattery` and changed in the settings window. This build adds `LeftSide`
(the left placement), `RingStyle` (charge rings), `FlyoutBackdrop` (0 Mica, 1 Acrylic, 2 Clear glass), `DesktopWidget`, `DesktopWidgetSize` (0-4), `DesktopWidgetBackdrop` (0 glass, 1 frosted, 2 solid), `DesktopWidgetOnTop`, `DesktopWidgetLocked`, `DesktopWidgetPlaced`, `DesktopWidgetX` / `DesktopWidgetY`.
