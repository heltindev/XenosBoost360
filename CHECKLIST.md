# Development checklist

Updated 2026-12-02. **22/44 tasks implemented (50%)** by task count, not complexity.
Checked means implemented and locally tested or compiled in the stated scope.
No console test has been performed. Demo features do not imply game support.

**User goal: one DashLaunch plugin for broad support across games and engines.**
Prioritize a reusable final-image AA adapter, global defaults and optional title overrides; see the [universal-plugin tasks](docs/ARCHITECTURE.md#universal-installation-and-broad-game-compatibility).
Known games are initial validation targets. Generic rendering compatibility and exact-build FPS/resolution/native-AA patches must be tracked separately; neither is currently implemented for games.

Project name: **XenosBoost360** (formerly XenosAA), covering image quality and real FPS.
See the [performance implementation checklist](docs/PERFORMANCE-CHECKLIST.md) for the added scope:
FPS-cap/frame-pacing patches, lower internal resolution, reduced shadows/native AA/motion blur, measured presets, separate overclock research and stock-console notes.
The native Performance / FPS page and per-title profile preferences are implemented; game optimizations are pending.
This expanded scope is not included in the historical 22/44 AA foundation count.

For distant textures, foliage, thin wires and additional AA techniques, see the [image-quality implementation checklist](docs/IMAGE-QUALITY-CHECKLIST.md).
That expanded backlog covers game integration, mipmaps/AF, SMAA 1x/T2x, alpha coverage, SSAA and optional DoF. It is not counted in the 44-task percentage; those new effects are not implemented in the resident plugin.
It now also tracks Forza Horizon as the user's main visual reference, the other supplied games as capture/research targets, and title-specific native MSAA plus post-processing experiments. Exact historical techniques remain qualified by evidence; these additions are pending research.

## Project foundation (5/6)
- [x] Project structure.
- [x] Xbox 360 SDK integration.
- [x] PowerPC compilation.
- [x] Standalone title XEX build.
- [x] Separate resident system DLL XEX build.
- [ ] Retail/RGH conversion AND hardware validation. Conversion now succeeds and inspections identify Retail, Not-Encrypted, Title/DLL respectively; actual loading and resident base address remain unverified.

## Graphics engine (4/9)
- [x] Original experimental directional FXAA-style shader.
- [x] Two-pass resolved-texture processing in the standalone demo.
- [ ] Intercept VdSwap with a verified ABI, instruction signature and lifecycle.
- [ ] Capture game framebuffers.
- [ ] Apply AA to games.
- [ ] Preserve and restore a game's original GPU state.
- [x] Low/Medium/High shader parameters and controller selection in the demo.
- [ ] Measure performance impact on hardware. A four-stage demo benchmark is compiled; results report submitted frames/s, not displayed FPS or isolated GPU time.
- [x] Parameterized demo render target for supported output sizes, capped at 1280x720. 1080p output uses presentation scaling; full 1080p/eDRAM tiling and game resolution adapters are pending.

## Interface and notifications (4/7)
- [x] Native XShowMessageBoxUI configuration dialog in the demo.
- [x] Native notification code: demo Off by default; resident loading toast automatic and On by default, dispatched on a title thread. Delivery untested.
- [ ] Add XenosBoost360 to the Xbox Guide.
- [ ] Toggle AA during other games.
- [x] Automatic save/load of demo settings, validation, temporary-file replacement and last-known-good backup recovery.
- [ ] Validate native notification ABI, eligible thread and visible delivery on hardware.
- [x] Per-title configuration file loading and a Guide-triggered native request/quality editor in the resident worker; no embedded Guide row or game renderer exists yet.

## Diagnostics (8/15)
- [x] Title ID polling (resident candidate; hardware unverified).
- [x] Media ID and raw execution/base versions (not inferred Title Update number).
- [x] Session duration.
- [x] Observed title start/end events (polling limitations apply).
- [x] Approximately five-second heartbeat.
- [x] Bounded log rotation, including demo text logs.
- [x] Available physical RAM query.
- [x] Output resolution query (not game internal resolution).
- [ ] Verified game names.
- [ ] Actual game FPS.
- [ ] Actual game internal resolution.
- [ ] CPU/GPU temperatures.
- [ ] GPU processing time.
- [ ] Title Update number.
- [ ] Advanced crash diagnosis/dumps.

## Testing and publication (1/7)
- [x] Automated desktop settings, diagnostics, configuration/recovery and quality tests.
- [ ] Test the demo on Xbox 360.
- [ ] Test the resident DLL.
- [ ] Test coexistence with other plugins.
- [ ] Complete recovery for the resident renderer and lifecycle. Demo has AA-off recovery after an unclean run and bypass on filter/query resource failures; hard GPU hangs and dynamic resident unload remain unresolved.
- [ ] Test prolonged sessions and title transitions.
- [ ] Publish first Alpha.

## Evidence and next steps

Run `./validate.ps1` for desktop tests, both SDK builds, separate Retail-format conversion and format inspections.
Report: `build/validation.txt`; generated executables: `Release/RGH/Demo/XenosBoost360.xex` and `Release/RGH/Resident/XenosBoost360.xex`.

1. When ready to test on the real Xbox 360, follow docs/INSTALL-DASHLAUNCH.md for the resident test package. Verify startup notification, Guide-triggered modal, per-title saves and logs.
2. Verify resident image base coexistence, HDD mapping and title-thread lifecycle; also launch the standalone demo manually to compare AA Off/On and benchmark results.
3. Develop a verified render adapter for one known title/kernel combination; preserve GPU state and bypass unknown combinations.
4. Only then expand game compatibility and integrate Guide XUI.

Hardware matrix (all pending):

| Game | Scene |
| --- | --- |
| GTA V | Wires, buildings, vegetation |
| Red Dead Redemption | Fences, vegetation, distant objects |
| GTA IV | Buildings, shadows, vehicles |
| Minecraft | Block edges and distant objects |
| Forza Horizon | Cars, track edges and fences |
| Far Cry 3 | Vegetation and scenery |
