# Xbox Guide integration

## Universal installation and broad game compatibility

Product goal: one resident DashLaunch plugin, installed once, that remains available as the player switches between games.
Target different game genres and engines. Initial known-title tests establish a working path; they are not the final scope of the product.

| Layer | Intended scope | Current state |
| --- | --- | --- |
| Resident lifecycle, UI and settings | Shared across title launches on the supported console/kernel; global defaults with optional title overrides | Implemented candidate; console testing pending |
| Final-image AA/filter | Reusable processing across games with validated framebuffer resources and presentation behavior | Demo only; shared game adapter pending |
| Game FPS/frame-time measurement | Shared presentation observer where verified; distinguish presents from unique displayed/rendered frames | Pending; no current game FPS measurement |
| FPS-cap, internal resolution, native MSAA/AF and material/effect changes | Verified optional modules matched to exact game builds inside the same installed plugin | Pending; no patches applied |

Broad support must be earned through capability checks and hardware evidence. Do not use an unverified game's resources simply because the resident DLL loaded.
A future shared filter may accept a resource/presentation path validated across multiple titles without a hardcoded title whitelist for every case.
It must still verify kernel/hook ABI, buffer format/layout, dimensions, lifetime, GPU command context, synchronization and state restoration; a VdSwap notification alone is not a filter integration.
Unknown or failing paths keep the original picture and report unsupported. Exact-build game patches remain independently gated even when the shared filter works.

- [ ] Validate the resident lifecycle through multiple game launches with one DashLaunch slot.
- [ ] Implement and verify a shared presentation/framebuffer adapter, starting with one reproducible title and then a second distinct engine.
- [ ] Separate generic capability detection from exact-title patch selection and track their status independently.
- [x] Reuse global preferences and add native global/title editing and complete-profile reset controls; hardware validation pending.
- [ ] Test 2D, 3D, XBLA, disc/digital releases, varied engines, resolutions and title transitions; record exact tested builds and rendering paths.
- [ ] Validate homebrew, emulators and original Xbox backward compatibility separately; do not imply support from ordinary Xbox 360 tests.
- [ ] Measure cost and coexistence with other plugins and preserve bypass/recovery on incompatible paths.

Acceptance: the same installed plugin and shared filter work in multiple distinct engines with documented limits, correct images and measured cost.
This does not establish universal FPS improvement or compatibility with every game.

## User experience (proposed)

Press the Xbox Guide button, navigate to Settings, then select XenosBoost360.
The original Guide must remain functional; do not replace the entire Guide.

- Anti-Aliasing: Off / On
- Quality: Low / Medium / High
- Show Notifications: On / Off
- Status: Disabled / Pending / Active / Unsupported
- Editing scope: Global defaults / This title
- Reset this title to global defaults
- Diagnostics: native title name, output size, RAM and valid temperatures
- Export combined Report.txt
- Restore Defaults
- Back (B); Select (A)

The toggle expresses a request, not proof of rendering. The renderer confirms
that a compatible frame was processed before showing Active.
All interface strings are English.

## Native notifications

Use the console's native notification system, not a custom imitation.
Candidate API: XNotifyQueueUI, xam.xex ordinal 656 (community documented;
verify ABI and thread restrictions for the actual kernel before calling).
Queue only on state transitions; never call from DllMain or the GPU hook.
Do not modify system notification permissions or patch fixed kernel addresses.
If no supported UI context exists, log the event and skip the toast.

Examples:
- XenosBoost360: Anti-aliasing enabled
- XenosBoost360: Anti-aliasing disabled
- XenosBoost360: Unsupported game

## Rendering and safety

Guide UI -> requested settings -> render adapter -> confirmed state ->
UI-thread notification dispatch. The portable settings core is single-owner;
a future adapter must synchronize requests between threads.
Validate the exact kernel/hook and demonstrated resource/presentation capabilities before
enabling shared processing; verify the exact title build for game-specific edits.
Preserve GPU state, bypass unknown rendering paths, and detach
cleanly on title transitions. No NAND writes. No automatic installation.
Settings should persist on HDD with an atomic write; default Off.
Initial tests are offline on homebrew, then explicitly supported games.

## References (research only)

- https://github.com/FreshLabs-Interactive/XNotify-Tweaks
- https://github.com/ClementDreptin/ModdingResources/blob/main/GettingStarted/getting-started.md
- https://github.com/SGCSam/XUIHelper
- https://github.com/pookatv/XenonFPS

These are references, not bundled dependencies or evidence that XenosBoost360 works.

## Implemented UI/session boundaries

The system worker owns configuration, logs, report exports and sensor queries. UI title threads receive immutable job snapshots and return actions. Every job carries a polling-observed title-session token; changed titles, exits and same-ID relaunches invalidate old actions. Polling can still miss transitions shorter than its interval.

Global edits target the global INI. Per-title edits save complete snapshots. Reset removes only the selected title profile and its `.tmp`, `.bak` and `.bak.tmp` siblings. Native UI delivery and transitions still require console tests.
