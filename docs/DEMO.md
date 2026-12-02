# Standalone GPU experiment

This is a title XEX, not a DLL plugin. Never configure it in DashLaunch.
XDK compilation and Retail/unencrypted format inspections passed locally.
No hardware test has been performed.

## Build

`./build_demo.ps1` builds the original SDK output at `Release/XenosBoost360.xex`.
`./build_rgh.ps1` builds both targets and creates a separate candidate at `Release/RGH/Demo/XenosBoost360.xex`.
See [build tools](BUILD.md). Copy the complete Demo directory to an existing writable console folder, then launch its XEX manually.

## Controls

| Button | Action |
| --- | --- |
| A | Request demo AA Off/On |
| D-pad Left/Right | Cycle Low/Medium/High |
| Y | Native demo settings dialog with Enable/Disable/Cancel and current quality |
| X | Toggle experimental native notifications; Off by default |
| Back | Restore defaults and save |
| Start | Run the 32-second Off/Low/Medium/High benchmark |
| B | Exit, or cancel an active benchmark and exit |

Changed settings save automatically beside the XEX. See [configuration and recovery](CONFIGURATION.md).
During the benchmark, user settings remain saved and are restored afterward; only B is active.
Native notifications use the optional community-documented xam ordinal 656. ABI and delivery still require a separate console test.
The dialog is not a Guide entry.

## Rendering and confirmation

The scene is rendered unfiltered. Requested AA copies the target through Resolve into a texture, then draws a second GPU pass.
Low uses stricter contrast thresholds and two directional samples; Medium/High use a wider span and four directional samples.
All qualities use the same original directional AA implementation, not NVIDIA FXAA 3.11.
Shader constants and texture allocation follow the demo target size, capped at 1280x720 to avoid an unverified full-HD eDRAM tiling path.
The log distinguishes render-target size from output size.

Nonblocking GPU event queries confirm that the submitted command sequence completed before reporting demo AA Active.
They do not prove visible image quality, displayed frame counts or hardware compatibility.
A resource/query failure bypasses the filter. A completion timeout is not a complete GPU hang recovery mechanism.
The demo owns its Direct3D device; restoring another game's GPU state is not implemented.

## Logs and benchmark

Logs beside the launched XEX:
- XenosBoost360.log and XenosBoost360.previous.log: structured events, 1 MiB rotation.
- XenosBoost360_demo.txt and XenosBoost360_demo.previous.txt: details, settings, benchmark and errors, 1 MiB rotation.

Start runs Off, Low, Medium and High for eight seconds each: two seconds warmup plus six seconds measurement.
Each BENCHMARK line records submitted frames, window duration and submitted frames/s.
These numbers include frame-loop and presentation work; they are not actual game FPS or isolated GPU timings.
A filter failure invalidates the benchmark. Incomplete/cancelled runs must not be used as a full comparison.

Compare wires and fences with A, test every quality, relaunch to check saved settings, open/close the native dialog, run a full benchmark, and collect logs.
The demo cannot filter games, read game FPS/temperatures or capture crash dumps.
