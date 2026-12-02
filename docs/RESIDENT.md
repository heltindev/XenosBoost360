# Xbox 360 DashLaunch resident plugin

This is a native PowerPC system DLL for a real Xbox 360 RGH/JTAG console.
Target kernel: 2.0.17559.0. Current image base: 0x91C00000.
Build and Retail/unencrypted format checks pass locally. Hardware operation remains unverified.

## Startup and storage

DashLaunch calls the DLL entry point, which creates a low-priority system worker.
The kernel ExCreateThread suspended flag is 0x1, not Win32 CREATE_SUSPENDED (0x4).
The worker waits for initialization, verifies the target kernel and mounts a private global XB360Hdd alias for the internal HDD.
It never replaces the dashboard's Hdd mapping.
It tries the private HDD alias, existing HDD aliases, then existing USB aliases. It creates only its own XenosBoost360 and Titles folders, checks append access to its log, and creates default settings only when missing. Storage is fixed for the session.
There is no diagnostics.enable requirement. XenosBoost360.disable requests worker exit.

## Native UI dispatch

XNotify* and the native message box run on short title-execution threads, not on the system worker.
The worker waits for loader state 5 and a stable title before dispatch.
Kernel thread objects remain referenced until signaled; a job's payload is never reused while its thread is running.
The UI thread rechecks process type, loader state and Title ID.
Results from cancelled/killed threads or changed titles are discarded.

The automatic loading toast distinguishes plugin loading from AA activation.
Each stable, observed non-system title session requests the native Xbox notification
"XenosBoost360 activated for this title.\nGame AA/FPS patches unavailable."
It waits for the existing 1.5-second stable-title gate, defers while system UI is active,
honors Notifications and StartupNotification, suppresses the redundant boot toast
if the first eligible title is already running, and retries a failed dispatch at most once.
A successful void XNotifyQueueUI call means queued/requested, not proven visible.
The non-system Title ID heuristic excludes 0 and FFFE-prefixed system titles;
homebrew with game-like IDs may also qualify. Polling cannot see every rapid relaunch.
Real-console delivery, positioning and coexistence with GodStix remain unverified.
Game AA always reports Disabled or Unsupported because there is no renderer.
An "AA active" toast can only be selected after a renderer confirms applied work in the shared state model.

Guide detection uses runtime-resolved XamIsUIActive (748) and XamIsSysUiInvokedByXenonButton (746).
With OpenOnGuide enabled, a Guide opening schedules a native XShowMessageBoxUI selector. A on the default XenosBoost360 button enters the settings overview; dismissing does not change settings. The selector is not a stock Media blade row.
The debounce latch survives the modal's temporary change of UI origin.
This is not an embedded Guide XUI row and does not hook or alter existing Guide resources.
Stacking, routing and visible delivery are untested; failed API calls are logged.

The overview opens Graphics / AA or Performance / FPS. The dialog saves the current Title ID's AA request, filter quality and requested Original / Performance / Quality profile through the system worker.
The performance page also lists planned FPS/resolution/effect options. No game patch is applied; non-Original profiles remain unsupported.
Only the worker accesses configuration/log files. Per-title snapshots fall back to global settings.

## Diagnostics

Title ID polling: 100 ms; heartbeat and metadata: approximately five seconds.
Metadata: execution media ID/raw version/base version, output resolution and available physical memory.
Titles.log includes requested_profile, performance_state (unchanged/unsupported) and game_fps=unknown.
Output resolution is not internal game resolution. Valid cached title names and rate-limited temperature replies are now queried; those native calls remain hardware-unverified. Actual game FPS, GPU cost, internal resolution, verified TU numbers and full crash dumps remain unavailable.

Hdd:/XenosBoost360 contains:
- Plugin.log / Plugin.previous.log: startup, Guide detection, UI failures and notification requests.
- XenosBoost360.log / XenosBoost360.previous.log: structured session and state events.
- Titles.log / Titles.previous.log: title metadata and requested settings.
- XenosBoost360.ini and optional Titles/XXXXXXXX.ini profiles.

Each log stream rotates at 1 MiB. No network transmission.

## Lifetime

Boot-resident only; dynamic unload is unsupported, especially while a native UI job is active.
A disable marker stops the worker but does not unload the image.
Remove the DashLaunch entry and reboot for unloading.
Base-address coexistence, global storage mapping, title switches, Guide routing, native notifications and long sessions still need console tests.

See [installation](INSTALL-DASHLAUNCH.md), [research references](RESEARCH.md) and [configuration](CONFIGURATION.md).

## New diagnostics and lifecycle code

- The worker uses KeDelayExecutionThread for kernel-only delays.
- TitleSession tokens invalidate outstanding jobs after observed title changes, exits and same-ID relaunches. This cannot detect transitions shorter than polling.
- More / close exposes Settings scope and Diagnostics / report. The worker owns global/title saves/reset, sensor requests and Report.txt export.
- Native names use XAM cache results with bounded encoding validation. SMC command 0x07 is the only sensor request; no fan/clock/voltage/NAND controls are sent.
- VdSwap ordinal/address/four-word inspection is read-only and runs once at startup; it is not a hook or game renderer.
- First-fault exception records are best effort. Resident.running can survive a normal abrupt reboot; it is not a crash classifier.
- Report.txt combines bounded log tails and settings; see DIAGNOSTICS.md for limits.
