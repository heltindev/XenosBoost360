param([string]$VcVars='C:\Program Files (x86)\Microsoft Visual Studio 10.0\VC\vcvarsall.bat')
$ErrorActionPreference='Stop'
Set-Location $PSScriptRoot
if(!(Test-Path -LiteralPath $VcVars)){throw "Visual Studio environment script not found: $VcVars"}
New-Item -ItemType Directory -Force build/tests | Out-Null
$testNames=@('settings_test','diagnostics_test','configuration_test','plugin_policy_test','telemetry_test','diagnostic_report_test','guide_layout_test','boot_policy_test','menu_probe_test')
foreach($testName in $testNames) {
    $line='call "'+$VcVars+'" x86 >nul && cl /nologo /EHsc /W4 /D_CRT_SECURE_NO_WARNINGS /Febuild\tests\'+$testName+'.exe /Fobuild\tests\'+$testName+'.obj tests\'+$testName+'.cpp'
    & cmd.exe /d /s /c $line
    if($LASTEXITCODE){throw "Compilation failed: $testName"}
    Push-Location build/tests
    try {
        & (Join-Path (Get-Location) ($testName+'.exe'))
        if($LASTEXITCODE){throw "Test failed: $testName"}
    } finally { Pop-Location }
}
Write-Output 'All nine portable test suites passed.'
