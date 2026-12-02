param(
    [Parameter(Mandatory=$true)][string]$HudDirectory,
    [Parameter(Mandatory=$true)][string]$XexTool,
    [string]$OutputDirectory=(Join-Path $PSScriptRoot '..\build\hud-inspection')
)
$ErrorActionPreference='Stop'
# Read-only inspection of user-owned console files. Never modify the input,
# deploy a replacement HUD, or include console binaries in a repository.
$HudDirectory=(Resolve-Path -LiteralPath $HudDirectory).Path
$XexTool=(Resolve-Path -LiteralPath $XexTool).Path
New-Item -ItemType Directory -Force -Path $OutputDirectory | Out-Null
$summary=@('XenosBoost360 HUD evidence','Source files remain local. No console write performed.')
foreach($name in @('hud.xex','huduiskin.xex','xam.xex')){
    $path=Join-Path $HudDirectory $name
    if(!(Test-Path -LiteralPath $path -PathType Leaf)){
        $summary+="MISSING $name"
        continue
    }
    $item=Get-Item -LiteralPath $path
    $sha=(Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash
    $summary+="$name bytes=$($item.Length) SHA256=$sha"
    $details=& $XexTool -l $path 2>&1
    if($LASTEXITCODE){$summary+="Inspection failed for $name (exit $LASTEXITCODE)";continue}
    $details | Set-Content -LiteralPath (Join-Path $OutputDirectory ($name+'.inspection.txt')) -Encoding UTF8
}
$summary | Set-Content -LiteralPath (Join-Path $OutputDirectory 'HUD-summary.txt') -Encoding UTF8
$summary | Write-Output
if(!(Test-Path -LiteralPath (Join-Path $HudDirectory 'hud.xex') -PathType Leaf)){throw 'hud.xex is required for host investigation.'}
Write-Output "Read-only inspection output: $OutputDirectory"
