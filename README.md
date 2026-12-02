# 🎮 XenosBoost360

> **v1.1.1 boot isolation:** v1.1 was reported to cause severe startup freezes. The current release is a diagnostic-only XEX, not the previous feature build. Do not use v1.1. See [boot recovery and log locations](docs/BOOT-RECOVERY.md). The feature table below describes historical research, not enabled v1.1.1 behavior.

**One resident homebrew plugin for Xbox 360 image-quality and performance research.**

The goal is to install once, use global defaults across different games, and apply optional title-specific adjustments where supported. Forza Horizon is our main visual reference for clean edges and stable distant scenery.

> 🚧 **Development build:** game anti-aliasing and FPS improvements are not implemented. The resident plugin, menus, settings, title metadata, temperature-query code and report exporter compile locally. No successful real-console validation has been recorded.

## v1.1.1 — recovery baseline

Owner logs now confirm successful plugin attach, disk logging and one completed diagnostic session. See [native menu delivery probe](docs/MENU-PROBE.md) for the separate v1.1.2-test.1 candidate. The native Media row remains unimplemented in stock HUD; owner reports notification and shortcut failure. See [native Guide investigation](docs/GUIDE-VISIBILITY.md#owner-test-evidence-and-native-host-integration-gate). The [offline notification and controller menu test prerelease](https://github.com/heltindev/XenosBoost360/releases/tag/v1.1.2-test.2) is separate from the recovery release and is not marked Latest.

[Download XenosBoost360.xex](https://github.com/heltindev/XenosBoost360/releases/latest/download/XenosBoost360.xex). Only the XEX is distributed. No INI is required.

Install at `Hdd1:/APLICATIVOS/XenosBoost360/XenosBoost360.xex` (the loader may display Hdd: instead). Disable the old plugin first, confirm the console boots normally, preserve launch.ini, and keep a recovery method available before a controlled test. Send `Boot.log` and `Boot.previous.log` from the same folder after testing, if available. Eight desktop suites passed; the Retail DLL is 69,632 bytes (68 KiB), down from 135,168 bytes (132 KiB). No console boot success is claimed.

## 🧩 Historical v1.1 research capabilities (disabled in v1.1.1)

| Component | Current behavior | Validation |
| --- | --- | --- |
| Resident plugin | Starts a background worker when DashLaunch loads it | PowerPC build/format checks pass; hardware pending |
| Native menu | Normal build: Guide-triggered selector; experimental build: automatic Media-tab XUI registration attempt with A/B handling | Compiled; visibility/controller behavior unverified |
| Game launch notification | Requests one English native toast per observed non-system title session | Desktop policy tests pass; console delivery pending |
| Storage | HDD-first, then existing writable USB aliases | Compiled; console storage behavior pending |
| Global/title settings | Edit AA requests, quality, profile and notifications; reset a title to global defaults | Storage/scope logic tested on PC; console I/O pending |
| Title metadata | Title ID, Media ID, raw versions; cached title name when XAM supplies a valid result | Parsing tested; native queries unverified |
| Sensors | Read-only SMC CPU/GPU/eDRAM/chassis temperature query, at most once per 10 seconds | Decoder tested; readings need hardware comparison |
| Diagnostics | Rotating logs, best-effort exception records and combined `Report.txt` export | Export bounds/replacement tested on PC |
| Presentation research | Read-only VdSwap export/address/instruction fingerprint inspection | Does not install a hook or process frames |
| Standalone demo | Separate synthetic scene with experimental AA and a four-stage benchmark | Compiled; console testing pending |
| AA / FPS changes in games | No game renderer or performance patches | Not implemented |

The [developer checklist](CHECKLIST.md) tracks **24/44 original tasks implemented in their stated local scope (54.5%)**. This counts tasks, not effort or production readiness. Additional global-UI/report/recovery work is tracked separately.

## ▶️ Historical v1.1 behavior (not enabled in v1.1.1)

Expected behavior on the supported console, **still awaiting hardware validation**:

1. DashLaunch loads the **Resident** XEX. The worker waits briefly and checks kernel **2.0.17559.0**.
2. It selects an existing writable HDD or USB alias, creates `XenosBoost360/` and `Titles/`, and creates default settings when missing. A `.disable` marker stops the worker.
3. Once a title is stable, it requests the native message **“XenosBoost360 loaded. Game AA/FPS patches unavailable.”**
4. It records title/session information, output size, available RAM, cached names and valid temperature replies. Missing data remains unknown.
5. The normal build requests the native selector when opening Guide. The separate experimental build attempts to add a selectable Media row when that tab receives focus. Open **More / close → Settings scope** to edit global defaults or this title's complete profile.
6. Open **More / close → Diagnostics / report → Export report** to save `Hdd:/XenosBoost360/Report.txt`. A successful export is shown in the dialog and logged.
7. Selecting AA On, Performance or Quality saves a request. **It does not change game graphics, resolution or FPS.**

**Game launch notification (source update):** the resident requests a native Xbox toast once per observed non-system title session: "XenosBoost360 activated for this title. Game AA/FPS patches unavailable." Existing notification preferences apply. Visible delivery requires real-console testing.

**Console feedback (2026-12-02):** the user reports that XenosBoost360 does not appear in the Xbox Guide. The supplied photograph shows a visible `GodStix Tools: conectado` row in the Media blade, but no XenosBoost360 entry. Plugin loading and modal delivery remain unconfirmed. The desired behavior is a persistent, selectable native Guide row, not just an automatically opened modal. See [Guide visibility investigation](docs/GUIDE-VISIBILITY.md).

The normal build retains the Guide-triggered selector. The experimental build attempts to register a native Media entry using a chained XUI filter; native event delivery and actual visibility are not confirmed. Unsupported kernels/storage failures can stop startup. Native UI, sensors and long sessions still need console testing.

## 🖥️ Requirements

- A real Xbox 360 with **RGH/JTAG and DashLaunch**, or an already active Bad Update / ABadAvatar runtime with a compatible system-plugin loader (experimental target only).
- Current kernel target: **2.0.17559.0**.
- An existing writable HDD or USB alias for settings, reports and logs.

This plugin does not run on a stock/locked console. Homebrew, emulators and original Xbox backward compatibility need separate validation.

## 📦 Historical packages and installation (use the boot recovery guide for v1.1.1)

For the current diagnostic-only XEX use the [latest release](https://github.com/heltindev/XenosBoost360/releases/latest) and [boot recovery guide](docs/BOOT-RECOVERY.md). The following describes the older research package; do not install it. Use the resident plugin, not the separate demo:

| Generated output | Purpose |
| --- | --- |
| `Release/RGH/Resident/XenosBoost360.xex` | DashLaunch plugin candidate |
| `Release/XenosBoost360-DashLaunch-Xbox360-test.zip` | Local test package: plugin, settings, fresh example, launch snippet, quick start and installation guide |
| `Release/RGH/Demo/XenosBoost360.xex` | Standalone demo; launch manually as an app |
| `Release/RGH/ExperimentalGuide/XenosBoost360.xex` | Separate research-only native Media registration candidate; hardware validation pending |

1. Back up your existing `launch.ini`.
2. Copy the resident XEX and INI to `Hdd:/XenosBoost360/`.
3. In DashLaunch → Plugins, choose an **empty** slot and select `Hdd:/XenosBoost360/XenosBoost360.xex`.
4. Save your existing configuration and reboot when ready to test.

Do not replace your whole `launch.ini` with the snippet. Existing occupied plugin slots must be preserved. Builds do not deploy to a console automatically.

See [installation, disabling and migration](docs/INSTALL-DASHLAUNCH.md) and the [package quick start](docs/TEST-PACKAGE.md). Binaries are generated locally; they are not committed to this source repository.

## ⚙️ Default settings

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

Global settings: `Hdd:/XenosBoost360/XenosBoost360.ini`.
Title overrides: `Hdd:/XenosBoost360/Titles/XXXXXXXX.ini`.
Profiles are complete snapshots, including notification and Guide options. Global edits do not override a valid title profile; **Reset this title** removes that profile and its recovery files.

`Graphics/Quality` is the requested AA filter level. `Performance/Profile` is a separate Original/Performance/Quality preference. See [configuration and recovery](docs/CONFIGURATION.md).

## 🌍 Broad compatibility goal

The initial game list is a validation matrix, not a final whitelist. We want a reusable final-image filter across different engines, with capability checks and bypass when unsupported.

Unlocking FPS, changing internal resolution, native MSAA/AF and material/effect edits need exact game-build support. Those optional modules should live inside the same plugin. Higher image quality can cost GPU time; universal 60 FPS or free 4x MSAA is not promised.

See [architecture](docs/ARCHITECTURE.md), [image-quality research](docs/IMAGE-QUALITY-CHECKLIST.md) and [performance work](docs/PERFORMANCE-CHECKLIST.md).

## 🚀 Future features and implementation plan

The [v1.0 first public release](https://github.com/heltindev/XenosBoost360/releases/tag/v1.0) is available as an experimental foundation. Every feature below is pending; existing settings do not activate these effects. Priorities describe dependencies, not promised release dates.

| Priority | Future feature | Implementation approach | Completion evidence |
| --- | --- | --- | --- |
| P0 | Real Xbox 360 testing | Validate resident DLL, native dialogs, sensors, settings, report export, standalone demo and recovery on kernel 17559. | Console logs, captures and documented pass/fail results. |
| P1 | Game framebuffer integration | Verify the presentation ABI and resource ownership; start with a read-only observation adapter, then resolve the actual color surface into a separate sampleable texture. | Correct frames across title transitions, no corruption or resource leaks. |
| P1 | In-game anti-aliasing | Port the demo's FXAA-style pass to a verified game adapter; preserve GPU state and bypass unsupported paths. | Matching AA Off/On captures, measured cost and working runtime toggle. |
| P1 | Real FPS counter and GPU timing | Count verified game-frame events, distinguish presents from displayed frames, collect frame-time statistics and supported GPU timing. | Repeatable measurements against independent captures; unknown values stay unknown. |
| P2 | Xbox Guide integration | Research a supported XUI entry and lifecycle; reuse the existing scoped settings editor, preserve stock navigation and keep the native modal fallback. | Controller navigation, repeated open/close, title changes and no Guide regressions. |
| P2 | FPS unlock and frame pacing | Build exact-title/TU capability modules; validate limiter and simulation behavior with reversible changes and original-behavior fallback. | A/B frame times, correct game speed, physics, audio and input. |
| P2 | Internal resolution control | Change verified title render-target dimensions together with viewport, depth, resolve, scaling and HUD assumptions. | Actual internal dimensions verified, no artifacts, measured resource cost. |
| P3 | Graphics and effects improvements | Evaluate mipmaps/AF, native MSAA and coverage, shadows, motion blur and SMAA separately; temporal AA/SSAA only after resource and timing prerequisites. | Scene-specific image comparisons, measured frame-time and memory tradeoffs, safe rollback. |

**Development order:** hardware foundation → read-only presentation observation and measurements → framebuffer adapter → FXAA with state restoration → Guide integration and exact-build performance modules → broader compatibility and advanced graphics. Recovery and bypass are required at every stage, not deferred to the end.

The [detailed implementation checklist](CHECKLIST.md#future-features--implementation-checklist) contains ordered engineering tasks, proposed source-module boundaries, dependencies, test procedures and acceptance gates. See also the [image-quality checklist](docs/IMAGE-QUALITY-CHECKLIST.md) and [performance checklist](docs/PERFORMANCE-CHECKLIST.md).

## 🛠️ Build and validation

Open [XenosBoost360.sln](XenosBoost360.sln) in Visual Studio 2010 with a legally obtained Xbox 360 SDK, then select **Release | Xbox 360**.

```powershell
./validate.ps1 -XexTool C:/path/to/XexTool.exe
```

This runs **eight desktop suites**, compiles both PowerPC targets/shaders and checks separate Retail/unencrypted Title and DLL outputs. Report: `build/validation.txt`.

PC tests cover state/configuration, scoped storage, profile reset, session tokens, telemetry decoding, report limits and diagnostics. They do not emulate console execution or establish a compatible game renderer.

- [Developer checklist](CHECKLIST.md) · [Roadmap](ROADMAP.md)
- [Build instructions](docs/BUILD.md) · [VS2010 setup](docs/VISUAL-STUDIO-2010.md)
- [Diagnostics and report contents](docs/DIAGNOSTICS.md) · [Demo controls](docs/DEMO.md)
- [Resident design](docs/RESIDENT.md) · [Research references](docs/RESEARCH.md)
- [Contributor guide](CONTRIBUTING.md) · [Glossary](docs/GLOSSARY.md)

All project documentation, comments and UI strings are maintained in **English**. The previous project name was XenosAA. See [LICENSE](LICENSE); third-party work retains its own license.

Native Media bridge experiment: see [Guide visibility](docs/GUIDE-VISIBILITY.md) and the [hardware test matrix](docs/GUIDE-HARDWARE-TEST.md). The automatic XUI filter, scene discovery and native press routing compile locally, but the stock Guide lifecycle and coexistence are not verified. The normal build does not install the filter. Keep recovery available and do not hot-unload the experimental DLL.
