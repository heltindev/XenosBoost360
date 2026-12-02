# Real FPS and performance: implementation checklist

## Em palavras simples

Esta lista reúne o que falta para buscar mais fluidez: medir os quadros reais, verificar a versão do jogo e testar alterações que reduzam trabalho ou removam limites quando isso funcionar corretamente.

O menu já tem preferências Original, Performance e Quality, mas **ainda não aplica mudanças de desempenho aos jogos**. Escolher Performance não aumenta FPS nesta versão. A intenção é reunir os futuros ajustes no mesmo plugin instalado uma vez pelo DashLaunch.

Não há promessa de 60 FPS em todos os jogos. Overclock é apenas uma pesquisa separada. As notas para consoles originais são informações para estudo; o plugin exige RGH/JTAG.

Veja o [plano de desenvolvimento](../ROADMAP.md) para as prioridades e o [glossário](GLOSSARIO.md) para as siglas. Abaixo ficam as tarefas técnicas e os critérios de teste.

Updated 2026-12-02. XenosBoost360 targets a real Xbox 360 with RGH/JTAG and DashLaunch.
Goal: more real rendered frames and steadier delivery, with explicit image-quality tradeoffs.
There is no frame interpolation, universal 60 FPS switch or measured FPS gain in this build.
Installation goal: one resident DashLaunch plugin across games, with global defaults and optional title overrides; see [broad compatibility](ARCHITECTURE.md#universal-installation-and-broad-game-compatibility).
Exact-build performance modules should be integrated into that same plugin. A shared image-filter path does not establish generic FPS-cap, resolution or engine-setting edits.

## Available plugin controls

- [x] Rename native menus, notifications, solution, build outputs and default storage to XenosBoost360.
- [x] Add Graphics / AA and Performance / FPS pages to the Guide-triggered native dialog.
- [x] Save Original / Performance / Quality profile requests globally or per Title ID.
- [x] Validate profile values, preserve old INI compatibility and test backup recovery/title fallback.
- [x] Log requested profile and unchanged/unsupported status; leave actual game FPS unknown.

These controls store preferences. No game patch is installed or applied.
Original keeps game behavior unchanged. Performance and Quality remain unsupported until a verified adapter exists.
Graphics/Quality controls the existing AA filter level; Performance/Profile is a separate preference.

## P0 - Measure before changing a game

- [ ] Validate resident loading, native menu, settings and title transitions on a real console.
- [ ] Choose the first exact Title ID, Media ID, executable hash, execution/base versions and kernel.
- [ ] Identify the actual Title Update rather than inferring it from raw execution-version values.
- [ ] Measure game presents/frame times through a verified hook; do not count worker polls or demo submissions as game FPS.
- [ ] Record baseline scene, internal resolution, output resolution/refresh, AA, frame-time distribution and memory.
- [ ] Establish an exact-build patch registry, expected-original-byte checks, application timing, rollback and plugin conflict handling.
- [ ] Reject unknown builds and mismatched original bytes; keep original behavior when unsupported.

Acceptance: reproducible baseline and an adapter that identifies its supported build, with no generic address writes.

## P1 - More real frames on supported RGH/JTAG games

| Planned option | Required work | Acceptance |
| --- | --- | --- |
| FPS-cap / pacing patches in memory or documented title configuration | Identify each game's limiter, V-Sync behavior and simulation timestep; match exact build/TU | Correct game speed, physics, audio and input; measured A/B frame times; reversible patch |
| Lower internal resolution, such as 720p to 540p or 480p where supported | Patch game render targets, viewport, resolves, scaling and HUD handling together | Confirm internal dimensions and image correctness; measure benefit in the same scene |
| Reduce shadows | Identify title-specific shadow quality/resolution/distance controls | No missing required geometry; measurable cost reduction |
| Reduce native AA | Identify title-specific MSAA/resolve path; distinguish native AA from plugin AA | Correct resolves/HUD and measured GPU/frame-time impact |
| Disable optional motion blur / other effects | Identify each effect in a supported title build | No broken gameplay effects; visible tradeoff and A/B results |
| Original / Performance / Quality presets | Map requests to individually verified title capabilities and actual applied state | Report unsupported options honestly; restore originals on disable/transition |

- [ ] Implement and validate FPS-cap/frame-pacing patches for the first supported title.
- [ ] Implement and validate lower internal resolution for that exact build.
- [ ] Implement supported shadow, native-AA and motion-blur controls individually.
- [ ] Keep higher-cost visual filters optional when prioritizing FPS; measure their cost separately.
- [ ] Report actual applied options separately from requested settings in the menu and logs.
- [ ] Run prolonged sessions, transitions, save/load and audio/physics/input regression checks.

Unlocking a limiter does not create CPU/GPU headroom or guarantee 60 FPS.
Some games couple simulation to frame rate; some unlocked modes worsen pacing.
Do not assume every 30 FPS game has a single instruction that can safely be changed.
Emulator patch addresses and behavior are research material, not console compatibility evidence.
The planned plugin path uses validated runtime patches; no default.xex or Title Update file is currently rewritten.

## Separate overclock feasibility research

- [ ] Research CPU/GPU/memory clock modification feasibility per motherboard using primary hardware evidence.
- [ ] Document clock domains, electrical/thermal requirements, recovery and measured stability before proposing any implementation.

Overclock is research only, not a working plugin option or an assumed simple SMC setting.
This build changes no clocks, voltages, cooling configuration, SMC or NAND.

## Stock/locked Xbox 360: information only

The DashLaunch plugin cannot run on a stock/locked console.

- [ ] Document per-title output-mode experiments (480p/720p) only with reproducible evidence. Changing output resolution is not equivalent to changing internal render resolution.
- [ ] Document game installation on supported HDD/USB storage as a possible loading/streaming improvement; measure against DVD in the same title/scene. It does not remove a game's FPS cap or guarantee elimination of stutter.

These are user-facing research notes, not plugin features or universal FPS fixes.

## Primary references reviewed

- [XPatch360](https://github.com/bobber360/XPatch360): its author documents console-specific patch behavior and exact-title/TU differences, including patches removed after problems. This is external evidence, not XenosBoost360 hardware validation.
- [XenonFPS](https://github.com/pookatv/XenonFPS): kernel-specific presentation-hook and diagnostics reference; review ABI, signatures, lifecycle and licensing before any reuse.
- [Xenia Canary game patches](https://github.com/xenia-canary/game-patches): explicitly targets an emulator; use only as a starting point for independent console research.

No external patch code, binaries or compatibility claims have been imported.
This expanded backlog is tracked separately from the original 44-task AA foundation checklist.
