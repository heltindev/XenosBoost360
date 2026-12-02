# Continuing XenosBoost360 development

XenosBoost360 targets a **real Xbox 360 RGH/JTAG console with DashLaunch**, currently kernel 2.0.17559.0.
Start by opening **XenosBoost360.sln in Visual Studio 2010**, selecting **Release | Xbox 360** and building the solution.
See [IDE setup and output paths](docs/VISUAL-STUDIO-2010.md).

## Code map

| Area | Files | Current scope |
| --- | --- | --- |
| Resident plugin | src/resident.cpp, config/resident.xml | DashLaunch auto-start, title diagnostics, native UI dispatch |
| State and UI policy | src/settings.h, src/plugin_policy.h | Requested versus confirmed AA state, Guide debounce, toast selection |
| Configuration | src/configuration.h, config/XenosBoost360.plugin.ini | Global/per-title snapshots, scoped editing, reset, validation and recovery |
| Diagnostics | src/diagnostics.h | Structured session/state logs and bounded rotation |
| Standalone graphics | src/demo.cpp, src/demo.hlsl, src/fxaa_texture.hlsl, src/quality.h | Synthetic-scene GPU demo, quality profiles and submission benchmark |
| Telemetry | src/telemetry.h, src/resident.cpp | Bounded native names, read-only SMC decoder/query and presentation signature probe |
| Report export | src/diagnostic_report.h | Bounded, replace-on-success combined report |
| Desktop checks | tests/, test.ps1 | Six suites; portable logic only |
| Build integration | vs2010/, build_*.ps1, validate.ps1 | Native VS2010 projects and equivalent command-line builds |

## Current engineering work

Game AA and an embedded Guide XUI entry are **not implemented**.
The resident's native message box is triggered by Guide opening; it is not a row inside the Guide.
The resident reports Unsupported for enabled AA requests until an actual renderer confirms applied work.
Do not turn a request, successful build or notification into a false "AA active" result.

Next rendering work is a verified framebuffer adapter with GPU state preservation, starting with one exact build and proving reuse across engines. Validate the new UI/storage/telemetry code on a console before claiming hardware support.
See [CHECKLIST.md](CHECKLIST.md), [architecture](docs/ARCHITECTURE.md) and [research references](docs/RESEARCH.md).

## Validating a change

- Build affected native projects in Release | Xbox 360. A clean demo build must regenerate shader headers.
- Run ./test.ps1 when modifying shared settings, configuration, diagnostics or UI policy.
- Use ./build_rgh.ps1 -SkipBuild after an IDE build for separate Retail-format candidates.
- Record real console/kernel/title details and logs when a feature is tested on hardware.
- Keep compiled-only work distinct from verified console behavior in the checklist and documentation.

Keep all source comments, documentation, configuration comments and UI strings in English. Use a few emojis in README/user-guide headings; keep developer checklists precise. See AGENTS.md.
Use relative project paths and retain compatibility with the VS2010/XDK C++ compiler.
Do not add SDK files, generated shaders/XEXs, machine-specific .user files, credentials or third-party tool binaries.
Only add tests that check relevant behavior; console claims require console evidence.

No automatic console deployment, game modification or launch.ini replacement is performed by the build.
