param([string]$XexTool=(Join-Path $PSScriptRoot 'build\tools\xextool\XexTool-windows-x64\XexTool.exe'))
$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
New-Item -ItemType Directory -Force build | Out-Null
Start-Transcript -Path (Join-Path $PSScriptRoot 'build\validation.txt') -Force | Out-Null
try {
    & ./test.ps1
    & ./build_rgh.ps1 -XexTool $XexTool
    Write-Output 'PASS: desktop test suites, PowerPC/shader builds and Retail image format checks.'
    Write-Output 'PENDING: real console demo, resident loading, game framebuffer/filter and Guide integration.'
} finally {
    Stop-Transcript | Out-Null
}
