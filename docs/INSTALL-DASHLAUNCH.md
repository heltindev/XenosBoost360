# 📦 XenosBoost360 - DashLaunch installation and test guide

> **Current v1.1.1 release: boot isolation only.** The v1.1 feature build was reported to freeze at startup. See [boot recovery and diagnostics](https://github.com/heltindev/XenosBoost360/blob/main/docs/BOOT-RECOVERY.md). The information below describes the older research build, not enabled features in v1.1.1.

Target: real Xbox 360 kernel **2.0.17559.0** with an already active compatible homebrew system-plugin loader. RGH/JTAG with DashLaunch and Bad Update / ABadAvatar with a compatible runtime are target environments, not hardware-verified compatibility.
The resident now attempts HDD first, then existing writable USB aliases (Usb0/1/2 or Usb). No NAND writes or loader installation is performed. A temporary runtime must load the resident again after reboot. Do not install DashLaunch to NAND on a temporary-exploit console. See [ConsoleMods compatibility overview](https://consolemods.org/wiki/Xbox_360:Getting_Started).
This is native PowerPC console code. The desktop tests only check portable logic; they do not simulate an Xbox 360.

## Current capability

The resident system DLL automatically starts its worker when DashLaunch loads it.
It creates its own XenosBoost360 settings/log folder on the selected writable HDD or USB alias and does not require diagnostics.enable.
After a title is running, it requests a native Xbox notification automatically.
Boot message: **XenosBoost360 loaded. Game AA/FPS patches unavailable.** A separate native toast is requested once per observed non-system title session: **XenosBoost360 activated for this title. Game AA/FPS patches unavailable.**

With OpenOnGuide=true, the worker detects system UI opened by the central Xbox button and requests a native XenosBoost360 settings dialog.
The dialog edits AA requests, quality, game profile and notifications. Use More / close → Settings scope to select global defaults or this title. Reset this title removes its complete override and recovery files.
**This is a Guide-triggered native selector, not an embedded XenosBoost360 row in the Guide.** Select XenosBoost360 with A to enter settings, or dismiss it with Back.
The separate experimental Guide image attempts automatic registration of a native Media row and suppresses the automatic selector while its filter is installed. It may fail to display or conflict with other plugins. Use only for controlled testing, keep loader recovery available, and do not hot-unload. Before boot, create `GuideAuto.disable` in the selected settings directory to disable the automatic filter and use the selector instead. Actual delivery, modal stacking and controller behavior must be tested on hardware. See [hardware test matrix](GUIDE-HARDWARE-TEST.md).
Errors are recorded rather than patched around.

There is no game render adapter. The plugin cannot apply AA to games yet.
AA On is a saved request and produces Unsupported, never a false "AA active" toast.
The active toast is reserved for future renderer-confirmed state.

## Install when ready to test

1. Keep a copy of your existing launch.ini.
2. Copy the resident XenosBoost360.xex and XenosBoost360.ini from the test package to **Hdd:/XenosBoost360/**.
3. In DashLaunch > Plugins choose an empty plugin1..plugin5 slot and select **Hdd:/XenosBoost360/XenosBoost360.xex**.
4. Save your existing launch.ini with that one added entry.
5. Reboot. The worker starts automatically; no PC connection is required.

Equivalent INI entry, assuming plugin5 is empty:

```ini
[Plugins]
plugin5 = Hdd:\XenosBoost360\XenosBoost360.xex
```

Do not replace your whole launch.ini with the snippet.
Do not overwrite an occupied plugin slot.
Use the **resident DLL**. The standalone demo is a different title XEX and must not be installed as a plugin.
The build scripts do not change any console or local launch.ini.

## Settings

```ini
[Graphics]
Enabled=false
Quality=Medium

[Interface]
Notifications=true

[Plugin]
OpenOnGuide=true
StartupNotification=true

[Performance]
Profile=Original

[Diagnostics]
ReadTemperatures=true
```

Set OpenOnGuide=false to stop the automatic Guide-triggered dialog.
Set StartupNotification=false to suppress the boot/loading toast.
Notifications=false suppresses all plugin toasts without changing other plugins' or system notification preferences.
No hardcoded notification permission patch is installed.

Global file: Hdd:/XenosBoost360/XenosBoost360.ini.
Per-title profiles: Hdd:/XenosBoost360/Titles/XXXXXXXX.ini.
The native dialog saves to the selected global/title scope. Title-scoped actions apply only to the title session that opened the dialog.
If the title changes or the dialog is cancelled, changes are discarded.
Each saved profile includes its notification and Guide-opening settings.
The overview offers Graphics / AA, Performance / FPS and More / close. More contains Settings scope, Diagnostics / report and Close. Performance profiles are saved preferences only: game FPS/resolution/effect patches remain unavailable.

## Upgrade from XenosAA

Replace the old plugin slot path with Hdd:/XenosBoost360/XenosBoost360.xex; load only one version.
Copy the old XenosAA.ini to XenosBoost360/XenosBoost360.ini and the old Titles folder (including backups) if retaining settings.
Missing Performance/Profile defaults to Original. No files migrate automatically.
If retaining the disabled state, create the new XenosBoost360/XenosBoost360.disable marker before boot.

## Disable and collect results

Create an empty **Hdd:/XenosBoost360/XenosBoost360.disable** file to stop the worker on its next poll.
Remove the plugin entry and reboot to unload it. Dynamic unload is unsupported.
Removing the disable file requires a reboot to restart a stopped worker.

Use More / close → Diagnostics / report → Export report to create Hdd:/XenosBoost360/Report.txt. Collect it along with Plugin.log, XenosBoost360.log, Titles.log and Fault.log, plus available rotated copies.
Plugin.log records startup, export failures, Guide detection, native UI errors and notification requests.
A logged request does not prove visible delivery. Native name/temperature queries and the menu remain unverified on hardware. Set ReadTemperatures=false to disable SMC queries; compare readings against a known-good tool during testing.

Resident.running records an incomplete previous resident session or reboot; it is not proof of a crash. VdSwap inspection is read-only; no presentation hook or game filter is installed.

## Validation status

PowerPC compilation and Retail/unencrypted DLL format inspection can be checked on the PC.
Console loading, resident base address 0x91C00000 coexistence, title-thread lifetime, native notifications and Guide-triggered UI remain **untested on hardware**.
No kernel, NAND, game, notification permission or existing Guide-resource patch is installed.
