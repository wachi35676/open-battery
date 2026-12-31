# BatteryHub (personal build)

A personal continuation of [BatteryHub](https://github.com/krisgfx9/Wireless-Device-Battery-Monitor) (formerly Wireless Battery) by krisgfx9, with its own panel, desktop widget and settings, and with settings for some mice and headsets built in. The device drivers come from BatteryHub and are kept up to date with it. Same GPL-3.0 licence; anyone is welcome to take it. There are no releases, update checks, donation links or device-request uploads: build it yourself.

Battery levels of your wireless mouse, headset, keyboard and controller, right on the Windows taskbar.

![The click panel in dark and light mode, with the battery levels on the taskbar below it](docs/images/panel.png)

> **Getting it:** build it from source with `make`, `build.bat` or `build-msvc.cmd` (see [Build](#build)), then run `WirelessBattery.exe` or `BatteryHub.exe`. The [command-line options](#command-line) are below.

- **Tiny**: a ~350 KB app using about 2 MB of RAM. It's plain C++/Win32, with no runtime and no background service, and supports per-user installation without administrator rights.
- **Vendor apps usually aren't required**: most drivers query devices directly. Some headsets use the bundled [HeadsetControl](https://github.com/Sapd/HeadsetControl) helper. Device-specific setup, firmware patches and conflicts with vendor apps are described in the table and [Limitations](#limitations).
- **Many brands**: Logitech, Razer, SteelSeries, Corsair, HyperX, Glorious, Jabra, JBL, PlayStation and Xbox controllers, Samsung Galaxy Buds, any Bluetooth device Windows knows a battery level for, and every headset the bundled [HeadsetControl](https://github.com/Sapd/HeadsetControl) supports.

## Display

### On the taskbar

![Battery levels on a dark and a light taskbar](docs/images/taskbar.png)

Each device shows Windows' own 3D device icon (headphones, mouse, keyboard, controller, phone, microphone), loaded from
Windows at the size your display scaling needs, with its level beside it in the same type as the clock.

- **Low battery:** the number turns red at 15% or less.
- **Charging:** a small cable is plugged into the device, with a short pulse along it every few seconds. Once the device is
  full and still on power, the plug turns green with a check mark. The pulse is skipped when Windows animations are off.
- **Asleep:** the icon and number fade, showing the last known level. Turn off *Dim sleeping devices* in settings to keep
  it at full brightness.
- **Disconnected (optional):** *Show disconnected devices* shows a faded `×` for devices whose driver reports an offline
  wireless link. A missed reading alone never counts as disconnected.
- **Two devices of one kind:** each gets a tiny caption under its icon, taken from its name (`MX`, `PRO`) or a number.
- **Where:** next to the notification area, or *On the left* of a centred Windows 11 taskbar. With several monitors, on
  every taskbar (so it stays visible while a game runs fullscreen), the main one only, or one display.
- **Theme:** follows light and dark mode and DPI scaling. On transparent taskbar themes (for example Windhawk's Taskbar
  Styler), *Background behind the text* keeps the levels readable.

**Tray icons:** one icon per device with the number drawn in it. The app switches to this automatically when the taskbar
can't be found; you can also choose it in settings.

### Click panel (Windows 11 22H2 and later)

A left click on the levels opens a panel on Windows' Mica backdrop: an isometric desk with your devices on it, each with
a leader line to its level.

- The headset hangs on its stand, and the mouse, keyboard, controller and phone sit on the desk when you have one. A
  wired keyboard is drawn without a level.
- A charging device has a cable plugged in, with a soft pulse of your accent colour running along it; a low one is shown
  in red.
- Click a device (or its label) to open its controls under the desk, with its battery history. Devices that have no place on
  the desk are listed under it. A headset has microphone mute and level, headphone mute and volume: these are Windows' own
  audio controls, so muting the microphone silences it for every app.
- A Logitech mouse with analog (HITS) main buttons, tested on the PRO X2 SUPERSTRIKE, has its own settings there:
  actuation point, rapid trigger and click haptics for each button, DPI, polling rate and gaming surface. They are
  read from and saved to the mouse's onboard profile, so they keep working without this app or G HUB. G HUB takes the
  mouse over while it runs, so changes are disabled until you close it (turn off its start with Windows under
  *Settings > Apps > Startup*).
- A Razer BlackShark V3 on its HyperSpeed dongle (`1532:057A`) has the settings Synapse keeps on the headset: game / chat
  mix, a 10-band equalizer for the headphones and one for the microphone, sidetone, what the wheel changes, the dongle
  light, auto power-off, the mic-mute voice prompt, wireless mode (range or low latency) and what a Bluetooth call does to
  the game sound. They are saved on the headset, so they stay without this app or Synapse. Synapse takes the headset over
  while it runs, so changes are disabled until you close it. THX Spatial and Synapse's sound and mic enhancements run
  inside Synapse on the PC and are not offered.
- The footer has the summary, *Refresh* and *Settings*. Esc or a click elsewhere closes the panel.
- *Panel background* in settings picks Mica, Acrylic, or Clear glass, which is more see-through.

### Desktop widget

![The desktop widget on a second monitor, dark and light](docs/images/widget.png)

The same panel as a widget that stays on your desktop, for example on a second monitor that is usually empty. Turn it on
in **Settings → Desktop**.

- **Drag it anywhere:** grab it by any part that is not a device or a button. The place is remembered, also across
  restarts and if its monitor is unplugged (it then goes to the second monitor, or the corner of the only one).
- **Fixed sizes:** *Small*, *Medium*, *Large*, *Extra large* and *Huge* are 75%, 100%, 125%, 150% and 200% of the panel.
  The whole picture scales with the window, so it fits every size exactly.
- **Click a device** for its controls, or use *Refresh* and *Settings* in the footer. A right click on the widget opens its
  settings page. *Lock position* stops it being dragged; *Keep on top* puts it above other windows, otherwise it is an
  ordinary window that stays where it is. *Reset position* moves it back to the second monitor.
- **Same look, same theme:** it follows light and dark mode live, and the charging cables pulse as in the panel.
- **Background:** *Clear glass* (a blurred copy of your wallpaper), *Frosted glass* (the same with a stronger tint) or
  *Solid*. It does not use Mica: Windows draws Mica and Acrylic as a flat grey on a window that never takes focus, and a
  widget never does.

### Settings

![The Taskbar and Devices settings pages](docs/images/settings-taskbar.png)

A right click on the levels (or *Settings* in the panel) opens the settings window, laid out like the Windows Settings
app. Changes apply at once, and it follows light and dark mode as Windows switches.

- **Taskbar:** taskbar widget or tray icons, position, which monitors, background behind the text, and how sleeping and
  disconnected devices are shown.
- **Devices:** a card per device to show or hide it, change its place in the order, rename it, set its low battery
  notification, and open its battery history.

  ![A device card opened on the Devices page](docs/images/settings-devices.png)

- **Desktop:** the desktop widget: on or off, size, background, keep on top, lock position and reset position.
- **General:** start with Windows, how often to check, battery history recording, the panel background, language (or
  add your own), refresh now, and exit.

  ![The General page with the panel background list open](docs/images/settings-general.png)

- **About:** the version and a link to the project.

**Custom device names:** *Rename* on a device's card sets a name of up to 64 characters, shown on the taskbar, in the
panel, in notifications and in settings; *Reset* restores the driver's name. Names are stored locally
(`HKCU\Software\WirelessBattery`, `DeviceAliases`) by the stable device key, and never change driver matching or the
`--list` / `--dump` output.

**Languages:** English, العربية, Deutsch, Español, فارسی, Français, עברית, 日本語, 한국어, Magyar, Polski, Português (Brasil),
Русский, Svenska, Tiếng Việt, Türkçe, Українська, 简体中文 and 繁體中文. The app follows the Windows display language;
*Language* in settings picks another one. See [Translations](#translations) to add or improve a language.

Hover the levels for details. Levels refresh every 60 seconds (*Check battery every* in settings changes this), and right
away when a device is plugged in or the PC wakes up.

## Smart Battery Alerts (experimental)

You can set a **per-device low-battery notification threshold** on each device's card in
**Settings → Devices** → *Low battery notification*: *Default (15%)*, *Off*,
or one of 5%, 10%, 15%, 20%, 25%, 30%, 35%, 40%. The existing 15% default stays
unchanged unless you choose an override. Settings are stored by device key in
the current user's Windows registry (`Software\WirelessBattery`, `AlertThresholds`).

An alert is triggered only from a real, fresh 0–100% battery reading when the
device is connected, awake and not charging. An alert is issued once, and will
re-arm after the level climbs more than 10 percentage points above the chosen
threshold (or when charging begins). Missing readings or sleeping devices do
not retrigger alerts. Hidden devices don't produce notifications. Disabling
notifications for one device does not hide it or change its percentage.

Both taskbar-widget and tray-icon modes support notifications. Since Windows
needs a notification-area icon to display a legacy balloon, widget mode may
show a temporary notification icon for up to one minute after an alert.
Widget colours and the low-battery highlight still use the project's
original global 15% threshold, independently of the notification setting.

## Battery history & insights

Click a device in the click panel, or choose *Battery history → Open* on its card in **Settings → Devices**.
The native, DPI-aware viewer (it follows the Windows light/dark theme) shows recorded battery levels with connected sample lines over the last **24 hours**, **7 days**, or **30 days**, along with the latest reading, lowest/highest level, change in percentage points, and sample count. You can clear the selected device's history from the viewer.

History is recorded **locally only** for connected, awake devices reporting a numeric percentage. Readings are sampled at most once every 30 minutes per device (except charging-state transitions, with a 60-second minimum). Data is kept for up to 30 days and the local file is kept under about 2 MB. The app never probes hardware beyond its existing polling, sends no history data over the network, and makes a conservative, approximate time-to-empty estimate from recent discharge observations only. At least four points, two hours, a three-percentage-point decline, a fresh reading and a stable discharge segment are required. Charging, old readings or insufficient data suppress the estimate; device-reported runtime is not available. The estimate is not a guarantee. Missing chart data is shown as gaps, not interpolated.

Turn off **Record battery history** in **Settings → General** to stop saving readings; what was already saved stays until you clear it in the viewer. The file is stored in `%LOCALAPPDATA%\WirelessBattery\battery_history.tsv`. Its device identities are encoded (not encrypted); the file is local to your Windows account. In `--demo`, the chart uses synthetic data that is never saved. **Note:** history starts collecting only after this feature is installed and the app has been running for a while.

## Supported devices

This list is BatteryHub's, whose device drivers this app uses. Different here:

- **Redragon King Pro 4K** (4K receiver `3554:F54F` and USB cable `3554:F54D`): added here, tested.
- **Logitech G headsets that only report a voltage** (such as the G733): the level is estimated while they charge.
- **Logitech G435**: not read here.

Match your model, receiver VID:PID, connection mode and any firmware requirements to the table; `BatteryHub.exe --dump` shows the IDs. A brand name alone does not confirm support for every model. Hardware-test labels apply only to the stated devices and behaviors.

Redragon M602-KS battery percentage was verified on the 2.4 GHz receiver (`258A:002F`).

| Vendor | Devices | How |
|---|---|---|
| **NuPhy** | WH80 over USB cable (`19F5:A011`), 2.4 GHz dongle (`19F5:8F01`) or Bluetooth (`19F5:324A`), hardware-tested | USB: read-only NuPhyIO battery query; dongle: read-only config read as the NuPhyIO page sends it, no charging indication; Bluetooth: Windows battery level with keyboard classification ([protocol notes](docs/nuphy.md)) |
| **NuPhy** | Halo96 V2 QMK/VIA ANSI with custom battery telemetry firmware, on its 2.4 GHz receiver (`19F5:3247`, Windows) | Passive HID reports. [Firmware download](https://github.com/ollycrossley/nuphy-custom-firmware/releases/tag/v0.1.0) · [Driver details](docs/nuphy-halo96-v2.md) |
| **DARKRIM** | SHADOW (寸渊影弑) on its `3654:6901` USB receiver (hardware-tested) | Read-only CRC-checked battery query and charging flag; observed coarse readings in 10% steps, finer precision unverified ([protocol notes](docs/darkrim.md)) |
| **Inphic** | IN10R MAX / IN10 MAX on the KP 8K receiver (`1D57:FA65`; model `73` hardware-tested, model `74` untested) | Passive Xenta status reports; two matching frames confirm the level ([protocol notes](docs/inphic.md)) |
| **ASTRO** | A50 X (`046D:0B0B`, tested), A50 Gen 5 (`046D:0B1C`), A50 Gen 4 (`9886:002C` tested, `002D`/`002A`), A50 Gen 3 (`9886:0015` tested, `0014`/`0018`/`001D`/`0026`), A20 Wireless (`9886:0037`–`0045`), via USB base station | Battery percentage, charging and docked status |
| **Logitech** | Mice and keyboards on Unifying, Bolt, Lightspeed (including the PRO X3 SUPERSTRIKE dongle `046D:C54F`) and Nano receivers, over USB or Bluetooth; G headsets (G533, G535, G633/G635/G733/G933/G935, G PRO/PRO X); G435 on the newer `046D:0ADF` dongle; G435 on the older `046D:0ACB` dongle (untested here, read at most every 15 min and only while its audio is quiet, as each read drops audio and mic for about 0.6 s; **Read battery during audio** in the device menu, off by default, reads it during playback too); G735 on its `046D:0AD8` dongle (tested); G325 LIGHTSPEED on its `046D:0B21` receiver (tested); G435 on the Jieli `4C4A:4155` receiver (estimated, shown as "~XX%") | HID++ 1.0 / 2.0 with feature discovery: unified battery, battery level, voltage, ADC; G435: CRC-16 framed vendor reports, `GET_BATTERY` in mV; G435 on `0ACB`: the same `GET_BATTERY` through the dongle's report-6 bootloader bridge, charging inferred from a rising voltage; G735: Centurion HID++ in vendor report `F2`, battery feature `0x0104` (percentage and charging); G325 LIGHTSPEED (and G PRO X 2 / G522 / ASTRO A20 X): Centurion HID++ on `FFA0:0001`, battery feature `0x0104` (percentage, charging, and on G325 live millivolts via function 1 for 1% discharging resolution); G435 on `4C4A:4155`: no readable level, so the last Bluetooth Hands-Free reading minus a drain rate learned from use, counted only while its USB audio is active |
| **Razer** | Wireless mice, keyboards and dongles; BlackShark V2 HyperSpeed, V2 Pro (2020/2023), V3 / V3 Pro / V3 X headsets, V3 Pro for Xbox (`1532:0A55` receiver, `0A4E` cable), V3 Pro for PlayStation (`1532:101B` receiver); Barracuda X (2021) on its 2.4 GHz receiver (`1532:0536`); Barracuda X (2022) on its 2.4 GHz receiver (`1532:054E`, `1532:0550` or `1532:0552`); Barracuda X Chroma (`1532:0574`, untested in BatteryHub); Barracuda Pro (`1532:053A`) | Razer feature-report protocol; BlackShark vendor protocols (V3 / V3 Pro / V3 X queried every 5 min); Barracuda X (2021): Avnera feature report `FF`; Barracuda X (2022): Airoha battery and cable queries through the receiver |
| **ROCCAT** | Syn Max Air headset on its 2.4 GHz receiver (`1E7D:3A3F`, tested); Kone XP Air on its dongle (`1E7D:2CB6`) or cable (`1E7D:2CB2`) | Swarm's status request `8A 07 06 01` on the receiver's `FF00` collection; voltage with a measured discharge curve, coarse level while charging. Kone XP Air: 30-byte feature report `06` on `FF03:FF00`, command `0x44` (level rounded to 10 by the firmware); the dongle needs Swarm's read-only link check first |
| **SteelSeries** | Arctis 1/7/7+/9/Pro/Pro Wireless, Arctis Nova 3P/5/5X/7/7X/7P/Pro Wireless (including `1038:225D`; Nova 5X `1038:2255` and `1038:2264` untested), Arctis Nova Elite (base station `1038:2244`), GameBuds; Aerox 3/5/9 Wireless (Aerox 5 Destiny 2 Lightfall Edition `1038:185C`/`185E` (untested), Aerox 5 Diablo IV `1038:1860`, untested), Aerox 3 Wireless CS2 Dragon Lore Edition (receiver `1038:1878`, cable `187A`), Aerox 3 Wireless Gen 2 (receiver `1038:1890`, cable `1892`), Prime Wireless, Prime Mini Wireless (receiver `1038:1848` tested by a user, cable `184A` untested), Rival 3 Wireless (Gen 2), Rival 650, Rival Pro | Vendor HID reports; Aerox/Prime and Rival 650 share one entry across receiver and USB cable, preferring the cable reading when both answer |
| **Corsair** | Void / Void Pro / Void Elite / HS70 / HS80 wireless; Bragi devices (Virtuoso, Void V2, HS80 MAX, Slipstream mice and keyboards, including the newer Slipstream receiver `1B1C:2B00`, e.g. Scimitar Elite SE Wireless, and Dark Core RGB Pro SE); Sabre V2 Pro Ultralight Wireless (`1B1C:2B2A`), Sabre v2 PRO WIRELESS MG (`1B1C:2B34`, untested) | Vendor HID reports, Bragi `GET` (read-only), Compx 17-byte battery protocol (read-only) |
| **SCUF** | Nemesis Pro / Nemesis Pro 8K on the PC Wireless Performance Dongle (`1B1C:3A41` with the controller linked, `3A42` without; tested), or on its USB cable (`1B1C:3A3F` / `3A40`, untested) | SCUF Blitzwave transport on `FF42:0001`: session request, battery status (command 29), session release (read-only) |
| **Cooler Master** | MM712, MM731 (2.4 GHz dongle or USB cable) | Vendor HID status report (read-only) |
| **CROCIRIS** | X7 / X7 Ultra Max through its "X7 Receiver 8K" (`36F9:AA20`, tested) | The vendor's own WebHID driver protocol: `AA` / `55` framed `0x12` device-status query on the `FF0A:0001` collection (read-only) |
| **XIBERIA** | K03S Wireless 7.1 on its `36F9:C001` 2.4 GHz receiver (Windows, hardware-tested) | Read-only BLK battery query on `FF90:0001`; discharging percentage and charging detection verified. Charging percentage withheld; other K03S receiver variants excluded ([protocol notes](docs/xiberia-k03s.md)) |
| **Press Play** | ICARUS V2 Nearlink on its `7768:6434` 2.4 GHz receiver (hardware-tested at 90%; protocol captured at 100% and 90%) or Bluetooth (hardware-tested; battery detected through Windows Bluetooth support) | Receiver: read-only output report `06 05` on `FFB2:0001`; Bluetooth: Windows battery level when available |
| **Thunderobot** | ML903 NearLink wireless mouse on its NearLink receiver (`369B:0024`, hardware-tested); ML903mini / ML903 S on `369B:0114` / `0134` (untested) | Read-only 64-byte HID query `A0 02` on `FFA0:0002`; validates reply `A1 02` and reads battery percentage from `reply[22]` |
| **HyperX** | Cloud III Wireless, Cloud III S Wireless, Cloud II Wireless (HP, Kingston, DTS), Cloud II Core Wireless, Cloud Alpha Wireless, Cloud Alpha 2 Wireless, Cloud Flight (`03F0:0C8C` for PS, untested), Cloud Flight S, Cloud Stinger Core Wireless (including DTS `03F0:0A8E`, tested), Cloud Stinger 2 Wireless (`03F0:0D93`, untested, queried at most once a minute), Cloud Core Wireless DTS, Pulsefire Haste 2 Core Wireless (2.4 GHz dongle), Pulsefire Haste 2 Wireless, Pulsefire Haste 2 Mini (2.4 GHz dongle) (2.4 GHz dongle `03F0:0F98`, tested; USB cable `03F0:0D97`), Pulsefire Dart (2.4 GHz dongle `0951:16E1`, tested on Windows, level matches NGENUITY) | Vendor HID reports (Haste 2: [protocol notes](docs/hyperx_haste_2.md); Dart: [protocol notes](docs/hyperx_pulsefire_dart.md)) |
| **HyperX Pulsefire Haste Wireless (original)** | 2.4 GHz receiver `03F0:028E` and USB cable `03F0:048E` (both tested on hardware) | Read-only NGENUITY2 `0x51` battery report on `FF00:0001`, input/output 65 bytes; see [protocol notes](docs/hyperx_pulsefire_haste.md). Distinct from Haste 2 protocol |
| **Glorious** | Model O / O- / D / D- Wireless, Model O 2 / D 2 PRO; Model I 2 Wireless on its 2.4 GHz receiver (`093A:821D`); Model O 2 / D 2 / O 2 Mini on `093A:822D` / `822A` / `824D` / `826D` (untested) | Vendor feature report. Model I 2: passive input report 6 on `FF00:FF00`, no query; the cable (`093A:821A`) shows charging only |
| **I-CHIP** | Keyboards using the `056D:C077` 2.4 GHz receiver (protocol confirmed on Yunzii B87; not independently tested in BatteryHub) | Read-only `0A 05` query on `FF00:0001`; the receiver caches the last battery level reported when the keyboard reconnects, so readings may be stale until then. Charging is not reported ([protocol source](https://github.com/jordan-lee-code/yunzii-applet/blob/main/battery_reader.py)) |
| **Hitscan** | Hyperlight X, Hyperlight N | Vendor feature report (same protocol as Glorious) |
| **Kysona / Pulsar / ATK (VXE) / Hitscan** | Kysona M600 / Mercury, Pulsar and ATK VXE wireless mice (e.g. VXE X3 Pro, VXE Dragonfly R1 / R1 Pro Max / R1 SE+, VXE Mad R on 1K receiver `373B:104D` and USB cable `373B:103F`, ATK F1 Extreme), Hitscan Hyperlight, Chimera V2 (receiver 3554:F512), Zaopin 8K receiver (`3554:F527`, tested; [measured frames](docs/zaopin_8k_receiver.md)); R1 cables share their receiver's entry (`3554:F58F` on R1 SE+ pairs with `373B:1085`, `373B:1272` on R1 Pro pairs with `3554:F58A`) | Shared vendor protocol with checksummed replies |
| **Pulsar PRO Dongle** | ZYWOO The Chosen X on the `3710:5405` receiver | Captured B4 status query/reply (battery percentage observed at 100%, charging flag) |
| **Pulsar ZYWOO The Chosen X** | Wired mouse (`3710:7401`) | Captured B4 status query/reply (battery percentage observed at 100%, charging flag) |
| **Pulsar CrazyLight / XS-1 generation** | X2, X2H, X2N, X3 and Xlite CrazyLight and the signature editions on the 8K Dongle Gen.2 (`3710:5406`), shown under their model name instead of the dongle's | Kysona protocol above, plus the read-only model id query `10` (ReadCIDMID) |
| **Pulsar X2 V3** | X2 V3 on the 1K dongle (`3710:5402`) or USB cable (`3710:3402`); X2 V3 eS on the 8K dongle (`3710:5403`) or USB cable (`3710:3406`) | 64-byte vendor feature report, battery register `08 81 01` (read-only) |
| **Pulsar Feinmann FO1 / 8K** | Dedicated 2.4 GHz dongle (`3710:5404`; BatteryHub hardware-untested) | Read-only SONiX 64-byte feature battery query `08 81 01` on `FFFF:0001`, interface 3; protocol [verified on hardware in pulsar-mouse-linux](https://github.com/packerlschupfer/pulsar-mouse-linux/blob/main/src/pulsar_mouse/drivers/feinmann8k.py); no charging-state reading |
| **ATK / VXE BitMouse** | VXE R1 SE Plus on the 1K dongle (`373B:133F`), VXE R1 NK and other NearLink mice on the NK mouse NANO dongle (`373B:1216`) | ATK BITMOUSE output report 08 on `FF05:0001` (battery and charging) |
| **ATK Zero** | USB cable (`373B:1154`) and 8K L0 / L1 receivers (`373B:124F` / `373B:1155`) on Windows | 64-byte ATK BITMOUSE report 08 on `FF05:0001` (battery on both links, charging over the cable) |
| **ATK 8K Nano** | ATK / VXE mice on the ATK 8K Nano Dongle (`373B:1178`) | Holtek GetConfigData (`82`) feature report on `FF10:0001` (from ATK HUB; battery and charging) |
| **ATK headsets** | ATK N9 Pro, N9 Ultra (first generation) | Virtual COM port protocol (the ATK desktop app must be closed) |
| **ATK Mercury I / M1** | 2.4 GHz dongle (`373B:107C`, receiver version `0005`) | Three 64-byte feature queries on `FF22:0001` validate the headset firmware and battery layout before reading the percentage; charging state is not reported ([protocol source: Joule PR #79](https://github.com/DillanCidral/Joule/pull/79)) |
| **G-Wolves** | Fenrir, Fenrir Pro / Max / Asym, HTX, HTS, HSK, HTR, HT-S2, Lycan, WARG, VUK and their 8K dongles | Glorious or Kysona protocol, depending on the model |
| **Keychron mice** | M4 and other Keychron mice on the 2.4 GHz receiver; 4K mice (M4 4K, M3 4K, M3 mini 4K, M6 4K ...) on the Keychron 4K Link receiver (`3434:D038`); 8K mice (M5 8K, G6 HE 8K ...) on the TurboLink 8K receiver (`3434:D05A`, untested) or, for the G6 HE 8K, its USB cable (`3434:D09D`, untested); 8K mice on the Ultra-Link 8K receiver (`3434:D028`); older mice (M1, M2, M3, M3 mini, M6, M7 ...) on the 1K receiver (`3434:D030` / `D031`) or their USB cable (e.g. M3 `3434:D033`, untested); Nape Pro trackball on the Link-KM receiver or cable; BM25 on the Link-KM receiver (`3434:D026`) or USB cable (`3434:D062`, both tested); M6 on the Link-KM receiver (`3434:D029` or `3434:D026` with slot PID `D060`, both tested); M6S on the Link-KM receiver (`3434:D026`, #298, untested) | Vendor report from Keychron Launcher (1K receiver: feature report 51 06, as used by the Keychron desktop app; Ultra-Link 8K and Link-KM mice: reports B5 03 / B3 06 on `FFC1`; Nape Pro: raw HID A7 31) |
| **Keychron keyboards** | K5 Max (`3434:0A50`, tested) on the Keychron Link receiver (`3434:D030`) or USB cable; K8 Max ANSI RGB (`3434:0A80`, tested; `0A81`–`0A85` named by model) with the same patch; other Keychron QMK wireless keyboards once built with the same patch; Q6 Ultra 8K ANSI (`3434:1260`, tested) on the Ultra-Link 8K receiver (`3434:D028`) or USB cable | Raw HID on `FF60:0061`: `B2` asks the receiver which keyboard is linked, `A4` returns level, voltage and charging; the Q6 Ultra 8K (ZMK firmware) answers `A7 31` with level and charging instead. **Needs patched keyboard firmware:** see [docs/keychron_keyboard_firmware/README.md](docs/keychron_keyboard_firmware/README.md), and [q6_ultra_8k.md](docs/keychron_keyboard_firmware/q6_ultra_8k.md) for the Q6 Ultra 8K. Stock firmware only reports over Bluetooth |
| **CHERRY** | MX 3.0S Wireless keyboard on its 2.4 GHz dongle (`046A:00EA`, tested) or USB cable (`046A:00E3`, tested)<br>MX-LP 2.1 Compact Wireless on its 2.4 GHz dongle (`046A:01B7`, tested) or USB cable (`046A:01B2`, tested)<br>Cherry XTRFY wireless mouse on the 1K receiver (`046A:0330`, tested) | Keyboards: vendor HID query `1A` on `FF1C:0092` (read-only), with USB-powered state. Bluetooth is covered by the Bluetooth support.<br>XTRFY mouse: CompX 17-byte battery protocol (`08 03` link status, `08 04` GetPower), same framing as the Corsair Sabre V2 Pro (read-only) |
| **Arbiter Studio** | Akitsu (`373E:000A` 8K receiver, `373E:0009` cable), Akitsu 3950 (`373E:0039` 8K receiver, `373E:0038` cable), Akitsu Medium (`373E:0067` 8K receiver and `373E:0066` cable, both tested) | Read-only vendor feature report `0x83` on `FFFF:0000` from Arbiter Web HUB (battery and charging) |
| **LAMZU** | Maya X, Maya, Maya M, Tachi, Inca, Paro, Thorn, Atlantis Mini / OG Champion, Orcus (cable, 1K and 4K/8K dongles) | Vendor feature report from LAMZU Aurora |
| **Endgame Gear** | OP1w 4k (v1 / v2), XM2w 4k (v1 / v2) on the 4K dongle; XM2we on its original receiver (`3367:1961`; `3367:1960` untested) | Vendor feature report `A1`, battery command `B4` (read-only) |
| **ATK / VGN / Evision keyboards** | ATK V75X and VGN / VXE keyboards (S99, V98 Pro / V98 Pro V2, N75 Pro, VXE75 / VXE75 V2, VXE V87) on the shared 2.4 GHz receiver (`320F:5088`) or USB cable (`320F:5055`), recognized by product name; keyboards whose `320F:5088` receiver is named "Wireless Gaming Keyboard", e.g. Feker Alice80 (tested); also the Wobkey Rainy 75 (first hardware), which reports the same Evision controller under the name "Rainy 75" over `320F:5055` (tested) | Evision output report `04`, battery command `1A` (from ATK HUB and VGN HUB); asked at most every 10 minutes over the receiver |
| **ATK Z87** | ATK Z87 Dongle (`373B:1012`, 2.4 GHz receiver) | Battery percentage and charging status on `FF1C:0092`. Battery percentage verified on hardware while discharging |
| **ATK V100** | ATK V100 2.4G Dongle (`373B:305F`, 2.4 GHz receiver) | Battery percentage and charging status on `FF1C:0092`, same request as the Z87. Battery percentage verified on hardware while discharging |
| **Redragon (Evision)** | K1NG M999 (tested) on the `320F:226F` 2.4 GHz receiver; the receiver id may be shared by other models | Same Evision protocol as the ATK keyboards (report `04`, command `1A` on `FF1C:0092`), asked on every poll; charging shown on the magnetic dock; with the USB cable plugged in the receiver keeps repeating the old level and no charging state |
| **Audeze** | Maxwell on the USB dongle (`3329:4B19`) or USB-C cable (`3329:4B1A`); Maxwell 2 on the USB dongle (`3329:4B29`, tested); Maxwell for Xbox on its dongle (`3329:4B18`) or USB-C cable (`3329:4B1E`), both tested | Vendor report `06` / input report `07`, battery attribute `0CD6` (single read-only query); a stuck dongle is shown with the advice to replug it ([protocol notes](docs/audeze_maxwell.md)) |
| **ENDORFY** | Viro Wireless on its 2.4 GHz dongle (`3738:0072`, untested) | Airoha RACE "get battery" (`0CD6`) on vendor report `06` / input report `07`, the same read-only query as Audeze and Skullcandy dongles; no charging state |
| **Turtle Beach** | Stealth 700 Gen 3 on the USB transmitter (`10F5:2251`, tested in HaloBattery; PC version `10F5:2262`, untested) or the headset's own USB cable (`10F5:2253`) | RACE `0x9942` (enable the CoAP client) and a CoAP `GET /GSI` tunnelled in RACE `0x9902`, as Swarm II does; battery from key `240` (no charging flag) |
| **AKG** | N9 Hybrid on its USB dongle (`0ECB:20D9`, tested) | Airoha RACE on `FF13:0001`: output report `06`, input report `07`, battery attribute `0CD6` (single read-only query) |
| **NZXT** | Lift Elite Wireless on its dongle (`1E71:2101`) or USB cable (`1E71:2129`) | Vendor read `4E 02 81 .. B0` (from NZXT CAM captures) |
| **Poly / Plantronics** | Voyager 8200 UC and other headsets behind the BT600 adapter (`047F:02EE` / `02F7`); Poly BT700 (`047F:02E6`, untested) | Report `07` get/set protocol, battery item `0A 1A` (read only) |
| **WLMouse** | YING Magnesium (YING 8K receiver `36A7:A874`); Beast X 8K, Beast X Mini / Mini Pro, Beast X Pro, Beast MAX, Sword X 8K (receiver or cable; not the Beast X 4K); WLMouse 1K receiver (`36A7:A882`, tested); Beast X Mini Pro on its 8K receiver (`36A7:A868`) or cable (`36A7:A869`), both tested; Beast X V2 (8K receiver `36A7:A856`); Beast G (8K receiver `36A7:A860` or cable `36A7:A861`; untested) | Vendor feature report, status command `0x83` (YING: same protocol as Glorious) |
| **VAXEE** | Wireless mouse on the VAXEE 4K receiver (`3057:1002`) or 8K receiver (`3057:2002`, e.g. NP-01 Ergo Wireless 8K); ZYGEN NP-01S V2 Wireless over USB cable (`3057:1011`); NP-01S Ergo / V3 and NP-01 Ergo over USB cable (`3057:1013` / `1014` / `1015`), 4K Wireless 1.0 receiver (`3057:2001`) (all untested) | Read-only vendor feature report `0E` on `FF05:0001`; battery in 5% steps, charging state ([protocol notes](docs/vaxee.md)) |
| **Finalmouse** | UltralightX on its 2.4 GHz dongle (`361D:0100`, tested); Starlight X on its dongle (`361D:0300` / `0301`, tested). Not on the mouse's own cable | xpanel vendor reports on `FF00`: read-only GETs, then *wake/all* (`0xE0`); battery voltage on xpanel's curve, or the Starlight X's own percentage, plus charging state |
| **Scyrox** | V12M on its 2.4 GHz receiver (`395A:0006`) | S-Center 2.0 profile read (output report `08`, command `01`) on `FF00:0002`; battery only, no charging state |
| **Pwnage** | PUC Pro Symm 3 Wireless Mouse on its 2.4 GHz dongle (`3662:2012`, hardware-tested) | Read-only battery query `04` in 17-byte output report `08` on `FF02:0002`, from the Pwnage Drivers Hub web app; reply carries the percentage and charging flag ([protocol notes](docs/pwnage-symm3.md)) |
| **HECATE** | G5M PRO and other HECATE mice on receiver `35BB:D3FB`, and USB cable `35BB:D3FA / D3FC / D3FD` | Kysona protocol |
| **HECATE** | G5M PRO Dual 8K on the 2.4 GHz receiver `35BB:D3F9` and USB cable `35BB:D3F8` | Wireless percentage. USB reports charging without a percentage until fully charged (100%). |
| **Rongyuan / ROYUAN GX keyboards** | MonsGeek 2.4G Wireless Keyboard (`3151:4011`, tested; [measured frames](docs/royuan_2.4g_keyboard.md)) and the receivers listed below | Dongle status `F7` on `FFFF:0002`: level in byte 2. **Byte 4 is not an offline flag on this firmware** and the charging byte is not usable, so only the level is read |
| **Redragon** | Compx-based wireless mice: M916 Pro 1K (tested), M913 Impact Elite (tri-mode), G49 (receiver or cable) | Kysona protocol (the Areson `25A7` receivers are listed under Areson) |
| **Taidu (钛度)** | TSG808 on its Compx 2.4 GHz receiver `3554:F5D5` (tested) | Kysona protocol |
| **Areson (Redragon)** | M915RGB-WL (tested), Storm Pro M808-KS (tested by a user), original M913 Impact Elite and other mice on the `25A7:FA07` / `FA08` / `FA09` receiver; Xtrfy M4 RGB Wireless on `25A7:FA99` (untested); Redragon Sniper Pro / Vampire Elite, Xtrfy M8W and Fantech Helios Pro XD3 on `25A7:FA0A` / `FA34` / `FA48` / `FA49` / `FA55` (untested) | 17-byte `GetPower` feature report; level in 10% steps and a charging flag |
| **Ninjutso** | Sora (original, on the Delux M800 Pro receiver `248A:5B2F`, shown by name); Sora V2 on the 1K receiver (`1915:AE1C`, tested) or USB cable (`1915:AE11`, tested); Ten Air (receiver `093A:EB01` and USB cable `093A:E020`, tested) / Ten (`093A:EB01` / `E020`, untested); Sora V3 (receiver `093A:EB02` and USB cable `093A:E010`, untested here; confirmed on both by a HaloBattery user) | NinjaForce feature report `0x05` (`0x15` for Sora V2) and `0x06` (`0x13`/`0x12`/`0x11` for Ten / Ten Air / Sora V3) |
| **Sprime** | PM1 on the 2.4 GHz receiver (`1915:AC1C`, tested; `1915:AD8C`) or USB cable | Same feature report 0x05, status command 0x15, from Sprime's web driver (sprime.pro) |
| **RAWM / SADES** | Leviathan V4 on the RAWM HS Receiver (`1915:2346`, tested); ES21 / ES21 Pro / ES21M, ER21 / ER21 Pro / ER21M, ES11, G11 / G11 Plus / G11 Pro, SA-* and SADES Dagger mice on their RAWM receivers (`1915:232A`–`234B`) or USB cable | RAWM HUB 2.0 device-info query through the receiver (JSON with battery % and charging), read-only ([protocol notes](docs/rawm.md)) |
| **Bloody** | R72 Ultra on its 2.4 GHz receiver (`1956:3031`, hardware-tested: model detection and battery percentage); R72 / R73 / R76 / R77 Wireless M-Esport models on their shared 2.4 GHz receivers (`1956:3031`, `3064`, `3088`, `2088`) or USB cables (`1956:3065`, etc., untested on cable/other models) | Read-only E-Signal feature queries on `FF02:0001` (`0x80` model / RF link check, `0x80 0xFF` status trigger) with `0x06` battery (`0x56`) and dock-charging (`0x58`) notifications on `FF01:0001` |
| **AULA** | F75 / F87 Pro / F99 wireless keyboards on the 2.4 GHz receiver | Report 0x13 frame, command 0x4A, sum checksum (Bluetooth and wired modes untested) |
| **AULA mice** | X9 Ultra (tested) on AULA-8K Dongle `320F:22A0`; receiver ID shared with V9 models | Report `04`, read-only battery command `1A` between START `01` / END `02` on `FF1C:0092`; 2.4 GHz only |
| **DAREU** | EM901X on the `260D:1074` 2.4 GHz receiver or `260D:1090` USB cable (battery reading tested on both; receiver dock/undock charging-flag transitions tested)<br>A84 keyboard (`260D:0022`, untested)<br>A980 Pro on the `260D:1131` multi-mouse receiver and on its USB cable (`260D:1148`) (battery level tested on hardware; charging flag confirmed while plugged in)<br>A950 Wing on the `260D:1154` 2.4 GHz receiver or `260D:1196` USB cable (battery reading and charging flag tested on both)<br>EK75 Pro keyboard on the `260D:0042` 2.4 GHz receiver or `260D:0046` USB cable (battery reading and charging flag tested on both)<br>Other Compx 17-byte devices, untested: Kensington SlimBlade Pro (`047D:80D6`), Endorfy Lix Plus (`3299:006A` / `006C` / `006E`), DAREU receivers (`260D:1062` / `1079` / `2017`) | EM901X: battery-only feature report `08`, command `04`; reply `09` on a separate vendor collection. Requires one unambiguous input/feature pair per product ID. Prefers a valid USB reading when both are connected; the receiver can return cached telemetry even with the mouse switched off.<br>A84: SONiX feature report on interface 0, command `04 F6` (the official A84 driver's battery read); level in percent, no charging flag.<br>A980 Pro: Togran protocol: 65-byte feature report `0A` on the consumer-control collection; slot query (class 0 / `A0`) then battery query (class 7 / `80`), on slot 0 over the cable.<br>A950 Wing: Compx 17-byte output report on `FF02:0002` with `0x55` byte-sum check; level in percent, charging flag and millivolts.<br>EK75 Pro: Togran protocol: 65-byte feature report `0A` on consumer-control collection; slot query on receiver `260D:0042` (device `0046`). Read-only |
| **SONiX keyboards (AJAZZ / AULA / EPOMAKER)** | AJAZZ AK820 MAX (tested), EPOMAKER EA75 (tested), AULA F108 Pro on the `05AC:024F` 2.4G dongle (the AULA F99 MAX on the same id answers a different query, see below); AJAZZ AK980 V2 on the `0C45:FEFE` dongle; AJAZZ AK820 Max Plus on the `0C45:FEFE` dongle (tested by the reporter of issue #2854); AJAZZ AK820 Pro on the `0C45:FDFD` or `0C45:FEFE` dongle; EPOMAKER P75 on `342D:E479` (hardware untested) | Vendor report `20 01` on usage page FF60, sum checksum (2.4G mode only; no charging indication). When a `0C45` dongle gives no level that way, the read-only AJAZZ `GET_DEVICE_INFO` request (`AA 10 18`, two 24-byte reads) is tried, which also reports charging (untested on `0C45:FDFD`) |
| **AULA F99 MAX** | F99 MAX on the shared `05AC:024F` 2.4G dongle (product string `F99 MAX Dongle`, interface 3; capture from MyFinder issue #1158) | AULA HUB read-only `AA 10 18` requests: level in byte 25 of the 32-byte reply, charging flag in byte 26 (2.4G only). The dongle does not answer the SONiX `20 01` query, so it needs this separate driver |
| **Additional SONiX receivers (hardware untested)** | EPOMAKER Galaxy100 (`342D:E489`, interface 2); RSQ_20055_2.4G (`342D:E411`, interface 1); RK Royal Kludge R75 (`342D:E485`); Redragon Arlokks K742B (`342D:E4BC`); M1 V5 VIA (`342D:E4C2`); Lucky65V2 (`342D:E407`); Lofree Flow2 (`388D:0003`); MSI FORGE TKL W FRIEREN EDITION (`0DB0:0CA0`); Essential75 (`36B0:30BD`); NUT65 (`342D:E51A`); RK 2.4G Dongle (`342D:E487`); WEIKAV MAX102 (`342D:E537`); NuPhy Air75V2 (`19F5:3245`); SKN Qinglong (`362D:D028`); Lemokey Link (`362D:D030`); Wireless Link (`362D:D101`); Spade65-QMK-2.4GHz (`342D:E49F`); MSI FORGE GK600 TKL WIRELESS (`0DB0:8A8F`); ATK A87Pro (`373B:111F`); W-SOFLE keyboard (`55D4:0664`); CM81 Zeno (`FFFE:003D`); Vortex NS75 (`FFFE:0047`); MAD60 (`373B:1053`); Zoom 75 (`6D66:8888`); ATK A98 Pro (`373B:1151`); REKT Hiro 60 (`373B:1193`); ATK YOGO 75 PRO (`373B:11FF`); Meletrix Zoom64 (`6D66:8572`); CIDOO QK104PRO (`36B0:3122`); M1 V5 VIA 2.4G KB (`342D:E4C5`); EPOMAKER TIDE 75 (`342D:E471`); NuPhy Halo75 V2 (`19F5:32F5`); CIDOO QK61 (`36B0:3035`); Linky87 (`36B0:3005`); IO Custom 68 2.4G (`342D:EA80`); wireless 2.4G Dongle (`36B0:2003`); JZM5 (`362D:D107`) | Same battery-only `20 01` query; exact VID:PID and FF60:0061 collection with 33-byte reports required; 2.4G only, no charging indication |
| **Lofree** | Flow 2 84 (OE927) on its `388D:0002` receiver with experimental [LF2-v1 firmware](https://github.com/softerist/lofree). Stock firmware has no supported reading | Same `20 01` request. r2 reports percentage. r3 adds on battery, charging, charge complete or unknown, plus low (6–20%) and critical (0–5%) bands. Notification thresholds remain configurable |
| **36B0 keyboards (PMO / WOBKEY / URX / EVO80)** | PMO (WOBKEY) Wave 75 RGB on the `36B0:3002` 2.4G dongle or USB cable `36B0:3009` (protocol tested on both by the reporter of #343); Aurora 80 (`3004`), PMO P75 (`302B`), PMO 80 (`3012`) on the same dongle or cable (untested); URX Core75 on the dongle (confirmed in HaloBattery); EVO80 (untested) | PMO Hub firmware: `START_COMM` / `GET_BATTERY` (`AA 30`) / `STOP_COMM` on usage page FF60, from pmohub.cn. URX / VIA firmware: VIA custom-get `08 00 07` (channel 0, value 7), from URX HUB via HaloBattery. No charging indication |
| **Sharkoon** | Skiller SGM50W on `260D:1125` (untested) | Same Compx query as the DAREU EM901X (feature report `08`, command `04`; reply `09` on `FF01:0000`); Sharkoon's firmware updater for it is a Compx tool on VID `260D` |
| **iRocks** | M31R on `14A5:C009` (untested) | Same Compx query as the DAREU EM901X (feature report `08`, command `04` on `FF02:0002`; reply `09` on `FF01:0000`), matched by its identical collection layout; level read as a percentage |
| **Zenith** | Zenith Pro on the `260D:1114` 2.4 GHz receiver (battery reading tested; charging untested) or `260D:1143` USB cable (untested) | Same Compx command (`08`, `04`) as an output report on `FF02:0002`; reply `08 04` on the same collection with percent, charging flag and millivolts, checked by the `0x55` byte sum |
| **AJAZZ AK992** | Telink 2.4 GHz receiver `320F:50C3` (tested) | EVision battery query on HID collection `FF1C:0092` |
| **ZOWIE** | EC1/EC2/EC3-CW, DW series (U2-DW, S2-DW ...) and U2 on its 2.4 GHz receiver | Community-documented read-only vendor commands |
| **Royal Kludge (RK)** | MG6 Pro on the 2.4 GHz dongle (`2E3C:00A6` / `00E6`) or USB cable (`2E3C:00A5` / `00E5`) | QiWang 64-byte frame from RK's web driver, `GET_BATTER_VOL` read (percent, voltage, charging) |
| **Royal Kludge (RK) M3** | M3 on its 2.4 GHz dongle (`372E:1019`, hardware-tested) or USB cable (`372E:102A`, untested) | Same BeiYing feature report as EWEADN, from RK's web driver: device basics `4F 81` with sequence number 2 (battery percent and charging bit) |
| **ASUS ROG** | Strix Scope II 96 (RX), Azoth, Falchion keyboards; Keris, Harpe, Gladius, Chakram, Spatha, Pugio, Strix Impact mice; Pelta and Delta II headsets (2.4 GHz dongle); Cetra Open Wireless earbuds (SpeedNova dongle `0B05:1CAC`, L / R / case); the Omni Receiver | ROG HID battery query |
| **Machenike** | L7 Arctic / L7 Mix on the `248A:FF4C` 2.4 GHz receiver or `248A:FF4E` USB cable (both tested) | Read-only feature report `51`, status command `06`; battery and charging. [Protocol notes](docs/machenike.md) |
| **MCHOSE** | L7 / L7 Pro / L7 Ultra (L7 Ultra tested), M7 / M7 Ultra, A7 / A7 Ultra, K7 mice on the 2.4 GHz receiver or USB cable; A5 V2 Ultra (2.4 GHz receiver `3837:100C`, tested), K7 Ultra (2.4 GHz receiver `3837:1001`, tested; A7 V2 Ultra+ `3837:100B` expected to work, issue 227; A7X Ultra `3837:1009`, untested); G3 V2 (2.4 GHz receiver `3837:4245` and USB cable `3837:418C`)<br>K7 V2 Ultra+ on the 2.4 GHz receiver `3837:1014` or on its USB cable `3837:4028` (both tested; the other new-family receiver ids `1018`, `1016`, `102C`, `102D` are untested) | Vendor feature report, inverted payload (protocol from alexfrih/mchose-linux); Realtek `3837` dongles answer the same query with the vid field set to `41E4` (A5 V2 Ultra) or `3837` (K7 Ultra); G3 V2: read-only vendor query on `FF01:0010`.<br>K7 V2 Ultra+: 64-byte report `0x4D`, device-info command `0x0900` on `FF01:0001` (protocol from M HUB's web driver) |
| **MSI** | VERSA 300 ELITE WIRELESS on its 2.4 GHz dongle (`0DB0:9E22`); CLUTCH GM31 Lightweight Wireless (2.4 GHz receiver `0DB0:0D3C`, tested; USB cable `0DB0:0D3B`) and CLUTCH GM41 Lightweight Wireless (receiver `0DB0:0D4C` / cable `0DB0:0D4B`, from an owner's captures) | Read-only vendor query `0F 20` on `FF0D:00B0` and `FF00:0001`; battery and charging flag in one byte (protocol from MSI Center's Gaming Gear module); GM41: passive `A0 xx 07 …` reports on `FF10:0006` |
| **MCHOSE L7 Ultra+** | 2.4 GHz receiver (`5253:1020`, battery level verified) | Inverted status report `0x12`, command `0x06`. The paired mouse reports `3837:4016`. |
| **MCHOSE A5 (first generation)** | A5 Pro / A5 Pro Max on the 1K or 4K 2.4 GHz receiver (`2023:F013`, `2023:F015`, `2023:F018`) or the USB cable (`2023:F017` A5 Pro, `2023:F019` A5 Pro Max); untested here | Read-only battery command `0x83` (page 0) in a 64-byte feature report on `FFFF`, reply marked `0xA1` (protocol from the z750sasr A5 Pro Max web driver and HaloBattery, ids from Klegus/mchose-macos) |
| **MCHOSE headsets** | V9 Pro 2 on the 2.4 GHz dongle (`3837:6011`, tested) | M HUB's read-only "MC" battery frame (report `0x55`, sub-command `0x0B`) on `FF07:0222`; battery and charging flag in one byte (protocol from M HUB's web driver) |
| **MCHOSE V9 Turbo family** | V9 Turbo+ on its 2.4 GHz dongle (`3837:600A`, tested); V9 Turbo Headset (`3837:6009`) and V9 Turbo (`3837:600D`) share the same profile in M HUB and are untested here | Read-only "bare" battery query (report `0x55`, `65 01` without the MC header) on the `FF90:0001` or `FF82:0001` collection; reply `55 65 <level> <state>` with state 2 = discharging, 3 = charging, 4 = full, 26 = asleep (protocol from M HUB's web driver, `audio.v9Turbo.readBattery`). The dock is a separate product (`3837:6008`) |
| **MCHOSE first-generation headsets** | V9 / V9 PRO / S9 PRO / G9 PRO / X9 on their 2.4 GHz dongle (`291D:385D`; V9 PRO tested, the other models share the same dongle id and BLK profile in M HUB) | M HUB's read-only "BLK" battery query (report `0x55`, command `0x65`, `01`) on the `FF90:0001` collection; reply `55 65 <level> <state>` with state 2 (or 0 on some V9 PRO firmware) = discharging, 3 = charging, 4 = full, 26 = asleep (protocol from M HUB's web driver, AUDIO_PROTOCOL_PROFILE.BLK) |
| **VXE V1 and Havit H2039BG headsets** (experimental, untested) | VXE V1 (`10D6:0016`) and Havit H2039BG (`10D6:B011`) on their 2.4 GHz dongles | The `55 65 01` battery read on `FF90:0001` that the ATK N9 V2 dongles answer; listed only once the dongle replies, because other Actions `10D6` dongles never do |
| **Dark Project HS5 V2** (tested) | `DP-HS-1015` on its 2.4 GHz USB receiver (`10D6:B011`) | Read-only `55 65 01` query on `FF90:0001`; the receiver replies `55 65 01 <level>`. No charging flag; the headset remains listed as disconnected while the receiver is plugged in |
| **AULA / MCHOSE / Redragon keyboards** | AULA F75 / F87 Pro / F99; MCHOSE K99 V2, G75 Pro, X75 and the other M HUB keyboards; Redragon Horus Pro / Pro V2 (K618RGB-PRO) on the 2.4 GHz receiver (`3554:FA09`, `41E4:2001`); MCHOSE G98 V2 on the `41E4:2004` receiver (tested, including charging); AULA F75 on the `3554:FA08` receiver (untested); MCHOSE K87 on the `05AC:024F` receiver (BY layout on interface 1, not the SONiX one) | Report 0x13 frame, command 0x4A (MCHOSE and Redragon models identified by command 0x05, as in M HUB); Bluetooth and wired modes not covered. On the G98 V2 the level reads a fixed 50 while the cable is in, so the last real level is shown with the charging mark |
| **MCHOSE K87 V3 / G98 V3** | K87 V3 (battery reported working by the contributor in PR #2934) and G98 V3 (paired model `0x2025` instead of `0x2023`, same layout; issue #4656) keyboards on the `3837:1015` 2.4 GHz receiver; charging transitions, USB and Bluetooth untested here | Read-only modern M HUB device-info command `0x0900`, report `0x4D` on `FF80:0001`; shared with the modern MCHOSE mouse driver, queried every three minutes |
| **MCHOSE keyboards** | G75 V2 on the 2.4 GHz receiver `3837:3033` (tested); the same receiver ships with the G87 V2 and K99 V3 (same protocol, untested); the K87S pairs the same receiver id with a different protocol and is not covered; Mix 87-III on `3837:300D` (same collection, hardware untested) | M HUB's read-only "GLW" func-config query on the id-less 64-byte `0001:0000` collection: request flag `0x55`, command `0x05`, battery in payload byte 32 (bit 7 = charging), additive checksum |
| **Xiaomi Mi Mouse 4 Pro** | On its 2.4 GHz receiver (`2717:50FC`); battery level confirmed against Xiaomi's web driver, charging state not reported yet (issue #4493) | Read-only query `00 16` on `FF03:0000`, as sent by Xiaomi's web driver; reply `00 16 02 01 <percent>` |
| **AULA SC580** | SC580 / SC580X mouse over USB cable (`088D:062E`, tested) or its 2.4 GHz receiver (`089D:062F`, tested) | Read-only command `0x30` (device info) on the 33-byte vendor collection FF02:0000, sum checksum; while charging the mouse reports a fixed 100, so the last level is shown; Bluetooth mode not covered |
| **AULA HERO 68 Air** | HERO 68 Air on the 8K Wireless Receiver (`372E:106C`) | Acknowledged 20-byte frames on usage page FF60 (four data frames and a trailer per message), read-only battery command 0x87, charging flag 0x10 after the level; Bluetooth and wired modes not covered |
| **AULA A7Pro** | A7Pro headset on its 2.4 GHz receiver (`38A6:0001`, tested on Windows) | Read-only HID command `55 65 01` on `FF90:0001`; reply byte 2 is battery percent, byte 3 is external power (`00` connected, `02` on battery). Shows charging below 100% and full at 100% while connected; USB cable mode not covered |
| **EWEADN (前行者)** | S9 Pro / Ultra / Max / Ultra+ on the "Gaming 2.4G" receiver (`372E:1026`, `1033`, `103D`, `1055`; `103D` is also used by the S7 Max / Pro / Ultra; hardware-tested on an S9 Pro 8K `372E:1026`); S9 Pro / Ultra / Max / Ultra+ on USB cable (`372E:1029`, `1027`, `105E`, `108D`) | Read-only feature report `03` on `FF00:0001`: link check `47`, device basics `4F 81` (battery percent and charging bit), from EWEADN's web driver. [Protocol notes](docs/eweadn.md) |
| **Rapoo VT** | VT3 Max Gen 2 (tested); VT9 Gen 2 (tested); other Nordic 54L VT mice exposing the same status interface; legacy VT3 Pro (experimental); VT1 Pro Max (from the owner's USB captures); VT9 Pro receiver (tested) | Passive HID status report `07` on `FF00:0002` (16 or 19 bytes; 13 bytes on some VT3 Max Gen 2 receivers); legacy `BB` restricted to VT3 Pro `1215/4415`, VT1 Pro Max `1233/4433` and VT9 Pro receiver `185A`. Receiver and USB cable, with charging state |
| **Motospeed / Delux / Ajazz** | Motospeed X6, Delux M900 Pro (Xenta models 30/50; legacy 3D), Delux M800 Pro, Ajazz AJ179 family; AJ-series mice on 3151 receivers that are not Rongyuan receivers (the AJ159 APEX 8K dock `3151:5007` is listed under Rongyuan below); AJ139 V2 MC (`A8A5:2255` receiver, `A8A4:2255` cable); AJ139 V3 MC (`A8A5:2266` receiver, same `FF01:0010` collection, hardware untested) | Vendor reports (M900 Pro: passive Xenta events 40/41; AJ-series: 0xF7 status poll, then feature report 0x05) |
| **Incott** | G23 Pro (first generation, hardware-tested on its 8K receiver and USB cable), G23 V2 / G24 (`093A:522C` receiver, `093A:622C` cable) | Pushed status input report 09; 8K receivers wait for the mouse's status instead of using a cached battery reply. Cable and non-8K receivers retain the read-only status feature query as a fallback |
| **Attack Shark and other Chinese brands** | Rongyuan receivers (81 models: Attack Shark R3 and AJAZZ AJ179 Pro on `3151:402D`, K86, X82 PRO HE, Ajazz keyboards, AJAZZ AJ159 APEX on its 8K dock `3151:5007`, some MSI and others; the K86 over Bluetooth is shown as a keyboard); Xenta receivers (Attack Shark X6 / R1, X11, X3 Max, V3 Pro, V6, X8 Pro, G3 Pro, and the IO Nova SE on `1D57:FA60`; G3 Pro USB cable `1D57:212C` shows charging; the X6 also on `1D57:FA61`, untested); Semico 1A2C keyboards (Attack Shark X98 on `1A2C:8FFF` dongle, tested, and `1A2C:A034` cable; AJAZZ AK820 Max Plus on `1A2C:8FFF` / `1A2C:A036`) | Rongyuan status report; on AJAZZ receivers (`3151`) the mouse model (AJ159 / AJ179 PRO, APEX, MC PRO) from its device id; Xenta passive broadcasts; Semico read-only `0x0E` status query (`AA 55 CC 33` on `FF02:0002`; charging flag omitted because X98 reports `state=1` both on battery and while charging) |
| **Wraith** | W1 / W1 Freestyle (`093A:522C` receiver, `093A:622C` cable; same ids as Incott, told apart by the model code) | Read-only per-button reads `86` (feature report 09) over all buttons, then the pushed status input report 09 |
| **Fantech** | Helios Go XD5 (wired `25A7:FA7B`, dongle `25A7:FA7C`); Raigor III (tested), Raigor II WG10 and other generic 2.4G Mouse devices on the reused `1EA7:0066` / `1EA7:0064` dongle, and the `32C2:0064` / `32C2:0066` 2.4G Mouse dongles with the same collection (untested) | Helios Go XD5: vendor feature report `08`, command `04`, sum-to-`0x55` checksum. Raigor/2.4G Mouse: read-only `B5` status-page query on `FFB5:0001`, chunk `94` = last reported percent (may be stale while asleep, off or charging; no charging state) |
| **Solakaka** | SM809 Pro wireless mouse (ELAN controller) on its 2.4 GHz receiver (`04F3:026F`) or USB cable (`04F3:026E`), hardware-tested on both | Passive report `04` on the `000A:0000` input collection (32 bytes), pushed about every 5 s: percent at byte 4, charging flag at byte 5, active-link flag at byte 1. Receiver and USB cable share one entry, with charging state |
| **Sony** | DualShock 4, DualSense, DualSense Edge (USB, Bluetooth, wireless adapter); INZONE H9 II and H5 headsets; INZONE Buds (USB-C dongle); INZONE H9 / H7 first generation (`054C:0E53` dongle, tested on an H9) | Input report; INZONE vendor protocol (H9 / H7: same packets over the dongle's USB serial port, so INZONE Hub must be closed) |
| **Fractal Design** | Scape headset on its 2.4 GHz dongle or USB-C cable | Vendor `GET_DEVICE_STATE` query from Fractal's Adjust Pro web app (usage page FF00) |
| **Jabra** | Every Jabra headset that speaks the GN Protocol (Evolve2 / Evolve3 and others), on its own USB cable or behind a Jabra Link dongle; no product id list, DECT bases (Engage, PRO 9xx, GO 6400, Link 400) left out; name read from the headset | GNP status query (class 12 / op 02) on usage page FF00, usage 05 or 01, at GNP address 08 (USB) or 04 (dongle) |
| **Flydigi** | Vader 5 Pro / 黑武士 5 Pro (`37D7:2401`), 2.4 GHz receiver or USB; Apex 5 (`37D7:2501`), 2.4 GHz receiver or USB | Vendor HID info query on `FFA0:0001`; 0–5 battery level mapped to 0–100% in 20% steps, with charging state; no Space Station service required |
| **GameSir** | Nova Lite, Nova 2, Nova 2 Lite on the 2.4 GHz receiver; Nova 2 Lite on USB; G7 Pro (tested: Zenless Zone Zero edition, receiver `3537:105E`) and other GameSir pads in Xbox (GIP) mode; G7 Pro 8K (Aimlabs) on `3537:10C5` / `10C6` / `10B8` (`10B8` untested); Cyclone 2 (XInput mode, receiver or cable); Cyclone Pro on its 2.4 GHz dongle (`3537:1015`, pair the pad with Windows over Bluetooth once); G8+ over Bluetooth (tested on Windows, Switch / DS4 / Android mode); Nova Vision (`3537:1141` / `10BD`), T3XS (`105A` / `10BE`), Cyclone 3 (`10ED` / `10EF`) and N3S (`10E8` / `10E9`), untested (#2787) | Vendor device-info query (usage page FF7A); Windows.Gaming.Input battery report (real %) in Xbox mode; Cyclone 2: vendor battery request (usage page FFF0); Cyclone 3 / N3S: vendor base-info query (usage page FF7A); Cyclone Pro / G8+: GameSir app base-info request (`01 01`) over Bluetooth LE (service `0x8650`, characteristic `0x865F`) |
| **GameSir SAPJoy** | Super Nova / NovaPro (`3537:103E` receiver, tested; `3537:100E` cable, untested); Tarantula Pro (`3537:103E` / `3537:1050`, untested) | Read-only device-info query on `FFA0` with battery and charging; matching cable/receiver addresses share one reading ([protocol notes](docs/gamesir_sapjoy.md)) |
| **8BitDo** | Ultimate 2 Wireless (X-input `2DC8:310B` tested on 2.4 GHz dongle and USB cable, D-input/Bluetooth LE `2DC8:6012`: hold B while turning it on, tested, firmware 1.03+, dongle / USB cable / Bluetooth), Ultimate 2C Wireless, Ultimate 3-mode, Ultimate 2.4G, Ultimate Bluetooth, Pro 3, Pro 2, SN30 Pro, SF30 Pro, `2DC8:3106` (Ultimate Wireless / Pro 2 wired, untested); Retro 87 Mechanical Keyboard on its 2.4 GHz receiver (`2DC8:202E`, tested) or USB cable (`2DC8:2028`, tested); Ultimate 3 Controller for Xbox (`2DC8:2072`, Xbox (GIP) receiver, tested) | Vendor HID status query (`FF7A`/`FFA0`) and SDL gamepad input report `01`/`04`, with charging state; Ultimate 3 for Xbox: Windows.Gaming.Input battery report (real %, charging); Retro 87: status requests `81 04 0B` / `81 04 0A` on `FFA0` ([protocol notes](docs/8bitdo_retro87.md); Retro R8 mouse and Retro 18 Numpad not supported yet) |
| **BEITONG** | KP20 / BTP-KP20 on its 2.4 GHz receiver (`20BC:5128`, XInput mode, tested), KP40D / BTP-KP40D on its receiver (`20BC:515C`, XInput mode) and KP40 / BTP-KP40B (鲲鹏 40) on its receiver (`20BC:5146`, XInput mode, tested) or USB cable (`20BC:5145`, untested); BEITONG iControl not required | Vendor "get base info" query on usage page `00FF` (report `02`, nibble-scrambled payload), with charging state |
| **BigBigWon** | Armor X Pro on its 2.4 GHz dongle (tested) | Battery Service over the controller's Bluetooth LE side, read without pairing; charging is guessed from a rising level |
| **Samsung** | Galaxy Buds, Buds+, Buds Live, Buds Pro, Buds2, Buds2 Pro, Buds FE, Buds Core, Buds3 / Buds3 Pro / Buds3 FE (Bluetooth) | Status frame the earbuds push on Samsung's RFCOMM (SPP) service, read-only. The tray shows the lower earbud; the tooltip lists left, right and case. The Galaxy Buds app must be closed |
| **Nothing / CMF** | Nothing Ear (3a) (tested), Ear (a), Ear (2), Ear, CMF Buds (Bluetooth) | Read-only `0xC007` battery query on Nothing's NT Link RFCOMM service (`aeac4a03-dff5-498f-843a-34487cf133eb`). The tray shows the lower earbud; the tooltip lists left, right and case |
| **Sony** | WH-1000XM4 (tested), WF-C510 (tested), WH-1000XM3 / XM5, WF-1000XM3 / XM4 / XM5, WH-CH720N, LinkBuds and other Headphones Connect models (Bluetooth) | Read-only battery query on the Sony Headphones Connect RFCOMM service (`96cc203e-5068-46ad-b32d-e316f5e069ba`, or `956c7b26-d49a-4ba8-b03f-b17d393cb6e2`), protocol v1 (`10` / `11`) or v2 (`22` / `23`). Earbuds show the lower earbud; the tooltip lists left, right and case |
| **Akko** | Akko Air 01 (`3151:5006`, 2.4 GHz receiver, tested) and Akko V9 Dash Pro (`38EE:000C`, 2.4 GHz receiver, tested)<br>Akko Dash V9 Ultra (`38EE:000F`, 2.4 GHz receiver, tested)<br>Akko "2.4G Wireless Keyboard" receiver (`25A7:2420`, 2.4 GHz receiver, `FD` / `FB` tested) and the keyboards behind it (御斧 / ROYALAXE R87, R100, Y98) | Air 01: Rongyuan `0xF7` status report; V9 Dash Pro: read-only 64-byte `0x1A` status query on `FF1C:0092` with charging state.<br>Dash V9 Ultra: read-only 64-byte `0x1A` status query on `FF1C:0092`<br>Keyboard receiver: read-only `FD` / `FB` feature-report queries on `0001:0006` of interface 0, as Akko's web driver reads them; the `0x83` status query of the ROYALAXE R87 is tried first ([protocol notes](docs/akko_keyboard_receiver.md)) |
| **Anker Soundcore** | Soundcore headphones and earbuds over Bluetooth (Life Q20/Q30/Q35, Space Q45/One/One Pro/A40, Liberty 2/3/4/4 NC/4 Pro/5, Life P3/A3i/Dot/Note, P20i/P30i/P40i/R50i, Sport X10/X20, AeroFit...) | Soundcore vendor RFCOMM control channel or Google FastPair stream (read-only). Works even when Windows Hands-Free AG is disabled; dual levels for TWS earbuds |
| **MOONDROP** | GM01 Pro headset on its 2.4 GHz dongle (`35D8:0133`); on its USB cable it shows as charging with the last level | WalkPlay vendor read command on report `4B` (read-only) |
| **VGN** | OMNISOUND (ZHOUTING) headset on its 2.4 GHz dongle (`372E:10BB`, tested) | V HUB "ZHOU" query: output report `55` with payload `65 01` on the control collection `000C:0001` (32-byte input, 64-byte output reports); the percentage comes back in the reply (read-only) VGN / VXE mice and keyboards on their 2.4 GHz receivers (read-only battery query, see `docs/vgn.md`) |
| **JBL** | Quantum 650 Wireless (tested, 2.4 GHz dongle); Quantum 520, 650X, 850, 950, 950X Wireless (dongle or USB cable, same protocol, untested)<br>Quantum 350 Wireless (tested on Windows with the `0ECB:206B` 2.4 GHz receiver); Quantum 610 Wireless (`0ECB:205C` 2.4 GHz dongle, untested on Windows); Quantum 360 Wireless (`0ECB:2115` 2.4 GHz dongle, untested); Quantum 810 Wireless (tested on Windows with the `0ECB:2069` 2.4 GHz dongle, level matches QuantumENGINE); Quantum 910 Wireless (`0ECB:2088` 2.4 GHz dongle, tested by a user); Quantum 600 Wireless (`0ECB:203C` 2.4 GHz dongle, untested)<br>Flip 7 (`2107`) and Charge 6 (`20E3`, tested on Windows) Bluetooth speakers | 520/650/650X/850/950/950X: JBL "HIDV3" device-info query for the battery feature (usage page FF12), with charging state.<br>350/600/610/360/810/910: HIDV1 feature reports for wireless connection and battery percentage.<br>Flip 7 / Charge 6: read-only `AA 11 00` speaker-info query over Bluetooth LE (Harman `0057`), with charging state |
| **iKF** | V11 Pro (`38B1:3411`, 2.4 GHz receiver, tested), King G (`38B1:3412`), 影刺 Pro (`38B1:3418`), V11 Pro 2.0 (`38B1:3419`), V11 Turbo (`38B1:341A`) on their 2.4 GHz receivers; the four other models share iKF Hub's protocol and are untested in BatteryHub | Read-only 64-byte `FA 0C` battery query on `FF00:0001`; reply key `0C` holds the percentage in its second byte, no charging state ([protocol notes](docs/ikf.md)) |
| **Xbox** | Controllers on the Xbox Wireless adapter, USB or Bluetooth; headsets plugged into a controller | Windows.Gaming.Input battery report (real %), XInput fallback |
| **Switch Pro-compatible** | Controllers presenting as `057E:2009` (tested: GameSir Tarantula Pro via the 2.4 GHz receiver in Switch mode) | Five battery levels from HID report `0x30` after Steam Input or another host enables full reports |
| **Apple AirPods / Beats** | AirPods Max (tested, `200A` Lightning and `201F` USB-C), AirPods Pro 3 (tested, `2027`), AirPods Pro 1 / 2, AirPods 1–5 and Beats headphones/earbuds; Beats Pill (2024, `201A`) as a single-battery speaker | Optional 1% readings over AAP L2CAP when a Windows AAP bridge driver (`NTPodsAAP`, `PodPilotAap` or `MagicAAP`, see [AirPods AAP notes](docs/airpods-aap.md)) is installed and Bluetooth Classic is connected; falls back to BLE "proximity pairing" (`0x07`) broadcasts (10% steps with charging state, matched to the paired model) |
| **Phones (Phone Link)** | Any Android phone linked with Microsoft Phone Link, over Wi-Fi or Bluetooth (tested: Nothing Phone (4a) Pro) | Battery and charging state from Phone Link's Windows 11 Start menu card (`StartMenuCompanion.json`); no Bluetooth needed |
| **DEXP** | GS Flare on its `32C2:0027` 2.4 GHz receiver (untested, protocol from USB captures in issue #4205) | Output report `0E 20` on the vendor collection `FF0F:0001`; reply byte 8 holds the level (bit 7 = charging), byte 9 bit 7 the link state. Read-only |
| **Darmoshark** | M3 (`248A:FF30`) and M3S (`248A:FF31`) on their 2.4 GHz receivers on Windows<br>M3S Pro on the Nordic 1K receiver (`1915:0723`) | M3/M3S: HID feature report for mouse identity and battery.<br>M3S Pro: vendor HID status query on the `FF0A` collection |
| **WAIZOWL** | OGM Wireless on its 2.4 GHz receiver (`1915:0727`, tested on Windows) | Checksummed Nordic battery query on `FF0A:0001`; no configuration writes |
| **Alienware** | AW920H headset on its 2.4 GHz dongle (`413C:A515`, tested); Pro Wireless Gaming Headset on its 2.4 GHz dongle (`413C:A529`, same collection, untested); over Bluetooth it is covered by the Bluetooth row | Vendor query `06 C0 0A` on `FF13:0001`, reply report `07` with an XOR checksum; level, charging and critical-level fields as decoded by Alienware Command Center's AW920H plugin |
| **Niceboy** | MW400 on its 2.4 GHz receiver (`248A:FA02`, tested) | Read-only report `05` query `24 FA 48`; battery voltage mapped to 10% steps with the vendor app's table, charging flag |
| **GAMEBOOSTER** | GB-WM18W (Inferno gaming mouse, product string `G75`) on its 2.4 GHz receiver (`36A4:4001`, tested) or USB cable (`B6A4:4000`, tested including charging); `36A4:4000` and `B6A4:4001` from the vendor app untested | Read-only feature report `06` query `81` on `FF01:0001`, from the vendor app; reply byte 10 holds the level (bit 7 = charging), byte 9 the receiver link state. An empty reply while the mouse sleeps keeps the last level |
| **Bluetooth** | Anything that shows a battery in *Settings → Bluetooth & devices* (earbuds, headphones, BLE mice and keyboards). Google Fast Pair earbuds (Jabra Elite 8 Active tested; Pixel Buds and many Sony / JBL / Bose models) also get left, right and case levels | Windows device property; Fast Pair battery broadcasts (BLE service data `FE2C`), matched to the paired device by Bluetooth address |
| **Generic HID** | Devices reporting the standard HID *Battery Strength* usage | HID usage page 0x06 / 0x85 |
| **HeadsetControl** | [Every headset it supports](https://github.com/Sapd/HeadsetControl#supported-headsets) (Audeze, Jabra, Sony INZONE, newer Logitech and more) | Bundled; runs `headsetcontrol -o json` |
| **MAONO PD200W** | 2.4 GHz receiver (352F:040E) | Battery percentage; hardware-tested |

**Added from device requests:**

"Confirmed" means an owner captured or read this device's battery with this protocol; this version itself has not been run on it. Everything else has the same HID layout as a device the protocol is known from and is untested on hardware: it may show nothing. All queries only read. Please report what you see.

| Vendor | Devices | How |
|---|---|---|
| **ATK / VXE** | NK 8K NANO dongle `373B:11DC`; 8K dongles `373B:12F5`, `373B:12CD`; 1K dongle `373B:10F0`; on the cable: A9 PRO MAX 2.0 NK `373B:11DB`, `373B:1264`, A9 PLUS 2.0 NK `373B:1224`, `373B:1263`, A9 2.0 NK `373B:1223`, A9 3.0 NK `373B:1305`, PHANTOM ULTIMATE `373B:1312`, A9 PRO `373B:112D`, VXE R1 SE+ `373B:12DC` | BitMouse and Holtek queries, assigned per product by ATK HUB |
| **AJAZZ / Inphic** | NearLink receivers: AJ159 `7768:6426`, AJ159 NL `7768:6D26`, AJ159 NL P `7768:6D25`, AJ179 NL `7768:642D`, AJ179 NL P `7768:642E`, SLE `7768:6438`; Inphic IN9 SLE `7768:642C`; AK820 MAX dongle `0C45:FEFD` | NearLink status exchange; SONiX dongle query |
| **Audeze** | Maxwell 2 dongles `3329:4BA8`, `3329:4BA9` | Airoha RACE battery query |
| **AULA** | SC580 SE receiver `248D:5B5F` and cable `248D:5B5E` (receiver confirmed); F87S dongle `0C45:FEF9` (confirmed) | Feature report `0C`; SONiX device info |
| **CHERRY** | PIXIU 75 `046A:01E4` (confirmed by BatteryWatch), PIXIU 75 Pokemon `046A:01F9`, PIXIU 98 `046A:01E8`, MX 8.3 `046A:01DB` / cable `046A:01DA`, MX 8.2 TKL `046A:00EC` / cable `046A:00E5`, MX 8.2 Xaga `046A:01C3` / cable `046A:01C2`, MX 2.0S `046A:01AC`, MX 2.0S Pro `046A:01E0`, MX 3.0S Pokemon `046A:01CF` / cable `046A:01CE`, MX 3.0S Pro RGB `046A:0305`, MX 10.1 `046A:01F1` | Same query as the MX 3.0S |
| **Corsair** | Sabre v2 Pro Ultralight `1B1C:2B28`, Sabre v2 PRO WIRELESS CF `1B1C:2B35` | Compx |
| **DAREU** | A950 GM `260D:1175`, AE6 V2 `260D:1261`, AE7 `260D:1257`, A950G `260D:1118`, A950 Pro `260D:1112`, A950 WING `260D:1334`; receivers `260D:1108`, `260D:1115`, `260D:1156`, `260D:1219`, `260D:1227`, `260D:1288` | Compx |
| **Darmoshark / WAIZOWL / Orbital and others** | M3 Pro Max on `1915:0723` (confirmed) and `1915:073A`, M3 ULTRA `1915:0805`, M3 Micro Pro `1915:073E`, M3 Micro V2 `1915:0809`, receiver `1915:0801`, 4K dock `2023:F006`; OGM 8K `1915:0728`, OGM V2 `1915:07A0`, OGM Cloud XS `1915:07A3`; Pathfinder `1915:0746`, `1915:080C`; Beast One Pro `1915:0810`; HM420 `1915:074E`; LA-1 `1915:0724`; TRIAINA 8K `1915:3301` | Darmoshark Nordic battery request; DriverCore for the 4K dock |
| **Ducky / Varmilo / Lofree** | One X `3233:0018`, `3233:001A`, One X Mini `3233:001C`; Varmilo receiver `3783:9001`; Hyzen 67 `388D:0025` | EVision keyboard query, every 10 minutes |
| **ENDORFY** | LIV Plus `3738:00AE` (confirmed), `3299:00A6`; LIV `3738:00B0`, `3738:00B1`, `3738:00B2`; Celeris 1800 `3738:00BD`; Thock V2 `3738:00C7`, TKL `3738:00C1`, Compact `3738:00C3`, 75% `3738:00C5`; Viro `3738:00EE`, `3738:00F0` | Compx, EVision and Airoha RACE |
| **EVision keyboards** | IQUNIX receiver `320F:5048` (confirmed); Redragon K719 PRO `320F:511C`, K552 Wireless `320F:22AA`; Akko `320F:5152`; CMK NX108 `320F:50BD`; receivers `320F:50A0`, `320F:50C1`, `320F:50E5`, `320F:5125`; Legion K7 `17EF:614B`; XiaoXin K5 Pro `17EF:61A2`; Xiaomi MK71 Pro `2717:50A9`; Rapoo V500PRO `24AE:407B` | EVision keyboard query, every 10 minutes |
| **Fuhlen** | D60s receiver `088D:052F` and cable `088D:052E` | Feature report `0C` |
| **HATOR / HELLYBERRY** | Pulsar 3 PRO `379A:3904` (confirmed), Pulsar 3 `379A:3907`, `379A:3906`, Pulsar 3 Ultra `379A:3901`, Pulsar 4 `379A:3930`, Quasar 3 `379A:0CF0`, `379A:0CEF`, Quasar 3 Ultra `379A:3308`, Quasar 3S PRO `379A:3331`, Stellar `379A:3608`, Pulsar `258A:002E`, Icefall Mecha TKL `379A:0903`; HM47 `379A:A202` | Compx; Sinowealth and EVision |
| **HECATE** | G2M PRO `35BB:D011`, G5M Pro `35BB:D013`, G5M Ultra `35BB:D017` | Compx |
| **Lenovo Legion** | M6X `17EF:61AF` (confirmed), M6X Pro `17EF:61B7` | Feature report `0C` |
| **MCHOSE** | G3 Mouse on `0BDA:4762` (confirmed); A7 V3 Pro cable `3837:4031`; AX5 `2023:F024`; G87 V2 `3837:201B`; Z75S `258A:01BB` | A5 Ultra and M HUB queries; DriverCore; BY keyboard query |
| **MOJHON** | BLITZ 2 `413D:2104` (confirmed) | Register 04 read |
| **Ninjutso** | Sora V2 8K `1915:AE8A`, `1915:AE8C`, `1915:AE12`, `1915:AE14`, `1915:AE16` | Same query as the Sora V2 |
| **Pwnage / ThundeRobot / Noir** | StormBreaker `3662:2004`, Trinity CF `3662:2006`; ML903 `2022:2865`, `2022:2867`, `2022:2869`; M2 Pro `2023:F038` | DriverCore |
| **Rapoo** | VT9 PRO `24AE:1205` (confirmed), `24AE:1211`; gaming receivers `24AE:1214`, `24AE:1227`, `24AE:1230`, `24AE:1231`, `24AE:1235` | Listens to the mouse's status reports, sends nothing |
| **Razer** | Nari Ultimate `1532:051A`, Nari Essential `1532:051E` | Same query as the Nari |
| **Royal Kludge and others** | RK-S98 `258A:0150`, RK-M75 `258A:0148`, X98 `258A:0233` | BY keyboard query |
| **SONiX 2.4 GHz keyboards** | WEIKAV NUT21 `0C45:FEFA`, NUT108 `342D:E554`; MonsGeek M1 V5 VIA `342D:E4D2`, M2 V5 VIA `342D:E4D3`; Akko Gem 01 `342D:E4E3`; iLovbee B98 `342D:E494`; Lucky65 V3 `342D:E538`; RK dongle `342D:E453`; receivers `342D:E406`, `342D:E421`, `342D:E50A`, `342D:E543` | SONiX dongle query |
| **Turtle Beach** | Kone XP Air dongle `10F5:5017` (confirmed); Stealth 600X Gen 3 `10F5:2232` (confirmed), `10F5:223C`, `10F5:2235`; 600P `10F5:2238`, `10F5:2242`; 600PC `10F5:224C`, `10F5:224E`; 700X `10F5:2267`; 700P `10F5:226B` | Kone XP Air query; Swarm II status document with charging state on the Stealth 600 |
| **WLMouse** | HUAN `36A7:A863` / cable `36A7:A864`, HUAN M `36A7:A859`, STRIDER `36A7:A872` / cable `36A7:A873`, Beast MAX cable `36A7:A881`, YING cable `36A7:A875` | Status command `83` |
| **More EVision mice** | HECATE G3M PRO `320F:706E`, HECATE G3M PRO `320F:706B`, HECATE G3M PRO `320F:7065`, HECATE G4M PRO `320F:7063`, HECATE G4K `320F:7067`, HECATE G5M Pro `35BB:D00B`, HECATE RX01 `35BB:D00F`, Delux wireless mouse `320F:225B`, Delux M700 PRO+ `320F:228A`, Delux wireless mouse `320F:2260`, L8 Max `320F:2284`, L8 Max `320F:225F`, Wireless Gaming Mouse `320F:2261`, Wireless Gaming Mouse `320F:227C`, Wireless Gaming Mouse `320F:222F`, Kondor SG7 `320F:2298`, CB Umbra `320F:22B5`, F18 wireless mouse `320F:22AF`, AJAZZ AJ199 PRO `320F:2275`, Lenovo Legion M410 `17EF:6197`, Lenovo Legion M410 `17EF:6198`, Lenovo Legion M220 `17EF:627F`, WALLHACK M-001 `3879:1110` | EVision query as sent for the Redragon M999 |
| **More FFB5 dongles** | HyeKu keyboard `276D:1101`, HP Engineer 1 `276D:3507`, Vandrox Rush `276D:2068`, Rexus QZ10 `276D:1902`, 2.4G Mouse `276D:3501`, A4Tech wireless device `09DA:0025`, UGREEN wireless mouse `2B89:0043`, UGREEN MU006 `2B89:6209`, UGREEN wireless mouse `2B89:0912`, UGREEN wireless mouse `2B89:6206`, HP 330 combo `03F0:6341`, HP 150 Wireless Mouse `03F0:6241`, HP M290 `03F0:0066`, Trust GXT 929 HELOX `145F:0326`, Trust VAIYA Keyboard `145F:0343`, Wireless Gaming Keyboard `1956:3005`, Lenovo KN210 `17EF:6242`, CHERRY MW 2300 `046A:C124`, ELECOM Silent Keyboard `056E:10AD`, ELECOM Precisionist `056E:01C8`, Nacon GM-190 `3285:0F04`, Multi-Device Keyboard and Mouse `3938:1283`, MIIIW wireless device `3044:EAC6`, Xiaomi wireless mouse `2717:5023`, HONOR wireless mouse `339B:4702` | Raigor status page |
| **More SONiX / QMK dongles** | QingNiao 75 `362D:1310`, QingLong 4.0 `362D:1313`, Qingniao 75 HE `362D:1316`, QingLong JT Ultra 8K `362D:1329`, QingLong 4.0 Ultra 8K `362D:132B`, JamesDonkey A3 HE `362D:150C`, EVO80 `36B0:300E`, EVO75 `36B0:30A9`, ESSENTIAL75W `36B0:30C3`, CIDOO QK75 `36B0:30CC`, Impact 80 JIS `36B0:30DB`, NuPhy Air96 V2 `19F5:3265`, Terra Nova 2.4G `342D:E40B`, Zoom75 ireless `1EA7:CED3`, Jiffy 75 LP `222C:111C`, MMD KM40 `28E9:3199`, Bread65V2 `28E9:CB0C`, HY64_V2_2.4G `28E9:CB66`, IQUNIX EV63 `3869:63E1`, IQUNIX EV63 `3869:7C18`, Rockfall 3 Wireless `379A:0303`, QK80 MK2 `514B:4D02`, ONIONITE87_2.4G `A1C3:B0BB` | SONiX dongle query |
| **Philips, AJAZZ, EWEADN and others** | Philips Evnia mouse `25AA:2012`, Philips Evnia mouse `25AA:2010`, Armaggeddon GMK-100 `04E8:7021`, Firewing K81 `A8A6:3353`, WirelessDevice `A8A8:3355`, AJAZZ wireless mouse `A8A4:2266`, EXX 8K mouse `1209:3A88`, EWEADN 8K mouse `1209:5A87` | MCHOSE G3 query |
| **HUAWEI** | HUAWEI Mouse GT `12D1:10DD`, HUAWEI Mouse CD28S `12D1:10DB`, HUAWEI wireless mouse `12D1:10E5`, HUAWEI Mouse HH26K `12D1:10E3` | NearLink battery query |
| **Rapoo** | V30 PRO 4K `24AE:1213`, VT960PRO `24AE:1845`, `24AE:184B`, VT9PRO Mini `24AE:1861` | Listens only |
| **Higround / EVGA / Legion M500 / Semico** | Higround wireless mouse `35AB:0004`, Higround wireless mouse `35AB:0005`, EVGA X20 `3842:2402`, Lenovo Legion M500 `258A:009A`, USB Gaming Keyboard `1A2C:A047`, 2.4 Wireless Device `1A2C:8FF0` | DriverCore, Sinowealth and Semico queries |
| **GAMEBOOSTER-type mice** | AULA SC580 EVO `B6A4:40C1`; Fantech KANATA Wireless WG9RD `B6A4:40A1`; EWEADN G2 SE `B6A4:4091`; SXS W909 `B6A4:4101`; W908 `B6A4:4100`; GPW-II `36A4:4081`; EGA M15 `36A4:4080`; FURYCUBE G11 `B832:0011` (query and reply captured by an owner; exact level not verified), `B832:0010` | GB-WM18W status query |
| **ZhuAudio / DaiLing** | ZG4, G3 receiver `3654:5055` | Level push decoded from an owner's USB capture (issue #5026); this reader has not been run on the headset. No charging state |
| **XIBERIA / crociris headsets** | K03S `36F9:F016`, `36F9:C009`, `36F9:C010`, K03S V2 PRO `36F9:F027`, K06S `36F9:F002`, T10 `36F9:F001`, T7 `36F9:F008`, T7 GT `36F9:F009`, DM01 MAX `36F9:C004`, WG600S `36F9:C006`, WG800 `36F9:C007`, WG550 `36F9:D009` | The three queries known for XIBERIA receivers; no charging state on some |
| **C-Media and other `55 65 01` headsets** | Lunacy Louder `0D8C:033B`, XIBERIA S21GS PRO `0D8C:0331`, K03S Wireless 7.1 `0D8C:0347`, Graphite 2 Pro `0D8C:0379`, Lomz Clear W `2B0D:0168`, Crave Pro Wireless `3299:2725`, Corsair HS35 v3 `1B1C:2A13`, VXE V1 `10D6:0019`, AULA A8 `38A6:0020`, AULA A7 `38A6:0002` | BLK battery query, as on the MCHOSE V9 PRO |
| **HECATE headsets** | G5 Wireless `35BB:A008`, G5 Max `35BB:A228`, G4 Max `35BB:A22D`, G3 Max `35BB:A226`, `35BB:A22B`, G3 Wireless `35BB:A220`, G2 Max `35BB:A239`, GX03 Ultra `35BB:A217`, GX05 Master `35BB:A221`, AIR 3 `35BB:A213`, SX50 `35BB:A250` | Same query as the G5 Max `35BB:A00B` |
| **Serial-port headsets** | Fuxi-H6 / E-Dra EH496W `3206:0861`, Edge Wireless `3206:0871`, H898 `3206:0881` | ATK N9 Pro serial protocol, only on units that have a COM port; the maker's app does an extra handshake first, so these may stay silent |
| **Razer** | Kraken V4 `1532:056C`, Kraken V4 Pro `1532:0568`, Kraken Kitty V3 Pro `1532:0588`, BlackShark V2 HyperSpeed on its cable `1532:056E`; BlackShark V3 for Xbox `1532:0A58` / cable `1532:0A51`, for PlayStation `1532:101E`, V3 Pro for PlayStation on its cable `1532:101C`; V3 X for Xbox `1532:0A5B`, for PlayStation `1532:1021` | Same queries as the BlackShark V2 HyperSpeed, V3 and V3 X |
| **HyperX** | Cloud Flight 2 `03F0:0AC1`; Pulsefire Haste 2 Pro `03F0:0CBD` | Same queries as the Cloud III Wireless and the Haste 2 |
| **NearLink mice** | L8 Max `369B:0044`, `369B:0144`, L8 Max 8K `369B:0014`, ML903 `369B:0023`, Metapanda P1 `369B:00B3`, IQUNIX Q101 MS `369B:0184`, BlackShark `369B:0304`; G03 Pro 8K `363C:FF99`, G03 Ultra 8K `363C:FF9F`, G04 Air `363C:FF93`, G04 Pro 8K `363C:FF9B`, G04 Ultra 8K `363C:FF9D`; AJAZZ `363C:ED00`, `A8A9:2222`; Rapoo `24AE:186A`; HUAWEI CD26-R `12D1:10D8`; X7s Pro Max `3973:0213`; CHERRY M50 `046A:01D3` | Same query as the Thunderobot ML903 |
| **Valkyrie, MCHOSE, RK and other BeiYing mice** | Valkyrie M1 Pro `374A:A302`, M2 `374A:A305`, M2 Pro `374A:A307`, `374A:A308`, M3 `374A:A312`, `374A:A313`, M3 Pro `374A:A315`, `374A:A316`; MCHOSE G7 Max `41E4:1001`; Zircon 880 Pro `331A:503F`; RK MG5 `372E:103F`; PIAO 88 Pro `372E:10C5`; EWEADN S7 Ultra `372E:106E`; ML9 MINI 8K `372E:101C` | Same query as the EWEADN S9 and RK M3 |
| **Rapoo** | VT2 Max `24AE:1423`, VT7 Max cable `24AE:4616`; receivers `24AE:1601`, `24AE:1844`, `24AE:1846`, `24AE:1847`, `24AE:1849`, `24AE:1851`, `24AE:1870`, `24AE:1871` | Listens only |
| **VGN / LB / MCHOSE keyboards** | V87Pro V2 `391D:2A06`, V98Pro V4 `391D:2A0A`, Hi87 Pro `258A:02D7`; on the cable: G87 V2 `3837:2015`, K99 V3 `3837:2020`, G75 V2 `3837:2021` | VGN HUB and M HUB queries |
| **Other mice** | Hitscan 8K `3770:0300`, ATK ZERO+ `373B:129E`, CHERRY MW 5500 `046A:0133`, MSI VERSA MLG `0DB0:E52E`, MSI VERSA 300 `0DB0:CBE2`, Lenovo MK9 Pro `17EF:61E7`, Trust REDEX V2 `145F:0320`, HUAWEI CD26 SE `12D1:10D1`, Akko 8K `38EE:0028`, VAXEE XE-S `3057:1007`, L7 Mix 8K `0BDA:FFE6`, AGM535R `0BDA:FFE7` | The query of the driver whose HID layout they share |
| **More 2.4 GHz mice** | DAREU receiver `260D:1026`, EH755 `260D:2013`; Endorfy receiver `3299:0074`; SPC Gear LIX Plus Wireless `3299:5406`; G-Wolves Hati S `33E4:00AA`, HSK Plus ACE `33E4:001A`; Legion R360 `3554:FD01`; Carbon Wireless `3554:FD13`; Studio Pro WHG03P `292B:F112`; Xtrfy MZ1 `25A7:FA92`, `25A7:FA93` (levels up to 10 % are not shown: the scale is ambiguous); Rapoo VT9SE PLUS `24AE:189E`, `24AE:1856`, `24AE:1869`, `1956:3001`; Pulsar dongle `484D:1002`; Scyrox V12M Ultra `395A:000A`, V12L Ultra `395A:0008`, V12L `395A:0004`; Legion M5 `17EF:617E`, M5 Pro `17EF:618B`, M7 `17EF:6166`; AULA X9 Pro `320F:22BA`, X9 Ultra `320F:22B6`; Akko `38EE:0024`, `38EE:000D`; `36A7:A887`, `3662:0002` | The query of the matching driver |
| **More MCHOSE** | R9 `3837:6013`; V9 PRO `0D8C:0343`; G9 PRO `0D8C:05C7`; V7 Pro `3837:101D`; on the cable: A5 V2 Ultra `41E4:1102`, A7X Ultra `3837:4011`, A7 V2 Ultra+ `3837:4021`, AX5 V2 `3837:4010` | M HUB queries |
| **More keyboards** | VALKYRIE VK 99 Max V2 `374A:A281`; HELLYBERRY HK75PW `379A:A009`, HK75WL `379A:A006`; LORGAR KBP70TKLW `258A:01E4`; Logitech Alto Keys K98M Plus on the cable `046D:C36D` | RongYuan, BY and HID++ queries |
| **Logitech / SteelSeries / VALKYRIE mice and headsets** | X3 SUPERSTRIKE `046D:C0A9` and G305 X `046D:C0A4` on the cable; Aerox 9 Wireless WOW Edition `1038:1874`; Arctis Nova 5X `1038:2264`; Arctis Nova 7 WOW Edition `1038:22AB`; VK M5 EVO `374A:A334` | HID++, SteelSeries and RongYuan queries |
| **Gamepads** | GameSir G7 Pro `3537:1022`, `3537:6700`, `3537:6701`; MOJHON-type pads `413D:2204`, `413D:2106`, `3537:2106` | G7 Pro 8K and BLITZ 2 queries |
| **Sony** | INZONE H9 / H7 `054C:0E4C`, H5 `054C:0EC0` | Listens for the PULSE 3D status report |
| **Other mice** | Philips Evnia 8K receiver `25AA:400F`; Acer OMR404 `248A:FF41`; ARDOR GAMING Fury Plus `248A:FF43`; RAKK Kaptan `248A:FF4B`; EWEADN A5 receiver `258A:0138` (query and reply captured by an owner at 100% only, no charging state); 2.4 GHz dongles `32C2:0018`, `32C2:0012`, `32C2:0025`, `32C2:FF00`, `1EA7:0169`, `1EA7:0067`, `1EA7:0002` | Compx, Telink and Raigor queries; feature report `09` from the EWEADN app's own query |

**Tested on real hardware:**

These reports cover the listed connection modes and behaviors; battery confirmation does not imply every charging or power transition was tested.

- Glorious Model O Wireless
- HyperX Cloud III Wireless
- Cooler Master MM712 (dongle)
- Rapoo VT3 Max Gen 2 (receiver `24AE:1417` and USB cable `24AE:4617`; see the table for other models and their test status, and [Rapoo protocol notes](docs/rapoo.md))
- Redragon M916 Pro 1K (receiver `3554:F55D`)
- Taidu TSG808 (receiver `3554:F5D5`)
- Redragon M915RGB-WL and Storm Pro M808-KS (receiver `25A7:FA07`; other Areson models are untested, see [Areson protocol notes](docs/areson.md))
- SteelSeries Rival 650 Wireless (receiver `1038:1726` and USB cable `1038:172B`)
- HECATE G5M PRO (receiver `35BB:D3FB`) and G5M PRO Dual 8K (receiver `35BB:D3F9` and USB charging `35BB:D3F8`)
- WLMouse YING Magnesium (8K receiver `36A7:A874`)
- WLMouse Beast X Mini Pro (8K receiver `36A7:A868`, 1K receiver `36A7:A882` and USB cable `36A7:A869`)
- ATK N9 Ultra (receiver `373B:1204`)
- Corsair Scimitar Elite SE Wireless (Slipstream receiver `1B1C:2B00`)
- DAREU EM901X (receiver `260D:1074` and USB cable `260D:1090`; battery tested on both, receiver dock/undock charging transitions tested; sleep/wake untested)
- DAREU A950 Wing (receiver `260D:1154` and USB cable `260D:1196`; battery reading and charging flag tested on both)
- DAREU EK75 Pro (receiver `260D:0042` and USB cable `260D:0046`; battery reading and charging flag tested on both)
- Jabra Evolve3 75 on a Link 390 (`0B0E:2E51`)
- MCHOSE G3 V2 (receiver `3837:4245` and USB cable `3837:418C`)
- MCHOSE V9 Turbo+ (2.4 GHz dongle `3837:600A`)
- AJAZZ AK820 MAX (dongle `05AC:024F`)
- AirPods Pro 3 (Bluetooth, model `2027`)
- Sprime PM1 (receiver `1915:AC1C`)
- MOONDROP GM01 Pro (dongle `35D8:0133`)
- SteelSeries Arctis Nova Pro Wireless (base station `1038:225D`; battery reading tested, charging and power transitions untested)
- Delux M800 Pro (receiver `248A:5B2F`)
- Compx 2.4G Wireless 8K Receiver (receiver `3554:F527`, paired with a Zaopin Z2 Mini; level, charging flag and millivolts read)
- ROYUAN MonsGeek 2.4G Wireless Keyboard dongle (`3151:4011`, paired with a MonsGeek M5W; level read, charging not usable on this firmware)
- Razer Barracuda X (2021) (receiver `1532:0536`, battery level read while discharging)
- Razer Barracuda X (2022) (receivers `1532:054E` and `1532:0550`; battery level read, charging transitions untested)
- Razer BlackShark V3 X (HyperSpeed dongle `1532:057D`)
- Fantech Helios Go XD5 (dongle `25A7:FA7C`)
- Corsair Dark Core RGB Pro SE (Slipstream receiver `1B1C:1BDC`)
- Finalmouse UltralightX (dongle `361D:0100`)
- Finalmouse Starlight X (on its dongle)
- Fantech Raigor III (dongle `1EA7:0066`; charging not reported by the firmware)
- Solakaka SM809 Pro (receiver `04F3:026F` and USB cable `04F3:026E`, including charging and the switched-off state)
- HyperX Cloud Stinger Core Wireless (PlayStation receiver `0951:1713`; charging untested)
- HyperX Cloud Core Wireless DTS (receiver `0951:173F`; full-charge level untested)
- MSI VERSA 300 ELITE WIRELESS (dongle `0DB0:9E22`; charging and sleep handling untested)
- MSI Clutch GM31 Lightweight Wireless (receiver `0DB0:0D3C`; the GM41 uses the same driver from an owner's captures)
- HyperX Pulsefire Haste 2 Core Wireless (dongle `03F0:0AB5`; see the HyperX table row for the separately tested Haste 2 Wireless and Mini)
- AirPods Max (Bluetooth, model `200A`)
- AULA HERO 68 Air (8K Wireless Receiver `372E:106C`)
- Royal Kludge M3 (dongle `372E:1019`; charging and the USB cable untested)
- EWEADN S9 Pro 8K (receiver `372E:1026`, firmware v1052; battery and charging read; the other S9 receiver and cable ids are untested)
- AULA SC580 (USB cable `088D:062E` and receiver `089D:062F`, including charging and sleep)
- Ninjutso Ten Air (receiver `093A:EB01` and USB cable `093A:E020`)
- MCHOSE K7 Ultra (receiver `3837:1001`)
- MCHOSE K7 V2 Ultra+ (receiver `3837:1014` and USB cable `3837:4028`; charging shown while plugged in)
- Corsair Sabre V2 Pro Ultralight (2.4 GHz receiver `1B1C:2B2A`; battery reading verified)
- SCUF Nemesis Pro 8K (PC Wireless Performance Dongle `1B1C:3A41`; level and charging matched the SCUF Nemesis Pro Companion App)
- Chimera V2 (receiver `3554:F512`; battery level and charging read)
- Machenike L7 Arctic / L7 Mix (`248A:FF4C` receiver and `248A:FF4E` cable), including charging and cable/receiver duplicate suppression. Bluetooth and low-battery/full-charge boundaries were not hardware-tested.
- MCHOSE V9 Pro 2 (`3837:6011` dongle); battery level read, charging and sleep untested.
- AULA F99 MAX on its `05AC:024F` 2.4 GHz receiver (product string `F99 MAX Dongle`), with its own AULA HUB query (level and charging flag), from a MyFinder hardware capture ([issue #1158](https://github.com/wushuai0802/myfinder-device-battery/issues/1158)).
- EPOMAKER EA75 on its `05AC:024F` 2.4 GHz receiver, using the existing SONiX driver from [PR #60](https://github.com/krisgfx9/Wireless-Device-Battery-Monitor/pull/60). Battery percentage, receiver reconnection and power-on recovery were verified. Charging indication and wired battery reporting are not supported by this driver; Bluetooth battery reporting was not tested. The reported percentage can jump to 100% when USB power is attached, which is not a reliable charging indicator.
- SteelSeries Aerox 3 Wireless CS2 Dragon Lore Edition (receiver `1038:1878` and USB cable `1038:187A`), including charging, switching off (the last level stays, dimmed) and with SteelSeries GG running; GG only shows a three-step bar, which the level matched.
- RAWM Leviathan V4 (RAWM HS Receiver `1915:2346`; battery level read, charging untested).
- MCHOSE G98 V2 (receiver `41E4:2004`): battery level, model name from command 0x05, receiver reconnection after a keyboard nap and charging transitions were verified. The receiver reports a fixed 50 while the cable is in, so the last real level is kept with the charging mark. M HUB shows the level in 10% steps (raw 69 read as 70); this driver shows the raw value. Bluetooth and wired modes are not covered.
- VXE Mad R (1K receiver `373B:104D` and USB cable `373B:103F`): battery percentage, millivolts and wired charging flag verified.
- Attack Shark G3 Pro (2.4 GHz receiver `1D57:FA60`, USB cable `1D57:212C` showing charging, and Bluetooth LE): battery level on 2.4 GHz receiver/Bluetooth and wired charging state verified.
- GAMEBOOSTER GB-WM18W (receiver `36A4:4001` and USB cable `B6A4:4000`): battery level read and matched a full mouse on both; charging flag read on both (on the receiver with the mouse on a USB charger); shown as asleep on the receiver while the mouse sleeps.

**Hardware coverage:** Devices without recorded hardware confirmation are implemented from protocol documentation and other projects. Fantech Raigor II WG10 is still untested (it shares the tested Raigor III's `1EA7:0066` dongle and collection). If you own an untested device, please report whether it works by [opening an issue](https://github.com/krisgfx9/Wireless-Device-Battery-Monitor/issues).

## Install

1. Build it (see [Build](#build)): `build-msvc.cmd` with Visual Studio, or `make` / `build.bat` with MinGW-w64.
2. Copy the exe anywhere, for example `%LOCALAPPDATA%\Programs\WirelessBattery\`, and run it. No administrator rights or runtime are needed.
3. Turn on **Start with Windows** in **Settings → General** (right-click the levels to open settings). It creates a per-user
   logon task in Task Scheduler (no administrator rights), see [Limitations](#limitations). For the headsets that use HeadsetControl, put `headsetcontrol.exe` next to the exe; check your device's table entry and [Limitations](#limitations) for any setup or firmware requirements.

`installer\build-installer.ps1` can still package a per-user installer with Inno Setup if you want one.

**Notes:**
- **SmartScreen warning:** the exe is not code-signed, so Windows may say "Windows protected your PC". Click *More info → Run anyway*.
- **Tray-icon mode on Windows 11:** new tray icons go to the `^` overflow. Drag them onto the taskbar or enable them in *Settings → Personalization → Taskbar → Other system tray icons*.
- **Keeping the app away from a device:** if a device misbehaves while the app is running, list it in the registry string `IgnoreDevices` under `HKCU\Software\WirelessBattery` as `VID:PID` pairs (hex, separated by commas, e.g. `28BD:0947, 1234:ABCD`; `--dump` shows the ids). The app then never opens it. Drawing tablets are skipped automatically.

## Command line

```
BatteryHub.exe --list     # print every device and its battery level, then exit
BatteryHub.exe --json     # print a JSON array of devices and battery levels, then exit
BatteryHub.exe --dump     # every HID collection, HID devices that could not be opened, all USB devices (also ones
                               # without a HID interface) and Bluetooth devices; also saved to %TEMP%\BatteryHub-dump.txt
BatteryHub.exe --demo     # sample devices of every brand instead of real ones
BatteryHub.exe --demo-desk  # one device of each kind, low and charging, for screenshots of the panel and taskbar
BatteryHub.exe --quit     # close the running instance
```

The Linux build uses the same flags with `wireless-battery` instead of `BatteryHub.exe`, and
also accepts `--help`. `--json` prints a stable array that scripts and bar widgets can parse:

```json
[{"key":"kysona:373B:1085","name":"CX Wireless mouse","via":"2.4 GHz receiver","kind":"mouse",
  "percent":85,"level":"","detail":"","charging":false,"asleep":false,"connected":true,
  "millivolts":4029,"graceSec":1800}]
```

`graceSec` is how long the app keeps showing the last known level while the device is asleep.
Adding new fields is backwards compatible.

**Device not shown?** Run `BatteryHub.exe --dump` and use its HID and USB lists to add a driver under `src/drivers/` (see CONTRIBUTING.md for how drivers are structured). The app makes no network connections.

## Build

You need [MinGW-w64](https://www.mingw-w64.org/), e.g. from [MSYS2](https://www.msys2.org/) (`pacman -S mingw-w64-x86_64-gcc make`).

```
make                                      # development build, version 0.0.0
build.bat                                 # plain cmd with g++ and windres on PATH
make VERSION=1.2.3 CHANNEL=test            # versioned build
build.bat 1.2.3 test                       # equivalent versioned cmd build
make test VERSION=1.2.3 CHANNEL=test       # device regression tests
```

To build the installer and portable zip, install [Inno Setup](https://jrsoftware.org/isinfo.php),
first build with the intended version (for example `make VERSION=1.2.3 CHANNEL=test`), then run
`powershell -File installer\build-installer.ps1 -Version 1.2.3`. Packaging rejects a version that
differs from the executable. It downloads the pinned
HeadsetControl release and verifies its checksum. If you share the installer, include the HeadsetControl source as its GPL licence requires.

Windows builds also need PowerShell for generating the shared executable/resource version.
Local builds default to `CHANNEL=dev`.

`BatteryHub.exe` on its own also works. Without `headsetcontrol.exe` next to it (or on `PATH`) you
just lose the extra headsets.

## Linux

A Linux build sits alongside the Windows app. It runs the same vendor drivers, in the same order, with a
hidraw-based HID backend and a GTK4 StatusNotifierItem tray icon; the Windows code path is unchanged.
On top of the vendor drivers it reads ATK RS7 / N9 mice over `/dev/ttyACM*`, Samsung Galaxy Buds and
Nothing Ear / CMF Buds over Bluetooth RFCOMM, and falls back to `/sys/class/power_supply`, UPower,
BlueZ and standard HID battery reports for everything else. The tray menu has the battery history
viewer, renaming, per-device alerts, the check interval, brand colors and the language choice.
All Linux-only files are in `linux/` and `src/linux/`, and `build-linux.sh` builds it (Windows keeps using `build.bat`).

| | Fedora | Ubuntu / Debian |
|---|---|---|
| Compiler & make | `sudo dnf install gcc-c++ make` | `sudo apt install g++ make` |
| GTK4 + Cairo | `sudo dnf install gtk4-devel cairo-devel` | `sudo apt install libgtk-4-dev libcairo2-dev` |

No extra HID or Bluetooth library is needed (hidraw and `AF_BLUETOOTH` sockets are used directly).

```sh
./build-linux.sh
./build-linux.sh test         # portable unit, protocol and driver tests
./wireless-battery --list     # print detected levels and exit
./wireless-battery --json     # print the devices as JSON and exit
./wireless-battery --dump     # list HID collections and the power/UPower/BlueZ readings
./wireless-battery --history  # open the battery history viewer
./wireless-battery --quit     # close the running tray instance
```

HID access needs a udev rule, otherwise the app only shows the kernel/UPower/BlueZ fallback levels:

```sh
sudo cp linux/70-wireless-battery.rules /etc/udev/rules.d/
sudo udevadm control --reload-rules && sudo udevadm trigger
# log out and back in
```

If you previously installed `99-wireless-battery.rules`, remove the old
file from `/etc/udev/rules.d/` before reloading the rules. The `70-`
prefix ensures that `uaccess` is applied before systemd's
`73-seat-late.rules` assigns device permissions.

The tray icon works natively on KDE Plasma; GNOME needs an AppIndicator host such as
`gnome-shell-extension-appindicator`. The optional launcher is `linux/wireless-battery.desktop`
(install it plus `linux/wireless-battery.svg` and the binary into `~/.local/`). Settings are kept in
`~/.config/wireless-battery/config.ini` and battery history in `~/.local/share/wireless-battery/`.

Not on Linux yet: AirPods, Phone Link, Sony / Marshall / Soundcore / JBL speaker Bluetooth readers,
the GameSir Cyclone Pro over Bluetooth LE, Sony INZONE headsets, the Logitech G435 over Bluetooth,
the NuPhy Halo96, ArmorX and the Xbox (XInput) fallback.

## Limitations

- **Start with Windows is a Task Scheduler task, not a Run key entry.** It creates a per-user logon task named
  `BatteryHub autostart` (no administrator rights) that starts the app ten seconds after you sign in, and moves an old Run value
  over to it when the app starts. If a task cannot be created, the Run value is used instead.

- **Crowded taskbars:** with a very full centered Windows 11 taskbar, the app buttons can reach the widget. On Windows 10 the task-button area is narrowed automatically.
- **Phones:** read from a file Phone Link writes for the Start menu companion card, which is not a documented API and may change with Phone Link updates. The phone shows while Phone Link reports it as connected; a card older than 3 hours is shown dimmed. The card also says when the phone is charging, which shows as the charging bolt.
- **Logitech G headsets while charging:** G headsets that report only a battery voltage (HID++ ADC feature, e.g. the G733) read far too high on the cable, because the charger lifts the voltage (a G733 at 19% reads about 85%). While charging, the level is an estimate: it starts from the last reading off the cable and follows a typical charge curve (about 3 h from empty to full), and each headset learns its own speed from the first reading after unplugging, since a headset used while charging gains much less. The tooltip says "estimated while charging". Readings in the first 10 minutes after unplugging, or a single "not charging" report while still on the cable, never raise the level, because the voltage is still lifted. The sessions are kept in `HKCU\Software\WirelessBattery\ChargeEstimate`.
- **Sleeping devices:** a device that is asleep may not answer. Its last value stays visible, dimmed unless *Dim sleeping devices* is turned off in settings. Logitech receivers drop sleeping devices from the link, so their last value is kept for 30 minutes.
- **Logitech mice on the `046D:C542` receiver** (C-U0019 "Wireless Receiver", shipped with the M280 and some M185 / M190 / M220): this receiver does not speak HID++. It exposes only a standard mouse and one vendor feature report (ID 5, 7 bytes), with no HID++ short or long reports, so the Logitech driver has nothing to ask and the mouse is not listed. [Solaar](https://github.com/pwr-Solaar/Solaar/issues/1835) does not support it for the same reason, and no battery query for it is documented.
- **HECATE G2 Wireless 7.1 headset** (2.4 GHz dongle `35BB:A009` / `A209`): no battery query for its dongle is documented yet, so it is not read. A USB capture while the HECATE software shows the headset battery (see CONTRIBUTING.md) is the way to add it.
- **Keychron keyboards:** with stock firmware they only report their battery over Bluetooth (shown via the Bluetooth support). Over the 2.4 GHz receiver or the cable they need firmware with the battery patch ([docs/keychron_keyboard_firmware/README.md](docs/keychron_keyboard_firmware/README.md)); updating the keyboard from Keychron Launcher removes it. Keychron mice are supported.
- **Baseus AeQur GH02 headset:** the 2.4 GHz dongle (`10D6:4802`, Actions chip) only carries audio, media keys and the chip's firmware-update channel, not the battery. Connect the headset over Bluetooth to see its level (shown via the Bluetooth support when Windows reports one).
- **Weikav Lucky65 v1 keyboard:** the firmware does not report its battery over the 2.4 GHz dongle (`0603:0351`, Novatek chip). The keyboard has no battery-check shortcut, and the official configurator only connects over the USB cable, not through the dongle, so there is no battery reading to show.
- **Rapoo:** supported VT mice push their status, so a refresh can wait up to 4 seconds per matching interface. Sleeping mice may stay dimmed with their last reading for up to 30 minutes. Support is for Nordic 54L report `07` and legacy `BB` (VT3 Pro, VT1 Pro Max); CH584 report `08`, office MT/M-series mice and other firmware protocols are not covered by this driver.
- **GameSir Cyclone Pro:** the dongle carries no battery level, so it is read from the pad over Bluetooth LE. Pair the pad with Windows once (Settings > Bluetooth & devices > Add device > Bluetooth > `GameSir-Cyclone Pro`), and keep playing through the dongle. The PC needs Bluetooth. The level refreshes every 2 minutes, and there is no percentage while charging. Without pairing, the dongle shows as an Xbox controller at "Full". Details in [docs/gamesir_cyclone_pro.md](docs/gamesir_cyclone_pro.md).
- **RAWM:** the mouse is asked through its receiver, so a sleeping mouse does not answer; it stays dimmed with its last reading for up to 30 minutes and adds about a second to a refresh while it sleeps. Only the Leviathan V4 on the RAWM HS Receiver (`1915:2346`) is tested; the other models are taken from RAWM HUB's device table. The Leviathan V4 GT and NYX60 (VID `373E`, RAWM HUB 3.0) and the RAWM HS keyboards use other protocols and are not covered.
- **Flydigi:** this driver targets Vader 5 Pro and Apex 5; Bluetooth and other Flydigi models (for example Apex 6) are not covered. Percentages represent coarse battery levels. Apex 5 was tested on real hardware over the 2.4 GHz receiver and a USB cable; Vader 5 Pro follows SDL and Windows hardware traces.
- **Not supported yet:** MSI devices outside the models listed in the table, Razer Kraken headsets, Barracuda models other than the Barracuda X (2022) (`1532:054E` / `0550` / `0552`) and Barracuda Pro (`1532:053A`), HyperX Pulsefire mice other than the Haste 2 Wireless / Haste 2 Core Wireless / Haste 2 Mini, and the Xbox Wireless Headset on the Xbox adapter are not covered by the current drivers. The Xbox Wireless Headset works over Bluetooth. A USB capture from an owner (see CONTRIBUTING.md) can help add support.
- **Other devices:** some 2.4 GHz devices use undocumented protocols and are not supported yet. See [CONTRIBUTING.md](CONTRIBUTING.md) for how to help add one.

## How it works

Each vendor driver in [`src/drivers/`](src/drivers) recognises its devices by USB vendor and product ID, and sends read-only battery queries. The exceptions are the mouse and headset settings above: when you change one, the mouse's onboard profile is rewritten, checked by reading it back, and restored if it differs. The profile as it was before the first change is kept in `%APPDATA%\WirelessBattery\mouse-backup`. A BlackShark V3 setting is written with the same commands Synapse sends and read back to confirm it; the app never sends anything else to the headset. Unknown devices are never written to. The generic fallbacks (HID battery usage, Bluetooth, XInput, HeadsetControl) only look at devices no vendor driver has claimed.

The taskbar widget is a layered child window of `Shell_TrayWnd`, placed left of `TrayNotifyWnd`. If Explorer restarts, it is re-created.

## Translations

Every language is a plain UTF-8 text file in [`lang/`](lang): English on the left, the translation on the right.

```
@code = it
@name = Italiano
Refresh now = Aggiorna ora
{name} is at {percent}% = {name} è al {percent}%
```

- **Use your own language right away:** choose *Add your own language → Open folder* in **Settings → General**. It opens `%APPDATA%\WirelessBattery\lang` with `_template.txt`, which lists every phrase. Copy it to e.g. `it.txt`, fill in `@code`, `@name` and the translations, and the language appears in the list (no restart needed). A file there with the same `@code` as a built-in language replaces its phrases, so you can also fix a single word locally.
- **Share it with everyone:** send the file as a pull request to [`lang/`](lang). The build includes every file in that folder automatically; no code change is needed.
- Keep `{placeholders}` as they are, and add `@rtl = 1` for right-to-left scripts. Phrases left empty stay English, so a partial translation is fine.
- The `--list` and `--dump` output stays English on purpose: it is pasted into GitHub issues.

## Credits

App icon by [nik-txt](https://github.com/nik-txt) ([`res/app.svg`](res/app.svg)).

The protocols come from these projects' research:

- [Google Fast Pair specification](https://developers.google.com/nearby/fast-pair/specifications/extensions/batterynotification): left / right / case battery broadcasts of Fast Pair earbuds
- [HeadsetControl Astro drivers](https://github.com/Sapd/HeadsetControl/blob/master/lib/devices/logitech_astro_a50.hpp), [eh-fifty](https://github.com/tdryer/eh-fifty), and [AstroBar](https://github.com/nichtlegacy/AstroBar): Astro A50 X / Gen 5 / Gen 4 / Gen 3 / A20 battery protocols; [OpenAstroCC](https://github.com/BenStein1/OpenAstroCC): A50 Gen 3 `0x72` status read

- [mouse-battery-monitor](https://github.com/stuffz/mouse-battery-monitor) (stuffz): VAXEE battery and charging commands ([protocol documentation](https://github.com/stuffz/mouse-battery-monitor/blob/main/docs/VAXEE.md))

- [HeadsetControl](https://github.com/Sapd/HeadsetControl): SteelSeries, Corsair, HyperX, Logitech and Sony INZONE headsets
- [inzone-buds-battery-tray](https://github.com/kinako19/inzone-buds-battery-tray) (kinako19) and [inzone-buds-battery-tray](https://github.com/takamachi66/inzone-buds-battery-tray) (takamachi66): Sony INZONE Buds
- [OpenRazer](https://github.com/openrazer/openrazer): Razer
- [Solaar](https://github.com/pwr-Solaar/Solaar) and the Logitech HID++ 2.0 documents: Logitech
- [g435-battery-percentage](https://github.com/portyporty/g435-battery-percentage) and [logitech-g435-battery](https://github.com/deddroid/logitech-g435-battery): Logitech G435 (`0ADF` and `0ACB` dongles)
- [g435-hub](https://github.com/minchiki/g435-hub): Logitech G435 (`0ACB` dongle: read timing, charging inference)
- USB capture of G HUB, with HeadsetControl's Centurion battery parser as reference: Logitech G735 (`0AD8` dongle)
- [rivalcfg](https://github.com/flozz/rivalcfg): SteelSeries mice (Rival Pro from its pull request #294)
- [glorious-indicator](https://github.com/ikajdan/glorious-indicator) and [glorious-ctl](https://github.com/louis4craft/glorious-ctl): Glorious
- Hitscan's web configurator ([control.hitscan.com](https://control.hitscan.com)): Hitscan
- Linux `hid-kysona` (Lode Willems): Kysona, Pulsar and ATK
- ATK's web configurator ([hub.atk.pro](https://hub.atk.pro)): ATK mice and the N9 Pro / N9 Ultra headsets
- [PulsarBattery](https://github.com/darthsoup/PulsarBattery): Pulsar X2 V3 / X2 V3 eS
- ATK's web configurator ([hub.atk.pro](https://hub.atk.pro)): ATK mice and the N9 Pro headset
- [HaloBattery](https://github.com/HeyOkay/HaloBattery) PR #350 and [mouse-battery](https://github.com/qwr79/mouse-battery): ATK / VXE NK NANO dongle
- [HaloBattery](https://github.com/HeyOkay/HaloBattery) (MIT): Audeze Maxwell, NZXT Lift Elite, Poly BT600, Razer Barracuda Pro, SteelSeries Arctis Nova Elite, ATK V75X and Endgame Gear XM2we, ported from its providers (each driver names its source)
- [HaloBattery](https://github.com/HeyOkay/HaloBattery) `providers/turtlebeach.py` and [halobattery-stealth700](https://github.com/PaulRichez/halobattery-stealth700) (PaulRichez, MIT): Turtle Beach Stealth 700 Gen 3; [Neap](https://github.com/lykosapps/Neap) (findings only): the Turtle Beach Swarm II device family
- G-Wolves' web driver ([mouse.xyz](https://mouse.xyz)): G-Wolves models and their protocols
- [BatteryWatch](https://github.com/B1Chat/BatteryWatch): CHERRY keyboards on the 2.4 GHz dongle (frame format and battery query)
- Keychron Launcher ([launcher.keychron.com](https://launcher.keychron.com)): Keychron mice
- [NinjaForce](https://www.ninjaforce.co/) and [ninjutso-battery-tray](https://github.com/DrStopor/ninjutso-battery-tray): Ninjutso Ten / Ten Air feature queries
- [nape_pro](https://github.com/nvalis/nape_pro) and [KeychronNapeBatteryWidget](https://github.com/gtun/KeychronNapeBatteryWidget): Keychron Nape Pro on the Link-KM receiver
- LAMZU Aurora ([lamzu.net](https://www.lamzu.net)): LAMZU mice
- [vole](https://github.com/johanneszab/vole) and [Endgame_Gear_Web_Configurator](https://github.com/Janlhin/Endgame_Gear_Web_Configurator): Endgame Gear 4K mice
- [mouse-gauge](https://github.com/djnawara/mouse-gauge) and [HaloBattery](https://github.com/Waturus/HaloBattery): WLMouse
- [OpenMouse mouse-protocol](https://github.com/OpenMouse-Project/mouse-protocol) and [FinalmousePollingRateSwitcher](https://github.com/xBambooz/FinalmousePollingRateSwitcher): Finalmouse UltralightX / Starlight X (from Finalmouse's xpanel)
- [redragon-battery-omarchy](https://github.com/EliottV17/redragon-battery-omarchy) and [g49-web-control](https://github.com/pingpingjinping/g49-web-control): Redragon ids
- [m913-ctl](https://github.com/Qehbr/m913-ctl) and [redragon-m913-battery-tray](https://github.com/Doomguy-BFG9000/redragon-m913-battery-tray): Areson `25A7` frame layout and `GetPower` command
- [peripheral-battery-tray](https://github.com/SteveWang92/peripheral-battery-tray) / [G-Helper](https://github.com/seerge/g-helper): ASUS ROG
- [peripheral-battery-tray](https://github.com/SteveWang92/peripheral-battery-tray) / [G-Helper](https://github.com/seerge/g-helper): ASUS ROG; [pelta-control](https://github.com/jimm0thy/pelta-control) / [BatteryWatch](https://github.com/B1Chat/BatteryWatch): ROG Pelta
- [zowie-battery](https://github.com/yleshchuk/zowie-battery) and [zowie-battery-tray](https://github.com/IgnacioBarb/zowie-battery-tray): ZOWIE EC-CW and DW
- RK's web driver ([drive.rkgaming.com](https://drive.rkgaming.com)): Royal Kludge MG6 Pro
- [MCHOSE-Monitor](https://github.com/Jstdi001/MCHOSE-Monitor): MCHOSE G3 V2
- [mchose-a5-pro-max-web-driver](https://github.com/z750sasr/mchose-a5-pro-max-web-driver) (MIT), [HaloBattery](https://github.com/HeyOkay/HaloBattery) (MIT), [mchose-macos](https://github.com/Klegus/mchose-macos) (MIT) and [OpenMouse mouse-protocol](https://github.com/OpenMouse-Project/mouse-protocol) (docs): MCHOSE A5 Pro / A5 Pro Max (first generation, VID `2023`)
- [LGSTrayBattery-MotospeedX6](https://github.com/Jacobz888/LGSTrayBattery-MotospeedX6), [omarchy-delux-m900](https://github.com/AeonArcHQ/omarchy-delux-m900), [aj179-linux](https://github.com/Rockeyxx/aj179-linux): Motospeed, Delux, Ajazz
- [AreYouLowBattery](https://github.com/ryan-mant/AreYouLowBattery): CompX receiver reports for Delux M900 Pro
- [ajazz-aj139-macos](https://github.com/werquess/ajazz-aj139-macos) and [AjazzAJ139V2](https://github.com/nico2525nn/AjazzAJ139V2): Ajazz AJ139 V2
- [Incott-Manager](https://github.com/OmarK6/Incott-Manager), [incott-mouse-app](https://github.com/HeHaoren/incott-mouse-app) and [MouseBattery](https://github.com/FelixNg21/MouseBattery): Incott
- The Wraith web driver ([w1.software](https://www.w1.software/)): Wraith W1
- OpenRazer PR #2794 and [omarchy-blackshark-v3](https://github.com/ReedME/omarchy-blackshark-v3): BlackShark V3
- OpenRazer PR #2862 and [HaloBattery](https://github.com/HeyOkay/HaloBattery): BlackShark V2 Pro (2023)
- [razer-barracuda-x-battery](https://github.com/mehdibouchami/razer-barracuda-x-battery) and [barracuda-x-battery](https://github.com/nightdevx/barracuda-x-battery): Razer Barracuda X (2022) on the `1532:0550` receiver; [razer-barracuda-battery-tray](https://github.com/KhromotozzDevOut/razer-barracuda-battery-tray): framing of the `1532:0552` receiver
- [OpenRazer PR #2899](https://github.com/openrazer/openrazer/pull/2899): BlackShark V3 X
- [HyperXWM](https://github.com/Medprj/HyperXWM): HyperX Cloud III Wireless
- [HyperHeadset](https://github.com/LennardKittner/HyperHeadset): HyperX Cloud III S, Cloud II Core, Cloud Flight S
- [hyperx_pulsefire_dart_reverse_engineering](https://github.com/santeri3700/hyperx_pulsefire_dart_reverse_engineering) and [PlasmaNGenuity](https://github.com/radoslavchobanov/PlasmaNGenuity): HyperX Pulsefire Dart heartbeat / battery report
- [HyperBatteryMonitor](https://github.com/davidsantanaalves/HyperBatteryMonitor): HyperX Cloud Stinger Core Wireless
- [HyperX-Cloud-2-Battery-Monitor](https://github.com/auto94/HyperX-Cloud-2-Battery-Monitor): HyperX Cloud II Wireless (Kingston `0951:1718`) framing and the report-6 pre-read its dongle needs before a write
- [BatteryTray](https://github.com/qu1ncky/BatteryTray): Rongyuan and Xenta receivers (Attack Shark and others)
- [sonix-keyboard-studio](https://github.com/donglover69/sonix-keyboard-studio): SONiX keyboards on their 2.4G dongle (AJAZZ AK820 MAX, AK980 V2, AULA F108 Pro); [ak820-rs](https://github.com/deddroid/ak820-rs) and [ak820-studio](https://github.com/usharik/ak820-studio): AJAZZ AK820 Pro receiver `0C45:FDFD`
- [openajazz](https://github.com/shrey715/openajazz) and [Kraber](https://github.com/AkashPanja/Kraber): Semico `1A2C` (`AA 55 CC 33` / `0x0E`) status protocol for Attack Shark X98 and AJAZZ AK820 Max Plus
- [coolermaster-usb-protocol](https://github.com/syntactic-spice/coolermaster-usb-protocol) and [MM731-Controller](https://github.com/riVFerd/MM731-Controller): Cooler Master MM712 and MM731
- [GamesirBatteryTray](https://github.com/WWWyyy452/GamesirBatteryTray) and [Gamesir-Nova-2-Lite-Battery-Detection](https://github.com/AJAY0406/Gamesir-Nova-2-Lite-Battery-Detection): GameSir Nova
- [GameSirBattery](https://github.com/bpbp-boop/GameSirBattery): GameSir Cyclone Pro Bluetooth LE "base info" battery request
- [jabridge](https://github.com/Watchdog0x/jabridge): Jabra GNP protocol (Link 380 / 390 dongles)
- [xd5-go-web](https://github.com/jarjut/xd5-go-web): Fantech Helios Go XD5
- [t20-battery](https://github.com/tuttizpro218/t20-battery): `1EA7:0066` status-page protocol (Fantech Raigor III and other generic 2.4G Mouse devices)
- Linux `hid-playstation`: DualShock 4 / DualSense report layout
- [omarchy-aula-SC580](https://github.com/Crucialjun/omarchy-aula-SC580): AULA SC580 / SC580X vendor protocol
- RAWM HUB web app ([rawmtech.com/hub.html](https://www.rawmtech.com/hub.html), Hub Web 2.0) and its device table: RAWM mice and the SADES Dagger
- Bloody Wireless M-Esport Editor (`ESAPI.dll` and embedded `VendorConfig.ini`): Bloody R72 / R73 / R76 / R77 HID protocol, model IDs and PIDs
- [SDL's Flydigi HID driver](https://github.com/libsdl-org/SDL/blob/main/src/joystick/hidapi/SDL_hidapi_flydigi.c) and [HaloBattery issue #191](https://github.com/HeyOkay/HaloBattery/issues/191): Vader 5 Pro and Apex 5 query framing and battery layout
- [SDL's 8BitDo HID driver](https://github.com/libsdl-org/SDL/blob/main/src/joystick/hidapi/SDL_hidapi_8bitdo.c): 8BitDo Ultimate 2 battery byte
- BEITONG iControl (its KP20 and KP40D pages and the KP20 receiver's USB traffic): BEITONG KP20 / KP40D battery query and payload scrambling; BEITONG BetopGame's kp40b.js and the KP40B receiver's traffic: the same query on the KP40
- [SDL's 8BitDo HID driver](https://github.com/libsdl-org/SDL/blob/main/src/joystick/hidapi/SDL_hidapi_8bitdo.c) and [8bitdo-ultimate2-linux](https://github.com/MiguelSanzBr/8bitdo-ultimate2-linux): 8BitDo battery byte and vendor HID protocol
- JBL QuantumENGINE (its HIDV3 device-info messages): JBL Quantum headsets
- [HaloBattery](https://github.com/HeyOkay/HaloBattery/blob/main/docs/protocols.md): Corsair Sabre V2 Pro Ultralight, Compx protocol on `FF02:0002`
- SCUF Nemesis Pro Companion App (its HID transport): SCUF Blitzwave framing, session and battery commands
- [MouseDock](https://github.com/late-autumn-gif/mousedock) (MIT) and [BrimDeck](https://github.com/MoFeng2223/BrimDeck): Scyrox V12M profile read
- JBL QuantumENGINE: HIDV1 connection and battery reports for the Quantum 350, and HIDV3 device-info messages for newer Quantum headsets
- [jbl-quantum-linux](https://github.com/Tymon3310/jbl-quantum-linux/blob/main/docs/QUANTUM610_PACKETS.md): JBL Quantum 610 HIDV1 battery and link reports, and the Quantum lineup (360 as a HIDV1 dongle model)
- [QuantumEngine](https://github.com/sidmax7/QuantumEngine): JBL Quantum 810 HIDV1 battery (GET 49) and link (GET 68) reports

## License

[GNU General Public License v3.0 or later](LICENSE). You may use, modify and redistribute this
software, but anything you distribute that is based on it must be released under the same license,
with its source code.
