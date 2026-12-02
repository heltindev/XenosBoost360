# DashLaunch, native UI and Guide research

Research reviewed 2026-12-02. References establish implementation patterns, not evidence that XenosBoost360 works on hardware.

| Primary source | Finding used |
| --- | --- |
| https://github.com/cOzInABox/dashLaunch/blob/main/ReadMe/info_launch.ini | Resident plugin paths belong in an existing launch.ini Plugins slot; Guide boot path is a separate feature |
| https://github.com/ClementDreptin/ModdingResources/blob/main/GettingStarted/getting-started.md | System DLL build, DLL entry point, page alignment, high image base, native XNotify signature |
| https://github.com/FreshLabs-Interactive/XNotify-Tweaks/blob/main/Plugin/dllmain.cpp | System worker dispatching short title-execution threads for native notifications |
| https://github.com/FreshLabs-Interactive/XNotify-Tweaks/blob/main/Shared/XNotifyCore.h | Kernel thread flags: suspended 0x1, system 0x2, return KTHREAD 0x80, title execution 0x100; user process type 1; loader running state 5 |
| https://github.com/FreshLabs-Interactive/XNotify-Tweaks/blob/main/Shared/XNotifyCore.cpp | Private global HDD drive mapping and native toast parameters |
| https://github.com/xenia-project/xenia/blob/master/src/xenia/kernel/xam/xam_table.inc | Runtime export names/ordinals: title 463, execution 640, notifications 656, Guide origin 746, active UI 748, loader 1191 |
| https://github.com/SGCSam/XUIHelper | Guide XUI/XUR resources and version-dependent custom controls; a native message box is not equivalent to adding a Guide row |
| https://github.com/Team-Resurgent/XexTool | Separate Retail/unencrypted format conversion and inspection |

Installed XDK headers were checked for XShowMessageBoxUI, XOVERLAPPED, XNOTIFY_SYSTEM, MoveFileEx and GPU query declarations.
No SDK headers or binary assets are copied into this repository.

## Deliberate implementation choices

The notification tutorial also describes a fixed-address permission patch.
XenosBoost360 does not use that patch: UI requests are dispatched into title context instead.
It does not force global notification preferences on, replace the Guide, modify NAND or patch games.

The implementation observes Guide-origin UI and requests a native modal.
It does not claim a verified XUI lifecycle hook or an embedded Guide entry.
Those need exact HUD resources, lifecycle work and hardware validation.

Desktop tests check settings, logging and UI policy.
They do not emulate an Xbox 360, prove DashLaunch loading or verify native UI delivery.

Performance research and exact-build patch validation requirements are tracked in [PERFORMANCE-CHECKLIST.md](PERFORMANCE-CHECKLIST.md).
External console/emulator patch projects are references only; their code and support claims are not imported.

## Telemetry and presentation references

- XAM export ordinals (cached title name 694): https://github.com/xenia-project/xenia/blob/master/src/xenia/kernel/xam/xam_table.inc
- Kernel export ordinals (SMC 41, VdSwap 603): https://github.com/xenia-project/xenia/blob/master/src/xenia/kernel/xboxkrnl/xboxkrnl_table.inc
- Homebrew API declaration reference for the cached-name in/out size pointer: https://github.com/paleauraaaa/nxedk/blob/main/include/xam.h
- Read-temperature reply layout: https://github.com/wurthless-elektroniks/smc360/blob/main/docs/ipc.md
- External presentation-entry fingerprint and ABI research: https://github.com/pookatv/XenonFPS/blob/main/XenonFPS.cpp

Only independent query/decoder and read-only fingerprint code is added here. No external GPU overlay, hook/detour or shader pipeline is imported. A fingerprint match does not verify a game framebuffer adapter. Native names, sensors and exception behavior still require console evidence.
