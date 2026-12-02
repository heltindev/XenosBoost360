$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
if (!$env:XEDK) { throw 'Xbox 360 SDK not found' }
$bin = Join-Path $env:XEDK 'bin\win32'
$inc = Join-Path $env:XEDK 'include\xbox'
$lib = Join-Path $env:XEDK 'lib\xbox'
New-Item -ItemType Directory -Force build,Release | Out-Null
function Check { if ($LASTEXITCODE -ne 0) { throw "Tool failed: $LASTEXITCODE" } }
& "$bin\fxc.exe" /nologo /Tvs_3_0 /EVS /Fhbuild/demo_vs.h /Vndemo_vs src/demo.hlsl
Check
& "$bin\fxc.exe" /nologo /Tps_3_0 /EPS /Fhbuild/demo_ps.h /Vndemo_ps src/demo.hlsl
Check
& "$bin\fxc.exe" /nologo /Tps_3_0 /EPS /Fhbuild/fxaa_texture.h /Vnfxaa_texture src/fxaa_texture.hlsl
Check
& "$bin\cl.exe" /nologo /c /O2 /MT /D_XBOX /D_XBOX_VER=200 "/I$inc" /Fobuild/demo.obj src/demo.cpp
Check
& "$bin\link.exe" /nologo /MACHINE:PPCBE /SUBSYSTEM:XBOX /OUT:Release/XenosBoost360.xex "/LIBPATH:$lib" build/demo.obj d3d9.lib xapilib.lib xboxkrnl.lib libcMT.lib
Check
Get-Item Release/XenosBoost360.xex | Select-Object FullName,Length
