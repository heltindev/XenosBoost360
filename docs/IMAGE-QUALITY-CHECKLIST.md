# Image quality and distant detail: implementation checklist

## Em palavras simples

Esta é a lista detalhada de pesquisas para deixar bordas e cenários distantes mais limpos. Forza Horizon é a principal referência visual; isso não significa que o plugin já reproduza o resultado desse jogo.

Primeiro precisamos aplicar o filtro atual à imagem de um jogo e medir o resultado. Depois podemos estudar outras técnicas para texturas, vegetação e detalhes em movimento. Algumas analisam a imagem pronta; outras precisam mudar a forma como cada jogo desenha a cena.

**Os novos efeitos desta lista ainda não estão implementados no plugin.** Uma imagem mais suave também pode ficar borrada ou custar FPS, por isso cada opção precisa ser comparada no console.

Para uma visão curta, leia o [plano de desenvolvimento](../ROADMAP.md). As seções abaixo mantêm os requisitos e as fontes para quem pesquisa ou programa. Use o [glossário](GLOSSARIO.md) para as siglas.

Updated 2026-12-02. Target: real Xbox 360 RGH/JTAG with DashLaunch.
This is an additional research/development backlog, separate from the original 44-task checklist.
None of the new AF, SMAA, temporal, coverage, supersampling or depth-of-field features below is implemented in the resident plugin.
Do not add these research items to the existing completion percentage or treat a compiled demo as game support.

## What is missing now

The resident DLL has startup, native UI requests, settings and diagnostics, but **no game render adapter**.
The directional FXAA-style filter only processes the standalone demo.
The essential missing work is obtaining the right game resources at the right time, processing them and restoring GPU state.
The user's priority is a shared filter path across games and engines, using one DashLaunch installation and global defaults.
Use the first verified title as a development fixture, then prove the same adapter in distinct engines; the reference list is not the final supported-title whitelist.
See [broad-compatibility tasks](ARCHITECTURE.md#universal-installation-and-broad-game-compatibility). Resource-specific/native-renderer techniques still need separate validated integration.

## Where each technique has to run

| Technique | Main target | Required integration | Proposed priority |
| --- | --- | --- | --- |
| Existing FXAA-style filter | Visible edges in the rendered scene | Verified color-buffer access and a post-process GPU pass | First game renderer |
| Native MSAA 2x/4x plus selective post-processing | Geometry coverage and suitable cutout materials | Title-specific multisampled color/depth targets, correct resolves and compatible shader passes | Measured research after the first game renderer |
| Mipmaps + anisotropic filtering | Minified/oblique texture detail: road, floor, wall | Original texture mip chains and relevant material sampler states before drawing | First title-specific texture experiment |
| SMAA 1x | Better spatial edge reconstruction with configurable detail preservation | Color buffer, intermediate resources, lookup textures and multiple GPU passes | After the basic game filter works |
| Temporal AA / SMAA T2x | Temporal shimmer and subpixel detail | Jittered rendering, history, valid reprojection data and history rejection | Advanced title-specific research |
| Alpha-to-coverage | Alpha-tested foliage/fences/hair | Multisampled target plus suitable alpha output/material draw states | Conditional on a compatible title render path |
| Transparency supersampling | Alpha-tested cutouts | Extra shading/sampling work on identified materials and correct resolve | Experimental; not a generic TrAA driver toggle |
| SSAA/downsampling | Geometry/shading aliasing more broadly | Higher internal render resolution or additional scene samples and final resolve | Restricted experiment |
| Depth of field | Artistic focus/blur | Verified depth, focus model and HUD separation | Optional visual effect, not AA |

These are engineering priorities, not measured performance rankings.

## Visual targets supplied by the user

**Forza Horizon (2012, Xbox 360) is the user's preferred visual reference**, especially the clean distant scenery compared with GTA V.
This records a visual preference, not a measured ranking or a promise to reproduce another game's renderer.

| Reference game | What to inspect | Research task |
| --- | --- | --- |
| Forza Horizon (2012) | Car silhouettes, fences, foliage, road detail and distant mountains while driving | Study the documented combination of MSAA, selective post-processing and coverage; evaluate whether a supported title can use a similar combination |
| Halo: Reach | Distant structures and stability during camera motion | Study the documented temporal approach and inspect ghosting/detail loss; do not equate it with simply blending two arbitrary frames |
| Crysis 3 | Fine vegetation, fences and geometric edges | Verify the Xbox 360 build's exact AA path before using SMAA/Edge AA as a historical attribution |
| Red Dead Redemption; Gears of War 3 | Foliage, cutout fences and thin distant detail | Determine material type and actual AA/coverage behavior; alpha-to-coverage use remains unverified here |
| Forza Motorsport 4 | Asphalt, silhouettes and horizon, separately for races/replays/time trials | Verify MSAA per mode, AF and any DoF; do not assume fixed 4x MSAA across the game |
| Halo 4; Gears of War: Judgment | User-supplied examples of a clean image | Capture reference scenes and verify platform-specific AA before assigning an algorithm or equating them with Forza Horizon |
| Grand Theft Auto V | User-reported shimmer in wires, fences, buildings and foliage | Use as a practical comparison target; investigate geometry, texture, shader and temporal aliasing separately |

- [ ] Record exact Xbox 360 game build/TU, gameplay mode, scene, camera route, output mode and capture/scaling settings for each reference.
- [ ] Capture still frames and camera-motion sequences at native capture resolution with minimal compression; keep TV sharpening/scaling documented.
- [ ] Use gameplay captures for the main target; evaluate replay/photo modes separately.
- [ ] Compare each supported game's plugin Off/On in the same scene; a cross-game comparison cannot isolate the effect of one AA method.
- [ ] Score edge stability, foliage flicker, road texture detail, ghosting, blur and HUD readability alongside frame times and memory cost.

Acceptance: a reproducible visual reference set and per-title A/B evidence, with unsupported technique attributions still labelled as research.

## P0 - Working game render adapter

- [ ] Validate the current resident DLL on a real console: loading, notification, Guide-triggered modal, storage and title transitions.
- [ ] Choose one exact Title ID, Media ID/title build and kernel as the first supported target.
- [ ] Capture a reproducible baseline: internal resolution, existing AA, output mode, scene, frame pacing and memory use.
- [ ] Identify a verified presentation/render interception point. A VdSwap hook alone is not a complete processing pipeline.
- [ ] Validate hook ABI, instruction signatures and coexistence with other plugins.
- [ ] Identify color-buffer address, format, pitch/tiling, ownership and resource lifetime.
- [ ] Place GPU work in the correct command stream with the required synchronization and resolves.
- [ ] Prefer an insertion point before HUD/text composition where available; otherwise evaluate readable UI and text explicitly.
- [ ] Preserve and restore all touched GPU resources and state, and release resources on title/resolution changes.
- [ ] Bypass unsupported combinations and recover from ordinary failures without touching NAND or game files.

Acceptance: the exact supported title renders correctly with the plugin enabled and bypassed; logs identify the adapter and all observed failures.

## P1 - Apply and evaluate the existing filter

- [ ] Connect the existing texture filter to the verified game adapter.
- [ ] Connect requested settings to renderer-confirmed state; show Active only after actual processed game work is confirmed.
- [ ] Implement per-title enable/disable and Low/Medium/High parameters in the renderer.
- [ ] Test existing in-game AA together with XenosBoost360; avoid excessive blur or redundant work.
- [ ] Capture matched Off/On moving sequences containing wires, fences, foliage and oblique roads.
- [ ] Measure actual game frame pacing, GPU work where available, memory, input latency and image quality.

Acceptance: visible improvement in a named scene without an unacceptable measured regression. Demo submission rate is not game FPS.

## P1 - Mipmapping and anisotropic filtering

- [ ] Inspect whether the target materials have valid mip chains and how the title selects LOD/filter states.
- [ ] Identify relevant texture samplers; distinguish material textures from shadow/depth/look-up/post-process samplers.
- [ ] Implement a title-specific sampler adapter with Off/original, 2x, 4x, 8x and 16x requests where supported.
- [ ] Change both the filtering mode and anisotropy limit as appropriate; setting only a maximum value does not necessarily enable AF.
- [ ] Respect shader-specific fetch behavior and settings rewritten by the game.
- [ ] Restore original sampler states and compare road/wall detail in camera motion.
- [ ] Measure each setting independently. Do not promise that AF 16x is effectively free.

Acceptance: the intended material really uses the requested filtering, texture minification improves, unrelated textures remain correct and the cost is recorded.
Mipmapping addresses minification; AF improves oblique texture sampling. Neither reconstructs a missing thin geometry feature or universally fixes specular/shader shimmer.
Increasing AF on the final screen-sized texture is not equivalent to enabling AF on the game's road and foliage materials.
No evidence was established here that most .xex mods can enable universal AF by editing one value.

## P2 - SMAA 1x

- [ ] Select and pin the official SMAA implementation, preserving its license when importing it.
- [ ] Port/compile its shader path with the Xbox 360 XDK compiler.
- [ ] Supply correctly formatted area/search lookup textures and intermediate surfaces/textures.
- [ ] Implement edge detection, blending-weight calculation and neighborhood blending.
- [ ] Validate intermediate outputs, sampler states, color-space handling and every resolve.
- [ ] Establish memory/bandwidth budgets and evaluate render-target reuse on Xenos.
- [ ] Compare the current filter and SMAA on the same console scenes, including UI and temporal shimmer.

Acceptance: all passes run in the supported game adapter, with matched visual captures and measured cost.
SMAA 1x is spatial: it cannot guarantee preservation of a subpixel wire that was never sampled into the input frame.
Do not present SMAA T2x as merely a stronger 1x preset.

## P2/P3 - Native MSAA and selective post-processing research

- [ ] Identify the supported title's original color/depth multisample layout and compatible shader/render passes.
- [ ] Research Original/2x/4x native MSAA only where targets, depth, tiling, resolves and post-processing can be adapted together.
- [ ] Budget eDRAM use, tiling/resolve work, bandwidth and frame time before enabling a higher sample count.
- [ ] Evaluate a measured MSAA + post-process combination; select the passes that benefit instead of blindly stacking filters on the final image.
- [ ] Pair alpha-to-coverage only with the suitable multisampled cutout draws described below.
- [ ] Restore original resources/settings on disable or title transitions; bypass unsupported render paths.
- [ ] Compare this path with cheaper spatial AA and the Performance profile's reduced native-AA option in the same game.

Acceptance: confirmed native multisampling in a named game build, correct image/HUD and measured quality/cost.
This requires integration during rendering; a final-image filter cannot recreate the game's original multisample coverage.
Do not advertise global 4x MSAA, universally alias-free distant scenery or simultaneous free FPS gains.

## P3 - Temporal AA / SMAA T2x

- [ ] Determine whether the game already applies temporal AA or camera jitter.
- [ ] Obtain verified camera/projection data and implement controlled subpixel jitter at the render stage.
- [ ] Maintain correctly sized frame history, invalidating it on title changes, camera cuts, resolution changes and discontinuities.
- [ ] Obtain/decode motion/depth data or a verified equivalent reprojection scheme, including moving objects.
- [ ] Implement history rejection/weighting for disocclusion, transparency and moving foreground geometry.
- [ ] Handle HUD/text, motion blur and existing post-processing in the right order.
- [ ] Measure temporal stability, ghosting, lost detail, memory, latency and GPU cost.

Acceptance: moving captures show a benefit without unacceptable trails or shimmer.
Simply blending arbitrary consecutive screenshots is not a working T2x integration.

## P3 - Alpha-to-coverage and transparency AA

- [ ] Verify whether relevant foliage/fence draws already use MSAA and alpha-to-coverage.
- [ ] Confirm multisample layout/resolve and useful shader alpha; alpha-test discard may have removed needed coverage information.
- [ ] Apply alpha-to-coverage only to suitable cutout materials, not arbitrary blended transparencies or the whole frame.
- [ ] Inspect/preserve alpha coverage across mip levels where the material pipeline permits.
- [ ] Evaluate sample patterns, distant foliage, thin fence cutouts and compatibility with depth/shadow passes.
- [ ] Research additional alpha supersampling only with a measured shading/memory budget.

Acceptance: coverage improves for identified cutout materials and regressions are documented.
The XDK exposes alpha-to-mask support, but that does not establish that a particular game uses it.
Alpha-to-coverage relies on multisampling; it cannot be retroactively applied to a flattened final image.
A geometric telephone wire is not necessarily an alpha-cutout texture.
PC vendor-specific TrAA controls are not a universal Xbox 360 driver setting.

## P4 - Restricted SSAA/downsampling and optional DoF

- [ ] Start SSAA research in a controlled homebrew/lightweight scene.
- [ ] Budget color/depth/history resources, eDRAM tiling/resolve, shading work and bandwidth before increasing internal resolution.
- [ ] Adapt viewport, projection, post-process and HUD expectations for the supported title.
- [ ] Implement a correct downsample/resolve and compare the measured result with cheaper options.
- [ ] Treat DoF as an optional artistic effect, Off by default.
- [ ] For DoF, obtain/decode actual scene depth and implement focus/blur without corrupting the HUD or foreground.

Acceptance: all resource and frame-time budgets are measured on hardware.
SSAA is not just a screen-output setting. DoF can hide detail by blurring it, but does not repair aliasing.

## Historical games: what the evidence supports

| Example | Evidence and qualification |
| --- | --- |
| Forza Horizon (2012) | Lead rendering engineer Andy Sage describes 4x MSAA with FXAA and alpha-to-coverage in the developer interview preserved below. He also describes FXAA on non-MSAA intermediate targets. The original interview was unavailable during this review; the mirror is a preserved transcript, not a Playground publication. This supports studying a combined renderer approach, not a universal final-frame toggle. |
| Halo: Reach | Chris Tchou's developer interview describes alternate-frame projection offsets and selective temporal blending. The original Eurogamer page was unavailable during this review; a preserved interview transcript is linked below. It is not evidence of a reusable DashLaunch filter. Do not describe the beta's reported ghosting bug as an unchanged limitation of every final build. |
| Star Wars: The Force Unleashed II | Developer-authored SIGGRAPH 2011 course material identifies DLAA in this game and discusses Xbox 360/PS3 implementations. This is a documented example beyond the supplied list. |
| CryENGINE 3 / Crysis 2-era technology | Tiago Sousa's SIGGRAPH course section describes temporal jitter/history/reprojection and PS3/Xbox 360 results. The later SMAA paper also demonstrates Crysis 2 integration, but its illustrated measurements are on a PC GPU: do not relabel those as shipping Xbox 360 results. |
| Crysis 3 | The developers' FMX 2013 presentation documents the engine's AA options. A list of PC/engine modes is not sufficient to verify the exact AA variant in every Xbox 360 build. Keep that platform-specific assertion open. |
| Gears of War 2/3 + SpeedTree + ATOC | The precise supplied combination was not established from primary material reviewed here. It remains unverified; general Xenos/engine support does not prove a game's use. |
| Forza Motorsport 3/4: fixed 4x MSAA, high AF and horizon DoF | The exact supplied combination and values across modes were not established from primary material reviewed here. Record title/mode-specific evidence before claiming them. |
| Red Dead Redemption: ATOC vegetation and telegraph wires | The precise supplied attribution was not established from primary material reviewed here. Do not conflate cutout foliage coverage, geometric wires and final-image AA. |
| Halo 4; Gears of War: Judgment; GTA V comparison | Added as user-supplied visual references. Exact Xbox 360 AA variants and the claim that the visual difference is entirely MSAA versus FXAA remain to be verified; content, sampling, LOD and presentation also need investigation. |

## References

- Forza Horizon developer interview original URL (unavailable at review): https://www.eurogamer.net/articles/digitalfoundry-the-making-of-forza-horizon
- Preserved interview with Playground's developers (see Andy Sage's AA answers; not an official studio publication): https://gamrconnect.vgchartz.com/thread/143398/update-halo-truck-leads-forza-horizon-december-ign-car-pack/23/
- Official SMAA author page and paper: https://www.iryoku.com/smaa/
- SMAA implementation/integration instructions, including Xbox 360 render-target notes: https://github.com/iryoku/smaa/blob/master/SMAA.hlsl
- Developer-authored SIGGRAPH AA course (DLAA and CryENGINE sections): https://www.iryoku.com/aacourse/downloads/Filtering-Approaches-for-Real-Time-Anti-Aliasing.pdf
- Crytek presentation author's page: https://pydonzallaz.wordpress.com/2013/05/10/fmx-2013-the-art-and-technology-behind-crysis-3/
- Halo developer interview original URL (unavailable at review): https://www.eurogamer.net/articles/digitalfoundry-halo-reach-tech-interview
- Preserved developer-interview transcript, not an official Bungie publication: https://www.neogaf.com/threads/digitalfoundry-tech-interview-halo-reach.415689/
- Microsoft sampler-state explanation (general Direct3D, not a console performance benchmark): https://learn.microsoft.com/en-us/windows/win32/direct3d9/anisotropic-texture-filtering
- Microsoft alpha-to-coverage explanation (general multisampling principles): https://learn.microsoft.com/en-us/windows/win32/direct3d11/d3d10-graphics-programming-guide-blend-state

Installed XDK headers were also checked for sampler filtering/anisotropy and alpha-to-mask state declarations.
No SDK files or third-party shader code were added for this checklist.
