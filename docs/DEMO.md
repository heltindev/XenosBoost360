# Standalone GPU experiment

This is a title XEX, not a DLL plugin. Never configure it in DashLaunch.
The Xbox SDK 21256 compiler built the vertex shader, pixel shader and PowerPC C++ code, and its XEX dumper recognized the result as a title module. No hardware test has been performed. The SDK output is encrypted; retail compatibility is not established.

## Build
From PowerShell, with the Xbox 360 SDK installed and XEDK defined:
`./build_demo.ps1`
Output: `Release/XenosAA.xex`. The SDK is not included. Generated shaders and executables remain local.

## Offline console test
Copy the XEX to a writable HDD folder using your normal homebrew file manager. Launch it as a standalone application, not as a boot plugin.
- A: toggle the experimental FXAA-style filter on the synthetic scene.
- B: exit the demo.
- Y: open a native XShowMessageBoxUI settings dialog with Enable, Disable and Cancel. This is not an Xbox Guide menu entry.
- X: opt in to an experimental native notification call; OFF by default. Test separately after the basic rendering test. This calls a community-documented undocumented export (xam ordinal 656); hardware ABI and delivery are not verified. No notification permission patches.
- Compare the diagonal wires and fence in both states.

The demo requests a 1280x720 backbuffer and uses Direct3D on the Xenos GPU. The scene is rendered unfiltered; when AA is requested, a Direct3D Resolve copies it to a texture and a second GPU pass samples that texture using a directional luminance-edge filter. This is not an official FXAA 3.11 port. The GPU pipeline is compile-tested only. The frame count is submitted frames, not verified displayed frames; the GPU cost is unavailable. The diagnostic status reflects submitted filter state only in this demo, not proof of visible output. The title ID is unknown (zero) in the demo, not a detected game. A separate experimental title probe exists but is not integrated into a resident worker.

Logs are written beside the launched XEX (game: mount), if writable: XenosAA.log, XenosAA.previous.log, XenosAA_demo.txt. The latter contains initialization, toggles and periodic memory and frame counter output; it appends without rotation, unlike the structured logs. Copy logs manually after testing. A freeze may interrupt writes. The demo cannot capture other games or actual GPU timings, temperatures, title updates or crash dumps.

## Build verification
XDK compiler and linker succeeded, shader compiler succeeded, XEX dumper confirmed a title module. Local output size 331776 bytes. No release or binary published.

References: https://github.com/ClementDreptin/ModdingResources/blob/main/GettingStarted/getting-started.md (native notification ABI), https://github.com/xeghosted/xex-wine-build (XDK linker output).
