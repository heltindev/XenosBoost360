param(
    [string]$XexTool=(Join-Path $PSScriptRoot 'build\tools\xextool\XexTool-windows-x64\XexTool.exe'),
    [switch]$SkipBuild
)
$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
if(!(Test-Path -LiteralPath $XexTool)){throw 'XexTool not found. Pass -XexTool with a locally installed copy. See docs/BUILD.md.'}
$XexTool=(Resolve-Path -LiteralPath $XexTool).Path
if(!$SkipBuild) {
    & ./build_demo.ps1
    & ./build_resident.ps1
}
$targets=@(
    @{Source='Release\XenosBoost360.xex'; Destination='Release\RGH\Demo\XenosBoost360.xex'; Kind='Title Module'},
    @{Source='Release\Resident\XenosBoost360.xex'; Destination='Release\RGH\Resident\XenosBoost360.xex'; Kind='DLL Module'}
)
foreach($target in $targets) {
    if(!(Test-Path -LiteralPath $target.Source)){throw "Missing SDK output: $($target.Source)"}
    New-Item -ItemType Directory -Force -Path (Split-Path $target.Destination -Parent) | Out-Null
    $converted=& $XexTool -m r -e u -c u -o $target.Destination $target.Source 2>&1
    if($LASTEXITCODE){throw ($converted -join [Environment]::NewLine)}
    $inspection=& $XexTool -l $target.Destination 2>&1
    if($LASTEXITCODE){throw 'Converted XEX inspection failed'}
    $details=$inspection -join [Environment]::NewLine
    if($details -notmatch '(?m)^\s+Retail\s*$' -or $details -notmatch '(?m)^\s+(Not-Encrypted|Unencrypted)\s*$' -or
       $details -notmatch [regex]::Escape($target.Kind)){throw "Unexpected converted image format: $($target.Destination)"}
    $inspection | Set-Content -Encoding UTF8 -LiteralPath ($target.Destination+'.inspection.txt')
    Write-Output ("Verified format: Retail, Unencrypted, "+$target.Kind+" -> "+$target.Destination)
}
# Never replace an existing user's runtime configuration when rebuilding.
$demoConfig='Release\RGH\Demo\XenosBoost360.ini'
if(!(Test-Path -LiteralPath $demoConfig)){Copy-Item -LiteralPath config/XenosBoost360.ini -Destination $demoConfig}
$residentConfig='Release/RGH/Resident/XenosBoost360.ini'
if(!(Test-Path -LiteralPath $residentConfig)){Copy-Item -LiteralPath config/XenosBoost360.plugin.ini -Destination $residentConfig}
Copy-Item -LiteralPath config/XenosBoost360.plugin.ini -Destination Release/RGH/Resident/XenosBoost360.example.ini -Force
Copy-Item -LiteralPath config/launch.example.ini -Destination Release/RGH/Resident/launch.example.ini -Force
# The ZIP contains a flat file list. Use online links for supporting guides so
# installation instructions still work outside the source repository.
$installGuide=Get-Content -LiteralPath docs/INSTALL-DASHLAUNCH.md -Raw -Encoding UTF8
$installGuide=[regex]::Replace($installGuide,'\]\(([A-Za-z0-9_-]+\.md)\)', {
    param($match)
    '](https://github.com/heltindev/XenosBoost360/blob/main/docs/'+$match.Groups[1].Value+')'
})
$installGuide | Set-Content -LiteralPath Release/RGH/Resident/INSTALL-DASHLAUNCH.md -Encoding UTF8
Copy-Item -LiteralPath docs/TEST-PACKAGE.md -Destination Release/RGH/Resident/README.md -Force
Compress-Archive -Path Release/RGH/Resident/XenosBoost360.xex,Release/RGH/Resident/XenosBoost360.ini,Release/RGH/Resident/XenosBoost360.example.ini,Release/RGH/Resident/launch.example.ini,Release/RGH/Resident/INSTALL-DASHLAUNCH.md,Release/RGH/Resident/README.md -DestinationPath Release/XenosBoost360-DashLaunch-Xbox360-test.zip -Force
Write-Output 'Format conversion is verified locally. Console loading and resident address compatibility remain untested.'
Get-FileHash -Algorithm SHA256 -LiteralPath Release/RGH/Demo/XenosBoost360.xex,Release/RGH/Resident/XenosBoost360.xex | Format-List Path,Hash
