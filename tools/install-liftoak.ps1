<#
.SYNOPSIS
    Installs (or updates) the LiftOak Sound build for the current user.

.DESCRIPTION
    Copies bin\x64\LiftOakSound.exe, the factory presets and the language fonts to
    %LOCALAPPDATA%\Programs\LiftOak Sound, adds Start menu and startup shortcuts, and starts it.

    LiftOak Sound uses the FxSound Audio Enhancer driver, which only the official FxSound
    installer can install. Keep official FxSound installed, but do not run its app: disable
    "FxSound" in Task Manager > Startup apps.

    A running LiftOak Sound is closed with --exit, which gives the Windows default output back to
    the real device. Killing it instead would leave the default on the virtual device, with no sound.

.PARAMETER Uninstall
    Closes LiftOak Sound, removes the shortcuts and the install folder. Settings and presets in
    %APPDATA%\FxSound are kept.
#>
param([switch]$Uninstall)

$ErrorActionPreference = 'Stop'

$repo        = Split-Path -Parent $PSScriptRoot
$buildDir    = Join-Path $repo 'bin\x64'
$installDir  = Join-Path $env:LOCALAPPDATA 'Programs\LiftOak Sound'
$exeName     = 'LiftOakSound.exe'
$installExe  = Join-Path $installDir $exeName
$startMenu   = Join-Path ([Environment]::GetFolderPath('Programs')) 'LiftOak Sound.lnk'
$startup     = Join-Path ([Environment]::GetFolderPath('Startup')) 'LiftOak Sound.lnk'

function Stop-LiftOakSound {
    $running = Get-Process -Name 'LiftOakSound' -ErrorAction SilentlyContinue
    if (-not $running) { return }

    # Ask the running instance to quit cleanly (it restores the real output device on exit).
    $exe = $running[0].Path
    if ($exe -and (Test-Path $exe)) {
        Start-Process -FilePath $exe -ArgumentList '--exit' -WindowStyle Hidden
        $deadline = (Get-Date).AddSeconds(15)
        while ((Get-Process -Name 'LiftOakSound' -ErrorAction SilentlyContinue) -and (Get-Date) -lt $deadline) {
            Start-Sleep -Milliseconds 300
        }
    }

    # Builds older than --exit support ignore it; fall back to ending the process.
    if (Get-Process -Name 'LiftOakSound' -ErrorAction SilentlyContinue) {
        Write-Warning 'LiftOak Sound did not exit cleanly; ending it.'
        Stop-Process -Name 'LiftOakSound' -Force
        Start-Sleep -Milliseconds 500
    }
}

function New-Shortcut([string]$path, [string]$target, [string]$workDir) {
    $shell = New-Object -ComObject WScript.Shell
    $link = $shell.CreateShortcut($path)
    $link.TargetPath = $target
    $link.WorkingDirectory = $workDir
    $link.Description = 'LiftOak Sound'
    $link.Save()
}

if ($Uninstall) {
    Stop-LiftOakSound
    Remove-Item $startMenu, $startup -Force -ErrorAction SilentlyContinue
    Remove-Item $installDir -Recurse -Force -ErrorAction SilentlyContinue
    Write-Host 'LiftOak Sound removed. Settings in %APPDATA%\FxSound were kept.'
    return
}

if (-not (Test-Path (Join-Path $buildDir $exeName))) {
    throw "No build found at $buildDir\$exeName. Build fxsound\Project\FxSound.sln (Release, x64) first."
}

$driver = Get-PnpDevice -Class MEDIA -ErrorAction SilentlyContinue | Where-Object FriendlyName -match 'FxSound Audio Enhancer'
if (-not $driver) {
    throw 'The FxSound Audio Enhancer driver is not installed. Install official FxSound first (it installs the driver).'
}

Stop-LiftOakSound

New-Item -ItemType Directory -Force -Path $installDir | Out-Null
Copy-Item (Join-Path $buildDir $exeName) $installDir -Force
Copy-Item (Join-Path $buildDir 'Factsoft') $installDir -Recurse -Force

# Language fonts: from the build folder if present, otherwise from the official FxSound install.
$fontSources = @($buildDir, (Join-Path $env:ProgramFiles 'FxSound LLC\FxSound'))
foreach ($source in $fontSources) {
    $fonts = Get-ChildItem -Path $source -File -ErrorAction SilentlyContinue | Where-Object { $_.Extension -in '.ttf', '.otf' }
    if ($fonts) { $fonts | Copy-Item -Destination $installDir -Force; break }
}

New-Shortcut $startMenu $installExe $installDir
New-Shortcut $startup   $installExe $installDir

Start-Process -FilePath $installExe -WorkingDirectory $installDir
Write-Host "LiftOak Sound installed to $installDir and started."

$officialStartup = Join-Path $env:ProgramData 'Microsoft\Windows\Start Menu\Programs\StartUp\FxSound.lnk'
if (Test-Path $officialStartup) {
    Write-Host 'Reminder: disable "FxSound" in Task Manager > Startup apps, so only LiftOak Sound starts with Windows.'
}
