<#
.SYNOPSIS
    Merges the latest official FxSound changes into this fork, rebuilds and reinstalls LiftOak Sound.

.DESCRIPTION
    The built-in updater is disabled in LiftOak Sound (it would install official FxSound over it),
    so upstream fixes come in through git instead:

      1. git fetch upstream (https://github.com/fxsound2/fxsound-app)
      2. git merge upstream/main into the current branch. Stops on a conflict, so it can be
         resolved by hand (the rename and palette commits touch the same lines upstream edits).
      3. Builds fxsound\Project\FxSound.sln (Release, x64) with Visual Studio Build Tools.
      4. Runs tools\install-liftoak.ps1.

.PARAMETER NoInstall
    Build only; do not reinstall.
#>
param([switch]$NoInstall)

$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent $PSScriptRoot
Set-Location $repo

if (git status --porcelain --untracked-files=no) {
    throw 'There are uncommitted changes. Commit or stash them before updating.'
}

if (-not (git remote | Select-String -SimpleMatch 'upstream' -Quiet)) {
    git remote add upstream https://github.com/fxsound2/fxsound-app.git
}

git fetch upstream
if ($LASTEXITCODE -ne 0) { throw 'git fetch upstream failed.' }

$behind = git rev-list --count HEAD..upstream/main
if ([int]$behind -eq 0) {
    Write-Host 'Already up to date with upstream/main.'
} else {
    Write-Host "Merging $behind upstream commit(s)..."
    git merge --no-edit upstream/main
    if ($LASTEXITCODE -ne 0) {
        throw 'Merge conflict. Resolve the conflicted files, commit, then run this script again.'
    }
}

$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$msbuild = & $vswhere -latest -products * -requires Microsoft.Component.MSBuild -find 'MSBuild\**\Bin\MSBuild.exe' | Select-Object -First 1
if (-not $msbuild) { throw 'MSBuild not found. Install Visual Studio Build Tools with the C++ workload.' }

# The running exe is locked; renaming it lets the build copy the new one next to it.
$builtExe = Join-Path $repo 'bin\x64\LiftOakSound.exe'
$oldExe = Join-Path $repo 'bin\x64\LiftOakSound.old.exe'
if (Test-Path $builtExe) {
    Remove-Item $oldExe -Force -ErrorAction SilentlyContinue
    try { Rename-Item $builtExe 'LiftOakSound.old.exe' } catch { }
}

& $msbuild (Join-Path $repo 'fxsound\Project\FxSound.sln') -p:Configuration=Release -p:Platform=x64 -m -v:minimal -nologo
if ($LASTEXITCODE -ne 0) { throw 'Build failed.' }

if (-not $NoInstall) {
    & (Join-Path $PSScriptRoot 'install-liftoak.ps1')
}
