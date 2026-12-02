# XenosAA

Experimental anti-aliasing research for real Xbox 360 RGH/JTAG hardware.

## Goals
- GPU-based post-processing to reduce jagged edges, starting with FXAA.
- Native Xbox Guide settings accessible from the controller's center button.
- Native Xbox 360 notifications when the filter actually changes state.
- Per-title compatibility, conservative defaults and performance measurements.
- Automatic title diagnostics, including unsupported games; see [diagnostics](docs/DIAGNOSTICS.md).

## Status
A standalone GPU demo now compiles to XenosAA.xex with XDK 21256. Real hardware operation is unverified. No global GPU injection or Guide integration exists. Do not load the demo as a DashLaunch plugin.

See [architecture](docs/ARCHITECTURE.md) and [roadmap](ROADMAP.md).

## Development
Visual Studio 2010 and a legally obtained Xbox 360 SDK are required for the future console target. SDK files are not distributed here. The portable settings tests can run with a desktop C++ compiler: `cl /EHsc tests/settings_test.cpp` then `settings_test.exe`.

All source code, documentation and UI strings use English.

## License
See LICENSE. Third-party dependencies retain their own licenses.

## Standalone demo

See [build and console test instructions](docs/DEMO.md). The demo renders a synthetic scene and a directional FXAA-style filter, not official FXAA 3.11. It does not alter other games.

## Resident diagnostics experiment

A separate system DLL candidate now compiles at `Release/Resident/XenosAA.xex`. It is not retail-converted or validated on hardware, and it does not modify game graphics. See [resident status](docs/RESIDENT.md). The standalone demo now compiles a resolved-frame texture filter and a native settings dialog; this is not Guide integration.
