# Roadmap

> **Current v1.1.1 release: boot isolation only.** The v1.1 feature build was reported to freeze at startup. See [boot recovery and diagnostics](https://github.com/heltindev/XenosBoost360/blob/main/docs/BOOT-RECOVERY.md). The information below describes the older research build, not enabled features in v1.1.1.

The detailed, counted source of truth is [CHECKLIST.md](CHECKLIST.md): 24/44 tasks implemented (54.5%) in their stated scope.
Compiled does not mean console-validated or game-compatible.

XenosBoost360 expands the original AA project to image quality and real game performance.
The original 44-task count below stays separate from the expanded performance backlog.

The [v1.0 experimental public release](https://github.com/heltindev/XenosBoost360/releases/tag/v1.0) is published. The v1.1 development update adds game launch notifications, HDD/USB selection and an experimental automatic Guide adapter. See [CHANGELOG.md](CHANGELOG.md). The hardware-validated Alpha remains pending. See the [ordered future-feature implementation checklist](CHECKLIST.md#future-features--implementation-checklist) for dependencies, tasks and acceptance gates.

## Priority: one plugin across games

The user's goal is one DashLaunch installation for different games and engines, with global defaults and optional per-title overrides.
Example games are validation targets, not a final whitelist. See [broad-compatibility architecture](docs/ARCHITECTURE.md#universal-installation-and-broad-game-compatibility).

- [ ] Validate resident operation across title transitions with one installed plugin.
- [ ] Develop a reusable final-image AA adapter with runtime capability checks and verify it in distinct engines.
- [x] Add global/title scope editing, complete title reset and scoped notification control to the native dialog; hardware validation pending.
- [ ] Expand the compatibility matrix across game types and separate unsupported rendering paths from unavailable title-specific features.
- [ ] Keep exact-build FPS/resolution/native-renderer modules inside the same plugin; no universal 60 FPS or 4x MSAA claim.

The current resident has no game render adapter; broad filtering support remains pending.

## Real FPS and performance

See [PERFORMANCE-CHECKLIST.md](docs/PERFORMANCE-CHECKLIST.md) for exact dependencies and acceptance criteria.

- [x] Rebrand project/plugin, build outputs, configuration and native UI as XenosBoost360.
- [x] Add a Performance / FPS native page and validated per-title Original / Performance / Quality requests.
- [ ] Measure actual game FPS and frame times on hardware.
- [ ] Add exact-build/TU verification, expected-byte checks and reversible per-game patch lifecycle.
- [ ] Implement supported FPS-cap/frame-pacing patches, validating simulation speed and audio/input behavior.
- [ ] Implement lower internal resolution (for example 540p/480p) and reduced shadows, native AA and motion blur where supported.
- [ ] Apply measured Original / Performance / Quality presets with requested/applied reporting.
- [ ] Research overclock feasibility separately; no automatic clock, SMC or NAND modifications.
- [ ] Document measured stock-console output-mode/storage experiments as information, since DashLaunch cannot run there.

The current profiles save preferences only. No frame interpolation or universal 60 FPS mode is promised.

## Implemented locally
- [x] Game launch notification policy and HDD/USB storage selection; hardware validation pending.
- [x] Experimental XUI Media scene discovery, layout, navigation guard and press routing; real registration and controller behavior pending.
- [x] Correct XEX export container; both variants compiled and seven desktop test suites passed.
- [x] Native cached title-name lookup and rate-limited read-only SMC temperature-query code, with desktop decoder tests.
- [x] Bounded combined diagnostic report export, native report page, best-effort exception records and interrupted-session marker.
- [x] Session-token validation for stale native UI results and a read-only VdSwap fingerprint probe; no presentation hook is installed.
- [x] Portable requested/applied state model and diagnostics with desktop tests.
- [x] Standalone shader, two-pass resolved-texture demo and separate resident diagnostics DLL.
- [x] Retail/unencrypted format conversion into separate outputs; Title/DLL inspection checks.
- [x] Persistent demo configuration with validation, replacement, backup recovery and safe defaults.
- [x] Global/per-title configuration loading in the resident worker; AA requests report Unsupported.
- [x] Low/Medium/High texture-filter parameters and demo controller controls.
- [x] Resolution-aware demo targets up to 720p; larger output modes use presentation scaling.
- [x] Native demo notification experiment and native configuration dialog.
- [x] DashLaunch resident auto-start, private HDD mapping and default configuration creation.
- [x] Automatic native plugin loading toast dispatched through a title-execution thread.
- [x] Guide-origin detection and automatic native settings modal; embedded Guide row remains pending.
- [x] Native per-title request/quality editor, debounce tests and a local DashLaunch test package.
- [x] Nonblocking demo GPU completion checks, filter bypass, interruption marker and bounded demo logs.
- [x] Four-stage demo submission benchmark and one-command validation report.

## P0: validate the console foundation
- [ ] Run the Retail-format demo manually and collect A/B images and logs.
- [ ] Verify resolve, event-query completion, settings save/relaunch and every quality level.
- [ ] Verify resident base address, image loading, storage mount, thread lifetime and title transitions.
- [ ] Capture a known title's framebuffer through an exact, verified render adapter.
- [ ] Apply the filter while preserving GPU state; default to bypass for unknown combinations.

## P1: interactive plugin and diagnostics
- [ ] **Priority UI issue:** user reports no visible XenosBoost360 entry on Xbox Guide (2026-12-02). Diagnose resident startup and modal delivery, then add a non-destructive, selectable native Guide row with verified lifecycle; see [Guide visibility investigation](docs/GUIDE-VISIBILITY.md).
- [ ] Validate native notification ABI/thread/delivery on the target kernel.
- [ ] Integrate the implemented native per-title editor as an embedded Guide XUI page/entry.
- [ ] Measure actual game frame pacing, isolated GPU cost and internal resolution.
- [ ] Add verified game names, temperature readings and Title Update numbers.
- [ ] Complete resident fault recovery and advanced crash diagnostics.

## Additional image-quality work (planned; no new filters implemented)

See [IMAGE-QUALITY-CHECKLIST.md](docs/IMAGE-QUALITY-CHECKLIST.md) for dependencies, acceptance criteria and historical evidence.

- [ ] Get the existing filter working in one verified game adapter before adding more algorithms.
- [ ] Research title-specific mipmap/sampler overrides and measure AF 2x/4x/8x/16x where supported.
- [ ] Port and evaluate SMAA 1x with its complete multi-pass/lookup-texture pipeline.
- [ ] Research temporal jitter/history/reprojection for supported titles; SMAA T2x is not a simple 1x preset.
- [ ] Evaluate alpha-to-coverage only for compatible MSAA cutout-material paths, then additional transparency sampling if affordable.
- [ ] Restrict SSAA to a measured experiment; keep DoF optional and separate from AA.
- [ ] Build the user's reference-capture set, prioritizing Forza Horizon (2012) and comparing distant detail with GTA V; verify techniques per title/mode.
- [ ] Research title-specific native MSAA 2x/4x with selective post-processing and suitable coverage, budgeting resources and FPS cost before implementation.

## P2: compatibility and publication
- [ ] Test the six-game matrix in the checklist, other plugins and prolonged sessions.
- [ ] Optimize based on actual hardware measurements.
- [ ] Release an Alpha only after console evidence is available.
