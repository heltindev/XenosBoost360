# Visual Studio 2010 development

## Em palavras simples

Este guia é para abrir e compilar o código no Visual Studio 2010. É necessário ter o kit de desenvolvimento do Xbox 360 obtido legalmente; ele não acompanha o projeto.

A solução contém **Plugin**, para o DashLaunch, e **Demo**, para a demonstração separada. Gerar os arquivos sem erros não confirma que eles funcionam no console. Se você já tem o pacote pronto, siga a [instalação](INSTALL-DASHLAUNCH.md).

Os passos e nomes técnicos da ferramenta estão preservados abaixo. Veja também [como compilar](BUILD.md) e o [glossário](GLOSSARIO.md).

Open **XenosBoost360.sln** at the repository root.
The solution contains real Xbox 360 C++ projects with native MSBuild/XDK tool integration.
No source files are copied into a separate project tree: projects reference the same src/ files as the command-line scripts.

## Prerequisites

- Windows with Visual Studio 2010 C++ tools (SP1 recommended).
- A legally obtained Xbox 360 SDK with its Visual Studio 2010 / Xbox 360 platform integration (locally checked with XDK 21256).
- XEDK environment variable pointing to that SDK's root. Restart Visual Studio after changing it.
- XexTool separately installed only if Retail-format conversion is needed.

The solution does not include the SDK, its installers, headers, libraries, private keys or third-party binaries.
It uses the Xbox 360 platform toolset registered by the installed XDK; do not retarget it to Win32, x64 or a modern desktop toolset.
If Xbox 360 is missing from the configuration manager, install the XDK's VS2010 integration.

## Build in the IDE

1. Open XenosBoost360.sln.
2. Select **Release | Xbox 360**.
3. Select **Build > Build Solution**, or **Rebuild Solution** for a full compile.
4. Read the Build output pane for errors.

| Project | Type | SDK output | Main source |
| --- | --- | --- | --- |
| XenosBoost360.Plugin | Resident system DLL for DashLaunch | Release/Resident/XenosBoost360.xex | src/resident.cpp |
| XenosBoost360.Demo | Separate standalone title | Release/XenosBoost360.xex | src/demo.cpp |

The plugin is listed first in the solution.
Use Build for the resident DLL; F5 is not the workflow for launching a DashLaunch plugin.
Automatic SDK deployment is disabled in both projects.

The demo automatically compiles its vertex/pixel shaders and texture filter into build/*.h before compiling C++.
Generated headers are not committed and are recreated from a clean checkout.
Each project has its own build/vs2010 intermediate directory.

Only Release is supplied because it matches the existing validated build settings.
No unsupported Debug/profile configuration is presented as working.

## MSBuild without the IDE

From a VS2010 developer command prompt:

```bat
msbuild XenosBoost360.sln /t:Rebuild /p:Configuration=Release /p:Platform="Xbox 360"
```

Run this from the repository root. The projects also resolve paths correctly when built directly from another working directory.
MSBuild 4.0 comes with the .NET Framework used by VS2010.

## Retail-format test copies

The IDE generates original SDK images. It does not install the plugin or modify a console.
After building both projects, run from the repository root:

```powershell
./build_rgh.ps1 -SkipBuild -XexTool C:/path/to/XexTool.exe
```

This consumes the same Release outputs as the command-line builds, creates separate Release/RGH copies and the DashLaunch test ZIP.
The original SDK XEXs remain separate from those copies.
See [installation](INSTALL-DASHLAUNCH.md) before manually registering the resident DLL on a console.
A successful build is not a hardware test.

## Customizing the plugin image base

XenosBoost360.Plugin exposes XenosBoost360ImageBase (default 0x91C00000).
Edit it in the project or pass /p:XenosBoost360ImageBase=0x... to MSBuild.
The address must be checked against other console plugins; this is not automatic relocation validation.
The command-line script has an equivalent -ImageBase parameter.

## Files in vs2010/

- XenosBoost360.Plugin.vcxproj and XenosBoost360.Demo.vcxproj: native Xbox 360 projects.
- Matching .filters files: source, shared headers, shaders, configuration and documentation groups.
- XenosBoost360.Common.props: shared compiler options and relative repository paths.
- XenosBoost360.Build.targets: SDK checks, shader generation and output guidance.

The solution also exposes documentation, tests and build scripts as Solution Items.
Run ./test.ps1 separately for the four portable desktop suites; they do not emulate Xbox hardware.
See [contribution notes](../CONTRIBUTING.md) for where to continue development.
