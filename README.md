# XenosBoost360 - Xbox 360 graphics and performance plugin

**Native PowerPC plugin for a real Xbox 360 with RGH/JTAG and DashLaunch.**
Current target: kernel **2.0.17559.0**, with an internal HDD for settings and logs.
This is console software; desktop tests check portable logic and do not emulate an Xbox 360.
XenosBoost360 (formerly XenosAA) aims to provide one DashLaunch installation with broad game compatibility, shared image filtering where technically supported, and verified per-game performance improvements.
Repository: [heltindev/XenosBoost360](https://github.com/heltindev/XenosBoost360).

## Universal-plugin goal

Install the resident plugin once in DashLaunch and keep it available across game launches, using global defaults and optional per-title overrides.
The goal covers different genres and engines; the example games in the checklists are validation targets, not a final supported-title whitelist.

The first rendering priority is a reusable final-image filter path that can validate compatible resources across multiple games without requiring a separate patch for every title.
This is planned research: there is no game framebuffer adapter today and no claim of compatibility with every game.
FPS unlocking, internal-resolution changes, native MSAA/AF and other engine-level edits still need validated title/build support.
Optional per-title modules should remain inside the same installed plugin; players should not need a separate XEX plugin for each game.
Original Xbox backward compatibility, emulators and homebrew require their own validation because their presentation paths may differ.
See the [architecture and broad-compatibility tasks](docs/ARCHITECTURE.md#universal-installation-and-broad-game-compatibility).

## Current status

The resident system DLL compiles with XDK 21256 and is converted into a separate Retail, unencrypted DLL XEX.
Its startup, native notification and Guide-triggered dialog code are implemented, but **have not been tested on a real Xbox 360**.
**Game framebuffer AA and an embedded Guide menu entry are still missing.**
**FPS-cap, internal-resolution and effect patches are planned; no game FPS gain is implemented or measured.**

| Feature | Implemented behavior | Hardware status |
| --- | --- | --- |
| DashLaunch plugin | Resident DLL starts automatically after loading | Untested |
| Native loading notification | Automatically requests "XenosBoost360 loaded. Game AA/FPS patches unavailable." | Untested |
| Central Xbox/Guide button | Detects Guide opening and requests a native XenosBoost360 modal | Untested; not a Guide XUI row |
| Settings | AA request and Low/Medium/High quality saved by Title ID | Console I/O untested |
| Performance / FPS menu | Original / Performance / Quality profile requests saved by Title ID; planned options listed | Compiled; console UI untested |
| Real game FPS improvements | Per-game FPS-cap, internal-resolution, shadow, native-AA and motion-blur patches | Planned; no patches applied |
| Diagnostics | Title ID, raw execution versions, uptime, output size and available RAM; rotating logs | Untested |
| AA in games | No game render adapter exists; enabled requests report Unsupported | Not implemented |
| Standalone GPU demo | Separate synthetic-scene AA demo and benchmark | Compiled; untested |

The plugin never announces game AA as active merely because it loaded or a setting was enabled.
An active toast is reserved for a future renderer-confirmed state.
No game, NAND, existing Guide resource or notification permission patch is installed.

## DashLaunch installation for testing

Use **Release/RGH/Resident/XenosBoost360.xex**, not the standalone demo.
The local test package is **Release/XenosBoost360-DashLaunch-Xbox360-test.zip**.
It contains the plugin, default INI, a launch.ini snippet and installation instructions.

1. Copy the resident XenosBoost360.xex and XenosBoost360.ini to **Hdd:/XenosBoost360/**.
2. In DashLaunch > Plugins, select an empty slot and point it to **Hdd:/XenosBoost360/XenosBoost360.xex**.
3. Save your existing launch.ini, then reboot when ready to test.

Example only, assuming plugin5 is empty:

```ini
[Plugins]
plugin5 = Hdd:\XenosBoost360\XenosBoost360.xex
```

Do not replace an occupied slot or replace your whole launch.ini with this snippet.
[Installation, automatic UI, disable marker and log collection](docs/INSTALL-DASHLAUNCH.md).

## Automatic interface and notifications

Default plugin settings:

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
```

The loading toast starts automatically after a title becomes stable.
With OpenOnGuide enabled, pressing the central Xbox button schedules the native configuration dialog.
This is an automatic modal associated with Guide opening, not an embedded XenosBoost360 item inside the original Guide.
The original Guide resources are unchanged; modal stacking and delivery need console testing.

The overview opens Graphics / AA or Performance / FPS pages. The dialog saves AA requests, filter quality and the requested game profile for the current title.
Performance / FPS also lists planned FPS, resolution and effect options. Original leaves game behavior unchanged; Performance and Quality store intent and currently report unsupported.
Because no game render adapter exists, requesting AA On produces Unsupported and an explanatory native toast.
Set OpenOnGuide=false to stop automatic dialogs.
Create Hdd:/XenosBoost360/XenosBoost360.disable to stop the worker; remove its plugin entry and reboot to unload it.

## Development and validation

Open **[XenosBoost360.sln](XenosBoost360.sln)** in **Visual Studio 2010** and select **Release | Xbox 360**.
The solution contains native **XenosBoost360.Plugin** (DashLaunch DLL) and **XenosBoost360.Demo** (standalone title) projects, shared headers, shaders and configuration files.
Shader headers are generated automatically. No project paths depend on the original author's computer.
See [VS2010 setup and build instructions](docs/VISUAL-STUDIO-2010.md) and [how to continue the project](CONTRIBUTING.md).

A legally obtained Xbox 360 SDK and Visual Studio 2010 compiler are required.
SDK files, generated XEXs and third-party tools are not committed.

```powershell
./validate.ps1 -XexTool C:/path/to/XexTool.exe
```

This runs four desktop suites, compiles both PowerPC targets and shaders, and checks converted Title/DLL XEX formats.
Report: build/validation.txt. These checks do not simulate console execution.

| Output | Purpose |
| --- | --- |
| Release/RGH/Resident/XenosBoost360.xex | DashLaunch plugin test candidate |
| Release/XenosBoost360-DashLaunch-Xbox360-test.zip | Local plugin test package |
| Release/RGH/Demo/XenosBoost360.xex | Separate standalone graphics demonstration; never a DashLaunch plugin |

See [build instructions](docs/BUILD.md), [research](docs/RESEARCH.md), [44-task checklist](CHECKLIST.md), [roadmap](ROADMAP.md),
[configuration](docs/CONFIGURATION.md), [resident design](docs/RESIDENT.md) and [demo controls](docs/DEMO.md).
For distant texture shimmer, foliage and thin wires, see the [image-quality implementation checklist](docs/IMAGE-QUALITY-CHECKLIST.md): it distinguishes final-image filters from title-specific AF, coverage, temporal and resolution work. These additional techniques remain planned.
For real rendered frames, FPS-cap patches, lower internal resolution, reduced effects, overclock feasibility research and stock-console notes, see the [performance checklist](docs/PERFORMANCE-CHECKLIST.md). Overclock is separate research; the plugin changes no clocks or NAND.

## Upgrading from XenosAA

Use one resident plugin entry: replace its path with Hdd:/XenosBoost360/XenosBoost360.xex; do not load both versions.
To preserve settings, copy Hdd:/XenosAA/XenosAA.ini to Hdd:/XenosBoost360/XenosBoost360.ini and copy the Titles folder (including backups).
Old INI contents are accepted; an absent Performance/Profile defaults to Original. Copy an old disable marker to XenosBoost360/XenosBoost360.disable if the new worker must stay stopped.
There is no automatic migration. Old build outputs are not renamed; use the newly built XenosBoost360 files.

Source, documentation and console UI strings use English.

## License

See LICENSE. Third-party dependencies retain their own licenses.
