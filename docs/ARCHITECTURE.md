# Xbox Guide integration

## User experience (proposed)

Press the Xbox Guide button, navigate to Settings, then select XenosBoost360.
The original Guide must remain functional; do not replace the entire Guide.

- Anti-Aliasing: Off / On
- Quality: Low / Medium / High
- Show Notifications: On / Off
- Status: Disabled / Pending / Active / Unsupported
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
Validate exact kernel, title, resource lifetime and framebuffer format before
enabling a hook. Preserve GPU state, bypass on unknown titles, and detach
cleanly on title transitions. No NAND writes. No automatic installation.
Settings should persist on HDD with an atomic write; default Off.
Initial tests are offline on homebrew, then explicitly supported games.

## References (research only)

- https://github.com/FreshLabs-Interactive/XNotify-Tweaks
- https://github.com/ClementDreptin/ModdingResources/blob/main/GettingStarted/getting-started.md
- https://github.com/SGCSam/XUIHelper
- https://github.com/pookatv/XenonFPS

These are references, not bundled dependencies or evidence that XenosBoost360 works.
