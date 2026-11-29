<#
.SYNOPSIS
    Builds the LiftOak Sound setup (bin\installer\LiftOakSound-Setup-<version>.exe).

.DESCRIPTION
    Packages bin\x64\LiftOakSound.exe (build fxsound\Project\FxSound.sln Release x64 first),
    its presets and fonts, and the FxSound Audio Enhancer driver from Installer\Drivers\Version14.
    Needs Inno Setup 6: winget install JRSoftware.InnoSetup
#>
$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent $PSScriptRoot

$iscc = @(
    "$env:LOCALAPPDATA\Programs\Inno Setup 6\ISCC.exe",
    "${env:ProgramFiles(x86)}\Inno Setup 6\ISCC.exe",
    "$env:ProgramFiles\Inno Setup 6\ISCC.exe"
) | Where-Object { Test-Path $_ } | Select-Object -First 1
if (-not $iscc) { throw 'Inno Setup 6 not found. Install it with: winget install JRSoftware.InnoSetup' }

if (-not (Test-Path (Join-Path $repo 'bin\x64\LiftOakSound.exe'))) {
    throw 'bin\x64\LiftOakSound.exe not found. Build fxsound\Project\FxSound.sln (Release, x64) first.'
}

& $iscc (Join-Path $repo 'Installer\LiftOak\LiftOakSound.iss')
if ($LASTEXITCODE -ne 0) { throw "ISCC failed with exit code $LASTEXITCODE" }
Get-ChildItem (Join-Path $repo 'bin\installer') -Filter 'LiftOakSound-Setup-*.exe' |
    Sort-Object LastWriteTime | Select-Object -Last 1 | ForEach-Object { Write-Host "Built $($_.FullName)" }
