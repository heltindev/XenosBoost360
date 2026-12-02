# 📋 Development checklist

Updated 2026-12-02. **24/44 tasks implemented (54.5%)** by task count, not complexity.
Checked means implemented and locally tested or compiled in the stated scope.
No console test has been performed. Demo features do not imply game support.

**User goal: one DashLaunch plugin for broad support across games and engines.**
Prioritize a reusable final-image AA adapter, global defaults and optional title overrides; see the [universal-plugin tasks](docs/ARCHITECTURE.md#universal-installation-and-broad-game-compatibility).
Known games are initial validation targets. Generic rendering compatibility and exact-build FPS/resolution/native-AA patches must be tracked separately; neither is currently implemented for games.

Project name: **XenosBoost360** (formerly XenosAA), covering image quality and real FPS.
See the [performance implementation checklist](docs/PERFORMANCE-CHECKLIST.md) for the added scope:
FPS-cap/frame-pacing patches, lower internal resolution, reduced shadows/native AA/motion blur, measured presets, separate overclock research and stock-console notes.
The native Performance / FPS page and per-title profile preferences are implemented; game optimizations are pending.
This expanded scope is tracked separately from the original 44-task AA foundation count.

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
- [ ] Intercept VdSwap with a verified ABI, instruction signature and lifecycle. A read-only export/address/four-instruction probe is implemented; no detour, frame capture or GPU writes are installed.
- [ ] Capture game framebuffers.
- [ ] Apply AA to games.
- [ ] Preserve and restore a game's original GPU state.
- [x] Low/Medium/High shader parameters and controller selection in the demo.
- [ ] Measure performance impact on hardware. A four-stage demo benchmark is compiled; results report submitted frames/s, not displayed FPS or isolated GPU time.
- [x] Parameterized demo render target for supported output sizes, capped at 1280x720. 1080p output uses presentation scaling; full 1080p/eDRAM tiling and game resolution adapters are pending.

## Interface and notifications (4/7)
- [x] Native XShowMessageBoxUI configuration dialog in the demo.
- [x] Native notification code: demo Off by default; resident loading toast automatic and On by default, dispatched on a title thread. Delivery untested.
- [ ] Add XenosBoost360 to the Xbox Guide. User-reported missing entry on 2026-12-02; see [Guide visibility investigation](docs/GUIDE-VISIBILITY.md).
- [ ] Toggle AA during other games.
- [x] Automatic save/load of demo settings, validation, temporary-file replacement and last-known-good backup recovery.
- [ ] Validate native notification ABI, eligible thread and visible delivery on hardware.
- [x] Global/per-title configuration loading and a Guide-triggered native editor, including scope selection, complete title-profile reset and notification control; no embedded Guide row or game renderer exists yet.

## Diagnostics (10/15)
- [x] Title ID polling (resident candidate; hardware unverified).
- [x] Media ID and raw execution/base versions (not inferred Title Update number).
- [x] Session duration.
- [x] Observed title start/end events (polling limitations apply).
- [x] Approximately five-second heartbeat.
- [x] Bounded log rotation, including demo text logs.
- [x] Available physical RAM query.
- [x] Output resolution query (not game internal resolution).
- [x] Native cached title-name lookup with bounded UTF-16/UTF-8 validation and explicit unknown/cache-error fallback. Runtime source is XAM, not an inferred ID table; console cache behavior remains unverified.
- [ ] Actual game FPS.
- [ ] Actual game internal resolution.
- [x] Read-only CPU/GPU temperature-query code via SMC getter 0x07, fractional decoding, validity checks and a 10-second interval. eDRAM/chassis are also decoded. Actual readings remain hardware-unverified.
- [ ] GPU processing time.
- [ ] Title Update number.
- [ ] Advanced crash diagnosis/dumps. Best-effort worker/UI exception code/address records and an interrupted-session marker are implemented; full dumps, hard hangs and fault recovery remain pending.

## Testing and publication (1/7)
- [x] Seven automated desktop suites covering settings, diagnostics, scoped configuration/recovery/reset, UI/session policy, temperature/name decoding and bounded report export.
- [ ] Test the demo on Xbox 360.
- [ ] Test the resident DLL.
- [ ] Test coexistence with other plugins.
- [ ] Complete recovery for the resident renderer and lifecycle. Demo has AA-off recovery after an unclean run and bypass on filter/query resource failures; hard GPU hangs and dynamic resident unload remain unresolved.
- [ ] Test prolonged sessions and title transitions.
- [ ] Publish first hardware-validated Alpha (the experimental v1.0 is already public; hardware validation is still pending).

## Additional implemented work (outside the original 44-task count)

- [x] Publish the first experimental public release: [v1.0](https://github.com/heltindev/XenosBoost360/releases/tag/v1.0), with resident XEX, installation ZIP and verified SHA-256 digests. This does not satisfy the hardware-validated Alpha gate.

- Global-default and current-title editing in the native dialog, with complete-profile fallback/reset.
- Notifications toggle in the selected settings scope.
- Same-Title-ID session tokens to reject stale native UI results across observed exits/relaunches.
- Read-only presentation-entry fingerprint collection; it is not a presentation hook.
- Diagnostic UI and bounded combined `Report.txt` export with replacement/failure checks.
- Best-effort `Fault.log` exception records and `Resident.running` interruption marker; neither is a full crash dump.
- Kernel-only worker delay instead of relying on title-runtime Sleep state.

All console-facing behavior above is compiled but not hardware-validated.

## Additional launch notification (outside the original 44 tasks)

- [x] Source: request one English native toast per observed non-system title session, respecting notification preferences and avoiding a duplicate boot toast.
- [x] VS2010/XDK local validation of commit `755a991`: six portable suites passed; demo and resident PowerPC builds passed; Retail/unencrypted DLL conversion and inspection passed. Resident SHA-256: `A0A0E6399B0006D8A9DC3685489DAF5A630A315939FFDED80AF7B8B6233FA50E`.
- [ ] On console, verify visible native toast on each game entry and same-title relaunch, no repetition while playing, no overlap with Guide, and coexistence with GodStix.

## Cross-runtime compatibility and Guide selector (outside original 44 tasks)

- [x] Source: HDD and existing USB storage alias fallback; no NAND writes.
- [x] Source: Guide-triggered native selector, default XenosBoost360 button opens settings; closing before dispatch cancels the pending selector.
- [x] Cross-runtime selector and storage source compiled at eacfeb6; six portable test suites passed and Retail DLL format checked. Hardware validation remains pending.
- [ ] Validate RGH/JTAG and ABadAvatar/Bad Update independently, including HDD-less consoles, restart behavior, GodStix coexistence and native Media blade entry.

## Native Media button bridge (outside original 44 tasks)

- [x] Source: create a native XuiButton and route its XN_PRESS to the existing settings worker via a session token, when a compatible Guide host calls the bridge.
- [x] Correct missing export container (IM1034/IM1040); experimental SDK build at `cb1cdd7` produced neither warning. Four bridge symbols listed in generated import library; seven portable suites passed. Normal build also passed Retail DLL inspection.
- [ ] Verify exported ABI at runtime on Xbox 360.
- [x] Source: scene-ready callback discovers Media Tab3 and a free row; native reciprocal Up/Down reachability guard.\n- [ ] Install a verified stock Guide lifecycle/event host adapter; callback is not yet invoked automatically by the resident.\n- [ ] Validate actual controller focus and A/B behavior on console.
- [ ] Test stock Media blade with and without GodStix on RGH and temporary exploit runtimes.

## Future features — implementation checklist

Added after the v1.0 public development release (2026-12-02). These are **uncompleted subtasks**, not extra items in the original 44-task metric. The proposed module names below are design suggestions, not existing source files. Use the installed, legally obtained XDK and existing project research; verify APIs and resource semantics before selecting an implementation. No universal hook, address, FPS gain or GPU support is assumed.

### P0 — Real Xbox 360 baseline and recovery

Dependencies: the published resident and separate local demo, RGH/JTAG, DashLaunch, kernel 2.0.17559.0, internal HDD, backup launch.ini and a known recovery method.

- [ ] Record motherboard, kernel, output mode, DashLaunch version, loaded plugins and exact executable hashes; keep a recovery route available before enabling the plugin.
- [ ] Boot the console with the resident DLL in an empty plugin slot; check startup logs, image-base coexistence, HDD mapping and shutdown marker behavior.
- [ ] Exercise native notification delivery and Guide-triggered modal with repeated controller open/close, scope selection, settings save/load, title reset and report export.
- [ ] Verify title identity, available RAM, output dimensions and sensor readings with independent known-good tools; test missing cache and storage failure paths.
- [ ] Launch the separate demo manually; test all AA quality levels, AA Off/On, 480p/720p and larger output scaling, benchmark completion and visual correctness.
- [ ] Test dashboard → game → dashboard, same-title relaunch, other plugins, abrupt reboot and prolonged sessions; document failures before touching any game rendering.
- [ ] Verify disabling and reboot recovery. Do not rely on dynamic DLL unload or a software watchdog to recover a hard GPU hang.

Acceptance: keep a console test matrix and Report.txt/logs with exact build IDs, visible results and recovery outcomes. No console feature is marked validated merely because it compiled.

### P1 — Presentation observation and game framebuffer integration

Dependencies: P0 baseline; existing read-only VdSwap probe in src/resident.cpp; standalone resolve path in src/demo.cpp. Proposed isolation: render_adapter, presentation_observer and resource_lifetime modules.

- [ ] Select a first known title/build and record Title ID, Media ID, executable hash, execution/base versions, verified TU and kernel; start with a controlled homebrew rendering fixture before a commercial game.
- [ ] Review XDK declarations, licensed/public references and hardware traces to establish presentation ABI, thread ownership, call ordering, render context and resource lifetime. Treat the current fingerprint as evidence only, not proof of a safe hook.
- [ ] Implement a versioned adapter capability record and read-only observation mode; reject mismatches and unsupported contexts. Confirm that observed events belong to the active title rather than dashboard/UI or stale sessions.
- [ ] Verify which resource contains the final scene, its dimensions, format, pitch, multisample/resolve state, tiling, color space and presentation timing; distinguish actual game render targets from display output.
- [ ] Establish a verified presentation integration point using the correct ABI, synchronization and lifecycle. Keep the original path available and verify that observation does not change rendering.
- [ ] Resolve/copy the identified color resource to a separate sampleable texture using supported GPU operations. Avoid CPU readback in the normal frame path, and never sample and write the same surface concurrently.
- [ ] Track title-session generation, target changes and in-flight GPU work; allocate once per compatible resource configuration and release only after safe completion.
- [ ] Add bounded diagnostics for adapter identity, capture status, resource dimensions, bypass reason and timing; keep the render path free of disk I/O and blocking waits.
- [ ] Test original path versus observation/capture on repeated presents, resolution changes, Guide overlays and title transitions.

Acceptance: verified frame identity, correct color/size/resolve, unchanged original presentation in observation mode, no stale-resource use or visible corruption. Unknown ABI/resource layout must bypass rather than guess.

### P1 — Apply anti-aliasing inside games

Dependencies: verified framebuffer adapter; existing src/fxaa_texture.hlsl and demo pipeline. Proposed module: aa_pipeline with resource and GPU-state guards.

- [ ] Reuse or adapt the existing FXAA-style shader with actual sampled texture dimensions and inverse pixel size; check gamma/color handling, UV alignment and target format.
- [ ] Implement the fullscreen GPU pass using separate input/output resources, then route the filtered result through the verified presentation path.
- [ ] Inventory and save all GPU state the pass changes, including render/depth targets, viewport/scissor, shaders, textures/samplers, vertex bindings, blend/depth/raster states and constants where applicable; restore on success, early exit and failure.
- [ ] Establish synchronization and ownership so the title and plugin cannot concurrently mutate the same rendering state; never issue GPU commands from the settings worker without a verified rendering context.
- [ ] Map existing AA Off/Low/Medium/High settings to the renderer. Distinguish requested, supported, applied and bypassed status. Off must use the original path.
- [ ] Decide whether the filter runs before HUD composition or after it based on verified title ordering; compare text, UI sharpness, thin geometry and moving scenery.
- [ ] Enforce measured GPU time and memory budgets; fall back to bypass on unsupported formats, allocation failure, lost resources, transition or excessive cost.
- [ ] Compare repeatable A/B captures of fences, foliage, wires, road edges and distant scenery with Forza Horizon as a visual reference; check frame times and stability at every quality level.
- [ ] Validate a second distinct engine before describing the adapter as reusable; retain per-title exceptions and default bypass for unverified paths.

Acceptance: on at least one verified game, AA changes the actual rendered image, runtime Off/On works, GPU state is restored, HUD is acceptable, and cost/recovery are measured. Demo-only results cannot close this item.

### P1 — Actual game FPS, frame times, resolution and GPU cost

Dependencies: verified presentation observation; internal target identification; hardware timing capability research. Proposed module: frame_telemetry.

- [ ] Timestamp eligible game-frame events with a validated monotonic clock; distinguish title-rendered frames, present requests, repeats and display refresh. Label the measured metric accurately.
- [ ] Compute rolling FPS from elapsed time and frame count, frame-time median/p95/p99 and dropped/repeated-frame indicators only when detectable; reset on title changes or long discontinuities.
- [ ] Verify presented/displayed frame estimates against external capture of a repeatable scene; do not count worker polling, dashboard UI or demo submissions as game FPS.
- [ ] Query actual game render-target dimensions at the verified scene stage; separately log internal resolution, output resolution and dynamic-resolution changes.
- [ ] Investigate supported nonblocking GPU timing/query facilities and timestamp semantics on Xenos; measure baseline and filter pass cost without forcing a per-frame GPU stall.
- [ ] If GPU timing or verified TU identification is unavailable, report unknown rather than infer from CPU wall time or raw execution versions.
- [ ] Feed bounded snapshots into existing diagnostics and Report.txt; add an optional FPS overlay only after a safe rendering context, placement, state restoration and overlay cost are validated.
- [ ] Record comparable fixed-scene baseline and enabled samples after warm-up, with identical output mode and game build; store sample duration and frame-time statistics.

Acceptance: reproducible and independently checked measurements, truthful metric labels, no significant observer-induced performance regression, and no fabricated values.

### P0 usability — Xbox Guide XUI integration (user-reported visibility issue; prioritize now)

Dependencies: P0 native UI validation and confirmed XAM/XUI lifecycle. This is distinct from the existing Guide-triggered modal. The user reports no XenosBoost360 entry; their photo shows GodStix Tools in the Media blade. First establish resident startup and whether the existing modal fires, then implement and test the visible row. Track the following incident separately from the original 44-task count:

- [ ] Collect startup toast, resident logs and report (if present), exact installed XEX, kernel and DashLaunch slot; distinguish failed loading from missing UI registration.
- [x] Compile the read-only Guide environment/state and menu-dispatch diagnostics with VS2010/XDK (commit `755a991`); console evidence remains pending.
- [ ] Inspect the Media/Settings blade extension mechanism and coexistence with the visible GodStix entry using authorized local resources; do not assume GodStix implementation details from the photo.
- [ ] Confirm a persistent `XenosBoost360` row is visible and selectable with A, opens settings, and returns with B without disturbing stock entries or GodStix.
- [ ] Retest from dashboard and a running game; record screenshots and logs for repeated Guide opens.


- [ ] Research an authorized non-destructive extension point and resource lifecycle for kernel 17559; confirm compatibility with stock Guide navigation and other plugins before selecting an approach.
- [ ] Prototype an isolated XUI page/entry with native controller focus, back action, safe registration and failure fallback. Do not replace existing Guide resources blindly.
- [ ] Reuse the existing scoped settings model: AA quality, performance profile, notification preferences, title reset and diagnostics/report page.
- [ ] Display requested versus applied capability and unknown telemetry clearly; disable unsupported controls or explain why they cannot be applied.
- [ ] Keep UI dispatch on the verified title/UI thread; send settings changes through the existing worker-owned persistence path.
- [ ] Verify repeated open/close, focus, cancellation, dashboard/game transitions, same-ID relaunch, multiple plugins and fallback to the current native dialog.

Acceptance: a visible native Guide entry opens the settings without replacing or breaking original navigation; unsupported kernels retain the safe fallback.

### P2 — FPS unlock and frame pacing

Dependencies: P1 telemetry and exact-build identity; see [performance checklist](docs/PERFORMANCE-CHECKLIST.md). Proposed module: title_capabilities.

- [ ] Research the first supported game's limiter, V-Sync/present pacing, simulation timestep, physics and audio/input coupling using a legally obtained local test build.
- [ ] Design an exact-build capability registry keyed by title/media IDs, executable hash, verified TU and kernel; distinguish each supported feature and unsupported reason.
- [ ] Define reversible changes with expected-original-state validation, conflict detection and ownership. Reject unrecognized builds or mismatches; do not use universal hardcoded addresses or emulator offsets as console evidence.
- [ ] Establish a safe application/rollback point with verified title lifecycle and synchronization; restore only state owned by the plugin. Do not rewrite game executable files on disk.
- [ ] Compare original limiter and each verified alternative in a reproducible scene; measure FPS, median/p95/p99 frame times, game speed, physics, audio, input and loading behavior.
- [ ] Expose only validated choices in Performance/Quality profiles; leave Original as the safe baseline and keep unverified requests unsupported.
- [ ] Verify disable, transition, restart and competing-plugin behavior; reject any mode that causes simulation or save/load regressions.

Acceptance: a reversible supported-title mode produces a measured improvement in delivered game frames or pacing without gameplay regressions. Removing a cap alone is not a performance gain or a 60 FPS guarantee.

### P2 — Game internal resolution control

Dependencies: verified game rendering stages, exact-build capability registry and frame telemetry.

- [ ] Identify scene color/depth targets, eDRAM tiling, resolves, viewport/scissor, projection/aspect, post-processing, HUD and output scaler assumptions for the selected title.
- [ ] Establish supported resolution choices and resource budgets; evaluate lower modes such as 540p/480p only where that game's pipeline can support them.
- [ ] Recreate compatible dependent resources at a verified safe transition point; update dimensions and dependent shader parameters together, with rollback on allocation or validation failure.
- [ ] Keep display output independent of internal scene resolution; preserve aspect ratio, HUD placement, readable text, depth correctness and post-processing.
- [ ] Measure actual internal dimensions, memory usage, visual quality and frame times for each mode; test dynamic resolution changes and title transitions.
- [ ] Expose only independently verified modes through the title capability registry, with Original restoring native behavior.

Acceptance: independently verified internal resolution change, correct scene and HUD, measurable tradeoff and reliable rollback; changing console output mode alone does not qualify.

### P3 — Graphics and effects improvements

Dependencies: P1 game AA and resource validation; P2 title capabilities for native-renderer changes. See [image-quality checklist](docs/IMAGE-QUALITY-CHECKLIST.md).

- [ ] Establish scene capture fixtures for distant texture detail, thin geometry, foliage, shadows, motion and HUD; preserve original settings as baseline.
- [ ] Evaluate mip chains and AF on verified material sampler paths; measure texture detail, bandwidth and frame-time cost for each supported anisotropy level.
- [ ] Research native MSAA 2x/4x with compatible color/depth targets, eDRAM allocation and resolve paths; test alpha-to-coverage only on suitable cutout materials.
- [ ] Port SMAA 1x as a separate experimental multi-pass pipeline with required lookup textures and intermediates; review license before importing external code.
- [ ] Evaluate title-specific shadow resolution/distance, motion blur and optional effects one at a time; preserve required gameplay visuals and measure each tradeoff.
- [ ] Consider temporal AA/SMAA T2x only with verified jitter, history, reprojection and rejection data; test ghosting, disocclusion, camera cuts and history reset.
- [ ] Restrict SSAA to a controlled resource-budget experiment; keep DoF optional and separate from AA with verified depth/HUD handling.
- [ ] Integrate only measured capabilities into profiles; report actual applied effects and restore original state on disable. Do not claim free graphics improvements or global native AA/AF.

Acceptance: matched still/motion captures, measured GPU/frame-time/memory cost, no unacceptable artifacts, correct recovery and an explicit per-title support matrix.

### Cross-cutting release gates

- [ ] Use a fail-closed capability model: no game rendering writes until ABI, ownership and compatibility have been verified.
- [ ] Keep configuration/storage work outside the render path; use bounded telemetry, session tokens and safe resource lifetimes.
- [ ] Add portable tests for capability checks, configuration migration, requested/applied state, telemetry aggregation, rollback and resource/session transitions; compile with Visual Studio 2010/XDK and run validate.ps1.
- [ ] Test the six-game matrix and at least two distinct engines for shared AA compatibility; record per-build results, not just title names.
- [ ] Test prolonged play, launch/exit, settings toggles, Guide use, reboot and coexistence with other plugins; document the recovery procedure and unresolved failures.
- [ ] Publish a hardware-validated Alpha only when its declared scope has console evidence. Keep release notes, compatibility matrix, hashes, known issues and measured results aligned.

The public v1.0 release is already available; its binaries and tag remain unchanged by this documentation update.

## Evidence and next steps

Run `./validate.ps1` for desktop tests, both SDK builds, separate Retail-format conversion and format inspections.
Report: `build/validation.txt`; generated executables: `Release/RGH/Demo/XenosBoost360.xex` and `Release/RGH/Resident/XenosBoost360.xex`.

1. When ready to test on the real Xbox 360, follow docs/INSTALL-DASHLAUNCH.md for the resident test package. Verify startup notification, Guide-triggered modal, global/title saves/reset, report export and logs. Compare names/temperature readings with known-good console tools.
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

## Automatic Guide host experiment (outside original 44 tasks)

- [x] Source: optional experimental XAM message-filter host, Media focus discovery, native visual lookup, press forwarding and scene-destroy observation.
- [x] Source: explicit A/B cancellation and stale-selection policy; hardware test matrix documented in docs/GUIDE-HARDWARE-TEST.md.
- [x] Build both variants at `c392f6c`; all seven desktop suites passed; experimental Retail/unencrypted DLL conversion and export-table inspection passed; IM1034/IM1040 absent. Experimental SHA-256: `117AF894E57C311CB86F95D3D8FE07A15493593336A281E9EDE49601DB2DBE66`.
- [ ] Verify filter scope/semantics, automatic registration, A/B and coexistence on console (user testing deferred).

## v1.1.1 boot regression (outside original 44 tasks)

- [x] Record owner report of severe v1.1 startup freezes; exact cause/variant unknown.
- [x] Isolate default resident from unverified hooks, native UI, SMC, title/GPU probes and continuous polling; add bounded boot logging beside installed XEX.
- [x] Compile and inspect diagnostic resident at `3beb1f3`; all eight portable suites passed; Retail/unencrypted DLL 69,632 bytes; SHA-256 `F38830CDF28B13C7F0EB30E3826DF51A319574C07FFCA99A27F4974785A2D775`. No hardware execution verified.
- [ ] Confirm console boots and capture Boot.log; restore features one at a time only after evidence.

## Menu delivery probe (outside original 44 tasks)

- [x] Owner hardware evidence: v1.1.1 attach, worker, log writes and one complete run confirmed.
- [x] Source: separate deferred one-shot native dialog test and bounded Guide polling without global XUI filter.
- [x] Build and run portable tests at `80f3bbc`: nine suites passed; Retail unencrypted DLL format verified, 69,632 bytes. No hardware UI delivery confirmed.
- [ ] Verify native dialog, A/B and compatibility on hardware.
- [ ] Actual embedded Media row remains pending verified stock HUD lifecycle integration.

## Offline UI delivery experiment

- [x] Review owner test.1 logs: mask 7, flags 0, no recorded menu dispatch; offline account reported, cause unproven.
- [x] Source: local console notification type, offline profile selection, independent controller chord, bounded polling and per-stage logs.
- [x] Build and validate at `7048ddf`: nine portable suites passed; Retail unencrypted DLL format verified, 102,400 bytes. Hardware pending.
- [ ] Confirm notification visibility, controller chord and native dialog on hardware; actual Media row pending.

## Native Media priority — owner follow-up

- [x] Analyze Boot(2).log: prior test.1, Guide transitions observed, asynchronous dialog incomplete (997/996); owner reports shortcut/notification failure.
- [x] Source: explicit GuideMain scene-created adapter, stage/HRESULT logging, attachment ordering and rollback tracking; global filter disabled unless explicitly opted in.
- [x] Compile and inspect research SDK image at `8ab31dc`: all nine portable suites passed, five native bridge exports present, no export-container warnings. Stock host not installed; no console-ready release published.
- [ ] Obtain exact user-owned HUD/skin/XAM files and inspect import/callback lifecycle; no actual stock host installed.
- [ ] Implement and validate permanent native row, controller selection and coexistence. Do not publish another supposed fix until there is an actual host implementation.
