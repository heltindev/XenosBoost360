param([string]$ImageBase='0x91C00000')
$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
if(!$env:XEDK){throw 'Xbox 360 SDK not found'}
$bin=Join-Path $env:XEDK 'bin\win32'
$inc=Join-Path $env:XEDK 'include\xbox'
$lib=Join-Path $env:XEDK 'lib\xbox'
New-Item -ItemType Directory -Force build,Release/Resident | Out-Null
& "$bin\cl.exe" /nologo /c /O2 /MT /GS- /D_XBOX /D_XBOX_VER=200 "/I$inc" /Fobuild/resident.obj src/resident.cpp
if($LASTEXITCODE){throw 'Resident compilation failed'}
& "$bin\link.exe" /nologo /DLL /ENTRY:_DllMainCRTStartup /MACHINE:PPCBE /SUBSYSTEM:XBOX /ALIGN:128,4096 "/BASE:$ImageBase" /XEXCONFIG:config/resident.xml /OUT:Release/Resident/XenosBoost360.xex "/LIBPATH:$lib" build/resident.obj xapilib.lib xboxkrnl.lib libcMT.lib
if($LASTEXITCODE){throw 'Resident linking failed'}
$inspection=& "$bin\imagexex.exe" /DUMP Release/Resident/XenosBoost360.xex
if($LASTEXITCODE){throw 'XEX inspection failed'}
$inspection | Set-Content -Encoding UTF8 build/resident-sdk-inspection.txt
Write-Output "SDK resident build and inspection passed."
Get-Item Release/Resident/XenosBoost360.xex | Select-Object FullName,Length
