param([string]$ImageBase='0x91C00000',[switch]$ExperimentalGuideBridge,[switch]$MenuProbe)
$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
if(!$env:XEDK){throw 'Xbox 360 SDK not found'}
$bin=Join-Path $env:XEDK 'bin\win32'
$inc=Join-Path $env:XEDK 'include\xbox'
$lib=Join-Path $env:XEDK 'lib\xbox'
New-Item -ItemType Directory -Force build,Release/Resident | Out-Null
$flags=@()
$config='config/resident.xml'
$source='src/resident_boot.cpp'
$output='Release/Resident/XenosBoost360.xex'
if($ExperimentalGuideBridge -and $MenuProbe){throw 'Choose only one experimental target'}
if($MenuProbe){
    $flags+= '/DXENOSBOOST360_MENU_PROBE'
    New-Item -ItemType Directory -Force Release/MenuProbe | Out-Null
    $output='Release/MenuProbe/XenosBoost360.xex'
    Write-Warning 'Offline notification and controller menu probe; real Guide row is not implemented.'
}
if($ExperimentalGuideBridge){
    $flags+= '/DXENOSBOOST360_EXPERIMENTAL_GUIDE_BRIDGE'
    $config='config/resident-guide.xml'
    $source='src/resident.cpp'
    New-Item -ItemType Directory -Force Release/ExperimentalGuide | Out-Null
    $output='Release/ExperimentalGuide/XenosBoost360.xex'
    Write-Warning 'Research-only Guide bridge: stock HUD host integration and real controller behavior are unverified.'
}
& "$bin\cl.exe" /nologo /c /O2 /MT /GS- /D_XBOX /D_XBOX_VER=200 @flags "/I$inc" /Fobuild/resident.obj $source
if($LASTEXITCODE){throw 'Resident compilation failed'}
$linkOutput=& "$bin\link.exe" /nologo /DLL /ENTRY:_DllMainCRTStartup /MACHINE:PPCBE /SUBSYSTEM:XBOX /ALIGN:128,4096 "/BASE:$ImageBase" "/XEXCONFIG:$config" "/OUT:$output" "/LIBPATH:$lib" build/resident.obj xapilib.lib xboxkrnl.lib libcMT.lib
$linkCode=$LASTEXITCODE
$linkOutput | Write-Output
if($linkCode -or ($linkOutput -join "`n") -match 'IM1034|IM1040'){throw 'Resident linking or export container validation failed'}
$inspection=& "$bin\imagexex.exe" /DUMP $output
if($LASTEXITCODE){throw 'XEX inspection failed'}
$inspection | Set-Content -Encoding UTF8 build/resident-sdk-inspection.txt
Write-Output "SDK resident build and inspection passed."
Get-Item $output | Select-Object FullName,Length
