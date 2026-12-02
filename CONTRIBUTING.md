# Continuing XenosBoost360 development

## Antes de começar

Este guia é para quem quer ajudar a programar ou melhorar a documentação. Para conhecer o projeto sem entrar no código, comece pelo [README](README.md) e pelo [plano de desenvolvimento](ROADMAP.md).

Ao contribuir, explique o que mudou em linguagem clara e indique se algo só foi escrito/compilado no PC ou se realmente foi testado no Xbox. Não marque uma melhoria como pronta apenas porque existe uma opção no menu. Os guias de uso ficam em português; nomes do programa e código continuam em inglês.

Os arquivos, requisitos e verificações de desenvolvimento estão abaixo.

XenosBoost360 targets a **real Xbox 360 RGH/JTAG console with DashLaunch**, currently kernel 2.0.17559.0.
Start by opening **XenosBoost360.sln in Visual Studio 2010**, selecting **Release | Xbox 360** and building the solution.
See [IDE setup and output paths](docs/VISUAL-STUDIO-2010.md).

## Code map

| Area | Files | Current scope |
| --- | --- | --- |
| Resident plugin | src/resident.cpp, config/resident.xml | DashLaunch auto-start, title diagnostics, native UI dispatch |
| State and UI policy | src/settings.h, src/plugin_policy.h | Requested versus confirmed AA state, Guide debounce, toast selection |
| Configuration | src/configuration.h, config/XenosBoost360.plugin.ini | Global/per-title snapshots, validation and recovery |
| Diagnostics | src/diagnostics.h | Structured session/state logs and bounded rotation |
| Standalone graphics | src/demo.cpp, src/demo.hlsl, src/fxaa_texture.hlsl, src/quality.h | Synthetic-scene GPU demo, quality profiles and submission benchmark |
| Desktop checks | tests/, test.ps1 | Portable logic only |
| Build integration | vs2010/, build_*.ps1, validate.ps1 | Native VS2010 projects and equivalent command-line builds |

## Current engineering work

Game AA and an embedded Guide XUI entry are **not implemented**.
The resident's native message box is triggered by Guide opening; it is not a row inside the Guide.
The resident reports Unsupported for enabled AA requests until an actual renderer confirms applied work.
Do not turn a request, successful build or notification into a false "AA active" result.

Next work is a verified framebuffer adapter with GPU state preservation, starting with one title and testing reuse across distinct engines. Real hardware measurements, resident lifecycle validation and embedded Guide integration are still required.
See [CHECKLIST.md](CHECKLIST.md), [architecture](docs/ARCHITECTURE.md) and [research references](docs/RESEARCH.md).

## Validating a change

- Build affected native projects in Release | Xbox 360. A clean demo build must regenerate shader headers.
- Run ./test.ps1 when modifying shared settings, configuration, diagnostics or UI policy.
- Use ./build_rgh.ps1 -SkipBuild after an IDE build for separate Retail-format candidates.
- Record real console/kernel/title details and logs when a feature is tested on hardware.
- Keep compiled-only work distinct from verified console behavior in the checklist and documentation.

Keep source and UI strings in English. Write user guides in clear Brazilian Portuguese. Advanced development sections may remain in English with a short Portuguese introduction.
Use relative project paths and retain compatibility with the VS2010/XDK C++ compiler.
Do not add SDK files, generated shaders/XEXs, machine-specific .user files, credentials or third-party tool binaries.
Only add tests that check relevant behavior; console claims require console evidence.

No automatic console deployment, game modification or launch.ini replacement is performed by the build.
