# XenosAA

Experimental anti-aliasing research for real Xbox 360 RGH/JTAG hardware.

## Goals
- GPU-based post-processing to reduce jagged edges, starting with FXAA.
- Native Xbox Guide settings accessible from the controller's center button.
- Native Xbox 360 notifications when the filter actually changes state.
- Per-title compatibility, conservative defaults and performance measurements.
- Automatic title diagnostics, including unsupported games; see [diagnostics](docs/DIAGNOSTICS.md).

## Status
Research, portable settings and diagnostics cores, and an experimental title probe only. No working XEX, GPU injection or Guide integration has been validated. Do not install this repository as a DashLaunch plugin yet.

See [architecture](docs/ARCHITECTURE.md) and [roadmap](ROADMAP.md).

## Development
Visual Studio 2010 and a legally obtained Xbox 360 SDK are required for the future console target. SDK files are not distributed here. The portable settings tests can run with a desktop C++ compiler: `cl /EHsc tests/settings_test.cpp` then `settings_test.exe`.

All source code, documentation and UI strings use English.

## License
See LICENSE. Third-party dependencies retain their own licenses.
