# Local build and verification

## Em palavras simples

Compilar é transformar o código do projeto em arquivos que o Xbox 360 pode executar. Este guia é para quem vai gerar esses arquivos no computador; quem já recebeu o pacote de teste pode seguir o [guia de instalação](INSTALL-DASHLAUNCH.md).

São geradas duas versões: o **plugin**, que o DashLaunch carrega, e a **demonstração**, aberta como aplicativo separado. As pastas `Resident` e `Demo` identificam qual é qual. A compilação não instala nada automaticamente no console.

Os testes do PC verificam partes do código e os arquivos gerados. Eles não comprovam que o plugin funciona no Xbox nem que melhora gráficos ou FPS. Os requisitos, comandos e caminhos completos estão abaixo. Consulte o [glossário](GLOSSARIO.md) para as siglas.

Requirements: a legally obtained XDK (tested with 21256), XEDK environment variable, and Visual Studio 2010 VC desktop tools.
No SDK, runtime keys, generated XEX or third-party tool binaries are committed.

## Visual Studio 2010 solution

Open XenosBoost360.sln and build Release | Xbox 360.
XenosBoost360.Plugin and XenosBoost360.Demo are native Xbox 360 C++ projects, with automatic shader generation and separate intermediate directories.
They write the same original SDK output paths used below. Automatic console deployment is disabled.
See [IDE setup](VISUAL-STUDIO-2010.md) and [contribution notes](../CONTRIBUTING.md).

## Commands

```powershell
./test.ps1
./build_demo.ps1
./build_resident.ps1
./build_rgh.ps1 -XexTool C:/path/to/XexTool.exe
./validate.ps1 -XexTool C:/path/to/XexTool.exe
```

The validation command runs all four desktop suites, both SDK builds, shader compilation, and format conversion/inspection.
It writes `build/validation.txt` and per-XEX inspection text beside converted files.
Desktop tests run in build/tests so their temporary data never shares console paths.
Native API behavior and filesystem durability still need console tests.

## Retail-format conversion

Source/tool documentation: https://github.com/Team-Resurgent/XexTool
The local setup used its official Windows x64 release:
https://github.com/Team-Resurgent/XexTool/releases/tag/latest

Downloaded asset: XexTool-windows-x64.zip, release target commit ed5248120bae616b1a73a13a0f9e11e1aa57298b.
Asset SHA-256: e0c8cb74e98e3b87f147786688d9ab13dd755d1fcf5badc621bc66a4e89501e5.
The locally downloaded tool is under ignored build/tools; future installations can pass any explicit tool path.

Conversion uses `-m r -e u -c u -o destination source`.
Original SDK images are preserved. The script rejects an output unless inspection identifies Retail,
Not-Encrypted/Unencrypted and the expected Title Module or DLL Module.

A Retail-format homebrew XEX is not an executable for an unmodified retail console.
RGH/JTAG loading, kernel compatibility and resident address coexistence have not been verified.
No launch.ini, NAND, console boot configuration or game file is changed by these scripts.
The resident starts automatically when loaded by DashLaunch; no diagnostics.enable marker is required. Building does not load or install it on any console.

## Output

- Release/RGH/Demo/XenosBoost360.xex: standalone candidate; launch manually as an app.
- Release/RGH/Demo/XenosBoost360.ini: defaults, copied only when missing so rebuilds preserve settings.
- Release/RGH/Resident/XenosBoost360.xex: system DLL candidate with settings, diagnostics and native menu requests; no game renderer yet.
- Release/RGH/Resident/XenosBoost360.ini: plugin defaults; existing runtime copies are preserved when rebuilding.
- Release/RGH/Resident/XenosBoost360.example.ini: fresh example; runtime settings belong at Hdd:\XenosBoost360\XenosBoost360.ini.
- Release/XenosBoost360-DashLaunch-Xbox360-test.zip: local plugin, INI, launch snippet and console installation instructions.
- The ZIP also includes a Portuguese quick-start README and a fresh example INI. Supporting links in the packaged installation guide open the online documentation, since the full source tree is not included.

When ready to test, register the resident in an empty DashLaunch plugin slot as described in INSTALL-DASHLAUNCH.md. Hardware checks are still pending.
