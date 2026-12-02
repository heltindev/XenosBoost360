# XenosAA - Xbox 360 DashLaunch plugin

**Native PowerPC plugin for a real Xbox 360 with RGH/JTAG and DashLaunch.**
Current target: kernel **2.0.17559.0**, with an internal HDD for settings and logs.
This is console software; desktop tests check portable logic and do not emulate an Xbox 360.

## Current status

The resident system DLL compiles with XDK 21256 and is converted into a separate Retail, unencrypted DLL XEX.
Its startup, native notification and Guide-triggered dialog code are implemented, but **have not been tested on a real Xbox 360**.
**Game framebuffer AA and an embedded Guide menu entry are still missing.**

| Feature | Implemented behavior | Hardware status |
| --- | --- | --- |
| DashLaunch plugin | Resident DLL starts automatically after loading | Untested |
| Native loading notification | Automatically requests "XenosAA plugin loaded. Game AA unavailable." | Untested |
| Central Xbox/Guide button | Detects Guide opening and requests a native XenosAA modal | Untested; not a Guide XUI row |
| Settings | AA request and Low/Medium/High quality saved by Title ID | Console I/O untested |
| Diagnostics | Title ID, raw execution versions, uptime, output size and available RAM; rotating logs | Untested |
| AA in games | No game render adapter exists; enabled requests report Unsupported | Not implemented |
| Standalone GPU demo | Separate synthetic-scene AA demo and benchmark | Compiled; untested |

The plugin never announces game AA as active merely because it loaded or a setting was enabled.
An active toast is reserved for a future renderer-confirmed state.
No game, NAND, existing Guide resource or notification permission patch is installed.

## DashLaunch installation for testing

Use **Release/RGH/Resident/XenosAA.xex**, not the standalone demo.
The local test package is **Release/XenosAA-DashLaunch-Xbox360-test.zip**.
It contains the plugin, default INI, a launch.ini snippet and installation instructions.

1. Copy the resident XenosAA.xex and XenosAA.ini to **Hdd:/XenosAA/**.
2. In DashLaunch > Plugins, select an empty slot and point it to **Hdd:/XenosAA/XenosAA.xex**.
3. Save your existing launch.ini, then reboot when ready to test.

Example only, assuming plugin5 is empty:

```ini
[Plugins]
plugin5 = Hdd:\XenosAA\XenosAA.xex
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
```

The loading toast starts automatically after a title becomes stable.
With OpenOnGuide enabled, pressing the central Xbox button schedules the native configuration dialog.
This is an automatic modal associated with Guide opening, not an embedded XenosAA item inside the original Guide.
The original Guide resources are unchanged; modal stacking and delivery need console testing.

The dialog saves requests and quality for the current game.
Because no game render adapter exists, requesting AA On produces Unsupported and an explanatory native toast.
Set OpenOnGuide=false to stop automatic dialogs.
Create Hdd:/XenosAA/XenosAA.disable to stop the worker; remove its plugin entry and reboot to unload it.

## Development and validation

Open **[XenosAA.sln](XenosAA.sln)** in **Visual Studio 2010** and select **Release | Xbox 360**.
The solution contains native **XenosAA.Plugin** (DashLaunch DLL) and **XenosAA.Demo** (standalone title) projects, shared headers, shaders and configuration files.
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
| Release/RGH/Resident/XenosAA.xex | DashLaunch plugin test candidate |
| Release/XenosAA-DashLaunch-Xbox360-test.zip | Local plugin test package |
| Release/RGH/Demo/XenosAA.xex | Separate standalone graphics demonstration; never a DashLaunch plugin |

See [build instructions](docs/BUILD.md), [research](docs/RESEARCH.md), [44-task checklist](CHECKLIST.md), [roadmap](ROADMAP.md),
[configuration](docs/CONFIGURATION.md), [resident design](docs/RESIDENT.md) and [demo controls](docs/DEMO.md).
For distant texture shimmer, foliage and thin wires, see the [image-quality implementation checklist](docs/IMAGE-QUALITY-CHECKLIST.md): it distinguishes final-image filters from title-specific AF, coverage, temporal and resolution work. These additional techniques remain planned.

Source, documentation and console UI strings use English.

## License

See LICENSE. Third-party dependencies retain their own licenses.
