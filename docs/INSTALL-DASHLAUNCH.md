# XenosAA for Xbox 360 - DashLaunch test plugin

Target: a real Xbox 360 with RGH/JTAG, DashLaunch and kernel **2.0.17559.0**.
An internal HDD is required for this build's settings and logs.
This is native PowerPC console code. The desktop tests only check portable logic; they do not simulate an Xbox 360.

## Current capability

The resident system DLL automatically starts its worker when DashLaunch loads it.
It creates its own Hdd:/XenosAA settings/log folder and does not require diagnostics.enable.
After a title is running, it requests a native Xbox notification automatically.
Default message: **XenosAA plugin loaded. Game AA unavailable.**

With OpenOnGuide=true, the worker detects system UI opened by the central Xbox button and requests a native XenosAA settings dialog.
The dialog edits AA requests and Low/Medium/High quality for the current Title ID.
**This is a Guide-triggered native modal, not an embedded XenosAA row in the Guide.**
Actual delivery, modal stacking and controller behavior must be tested on hardware.
Errors are recorded rather than patched around.

There is no game render adapter. The plugin cannot apply AA to games yet.
AA On is a saved request and produces Unsupported, never a false "AA active" toast.
The active toast is reserved for future renderer-confirmed state.

## Install when ready to test

1. Keep a copy of your existing launch.ini.
2. Copy the resident XenosAA.xex and XenosAA.ini from the test package to **Hdd:/XenosAA/**.
3. In DashLaunch > Plugins choose an empty plugin1..plugin5 slot and select **Hdd:/XenosAA/XenosAA.xex**.
4. Save your existing launch.ini with that one added entry.
5. Reboot. The worker starts automatically; no PC connection is required.

Equivalent INI entry, assuming plugin5 is empty:

```ini
[Plugins]
plugin5 = Hdd:\XenosAA\XenosAA.xex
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
```

Set OpenOnGuide=false to stop the automatic Guide-triggered dialog.
Set StartupNotification=false to suppress the boot/loading toast.
Notifications=false suppresses all plugin toasts without changing other plugins' or system notification preferences.
No hardcoded notification permission patch is installed.

Global file: Hdd:/XenosAA/XenosAA.ini.
Per-title profiles: Hdd:/XenosAA/Titles/XXXXXXXX.ini.
The native dialog saves only the title that was open when it was requested.
If the title changes or the dialog is cancelled, changes are discarded.
Each saved profile includes its notification and Guide-opening settings.

## Disable and collect results

Create an empty **Hdd:/XenosAA/XenosAA.disable** file to stop the worker on its next poll.
Remove the plugin entry and reboot to unload it. Dynamic unload is unsupported.
Removing the disable file requires a reboot to restart a stopped worker.

Collect Plugin.log, XenosAA.log and Titles.log, plus their rotated copies.
Plugin.log records startup, export failures, Guide detection, native UI errors and notification requests.
A logged request does not prove visible delivery.

## Validation status

PowerPC compilation and Retail/unencrypted DLL format inspection can be checked on the PC.
Console loading, resident base address 0x91C00000 coexistence, title-thread lifetime, native notifications and Guide-triggered UI remain **untested on hardware**.
No kernel, NAND, game, notification permission or existing Guide-resource patch is installed.
