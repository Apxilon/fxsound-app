; LiftOak Sound installer (Inno Setup 6).
;
; Installs LiftOak Sound and, when it is missing, the FxSound Audio Enhancer virtual audio driver
; that it plays through. The driver binaries come from Installer\Drivers\Version14 in this repo
; (Microsoft-signed, released by FxSound LLC under AGPL-3.0 with the rest of the repo).
;
; Build: tools\build-installer.ps1, or
;   ISCC.exe Installer\LiftOak\LiftOakSound.iss
; Output: bin\installer\LiftOakSound-Setup-<version>.exe

#define AppName      "LiftOak Sound"
#define AppExe       "LiftOakSound.exe"
#define RepoRoot     AddBackslash(SourcePath) + "..\..\"
#define BuildDir     RepoRoot + "bin\x64\"
#define DriverDir    RepoRoot + "Installer\Drivers\Version14\win10\"
#define AppVersion   GetVersionNumbersString(BuildDir + AppExe)
#define SourceUrl    "https://github.com/Apxilon/fxsound-app"

[Setup]
AppId={{6B0E5C1E-2F4A-4C8B-9B57-4C1A0A7E5D21}
AppName={#AppName}
AppVersion={#AppVersion}
AppVerName={#AppName} {#AppVersion}
AppPublisher=LiftOak
AppPublisherURL={#SourceUrl}
AppSupportURL={#SourceUrl}/issues
AppUpdatesURL={#SourceUrl}/releases
VersionInfoVersion={#AppVersion}
VersionInfoProductName={#AppName}
VersionInfoDescription={#AppName} Setup
DefaultDirName={autopf}\{#AppName}
DefaultGroupName={#AppName}
DisableProgramGroupPage=yes
LicenseFile={#RepoRoot}LICENSE
OutputDir={#RepoRoot}bin\installer
OutputBaseFilename=LiftOakSound-Setup-{#AppVersion}
SetupIconFile={#RepoRoot}fxsound\Project\icon.ico
UninstallDisplayIcon={app}\{#AppExe}
UninstallDisplayName={#AppName}
; The driver needs administrator rights, so this is always a per-machine install.
PrivilegesRequired=admin
; The per-user entries are only the old per-user install's leftovers, removed for the same user.
UsedUserAreasWarning=no
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
MinVersion=10.0
WizardStyle=modern
Compression=lzma2/max
SolidCompression=yes
; Never let Restart Manager kill the app: a killed LiftOak Sound leaves Windows on the virtual
; device with no sound. The [Code] section asks it to quit with --exit instead.
CloseApplications=no
RestartApplications=no

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "startup";     Description: "Start {#AppName} when Windows starts"; GroupDescription: "Options:"
Name: "desktopicon"; Description: "Create a desktop shortcut";            GroupDescription: "Options:"; Flags: unchecked

[Files]
Source: "{#BuildDir}{#AppExe}";   DestDir: "{app}"; Flags: ignoreversion
Source: "{#BuildDir}Factsoft\*";  DestDir: "{app}\Factsoft"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#BuildDir}*.ttf";       DestDir: "{app}"; Flags: ignoreversion
Source: "{#BuildDir}*.otf";       DestDir: "{app}"; Flags: ignoreversion
Source: "{#RepoRoot}LICENSE";     DestDir: "{app}"; DestName: "LICENSE.txt"
; Driver for this machine's architecture, kept in {app}\Driver so the uninstaller can remove it.
Source: "{#DriverDir}x64\*";      DestDir: "{app}\Driver"; Check: not IsArm64; Flags: ignoreversion
Source: "{#DriverDir}arm64\*";    DestDir: "{app}\Driver"; Check: IsArm64;     Flags: ignoreversion

[InstallDelete]
; The earlier per-user build (tools\install-liftoak.ps1) installed here, with its own shortcuts.
Type: files;          Name: "{userprograms}\{#AppName}.lnk"
Type: files;          Name: "{userstartup}\{#AppName}.lnk"
Type: filesandordirs; Name: "{localappdata}\Programs\{#AppName}"

[Icons]
Name: "{autoprograms}\{#AppName}"; Filename: "{app}\{#AppExe}"; WorkingDir: "{app}"
Name: "{commonstartup}\{#AppName}"; Filename: "{app}\{#AppExe}"; WorkingDir: "{app}"; Tasks: startup
Name: "{autodesktop}\{#AppName}";  Filename: "{app}\{#AppExe}"; WorkingDir: "{app}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#AppExe}"; WorkingDir: "{app}"; Description: "Start {#AppName} now"; Flags: nowait postinstall skipifsilent runasoriginaluser

[UninstallDelete]
Type: dirifempty; Name: "{app}"

[Code]
const
  DriverHardwareId = 'Root\FXVAD';
  EnumMediaKey = 'SYSTEM\CurrentControlSet\Enum\ROOT\MEDIA';

function IsArm64: Boolean;
begin
  Result := ProcessorArchitecture = paARM64;
end;

{ True when a FxSound Audio Enhancer device node exists (installed by FxSound or by us). }
function DriverInstalled: Boolean;
var
  Keys: TArrayOfString;
  HardwareIds: String;
  I: Integer;
begin
  Result := False;
  if not RegGetSubkeyNames(HKLM64, EnumMediaKey, Keys) then
    Exit;
  for I := 0 to GetArrayLength(Keys) - 1 do
  begin
    if RegQueryMultiStringValue(HKLM64, EnumMediaKey + '\' + Keys[I], 'HardwareID', HardwareIds) then
      if Pos(Uppercase(DriverHardwareId), Uppercase(HardwareIds)) > 0 then
      begin
        Result := True;
        Exit;
      end;
  end;
end;

function IsAppRunning: Boolean;
var
  Wmi, Processes: Variant;
begin
  Result := False;
  try
    Wmi := CreateOleObject('WbemScripting.SWbemLocator');
    Processes := Wmi.ConnectServer('.', 'root\CIMV2').ExecQuery(
      'SELECT ProcessId FROM Win32_Process WHERE Name = ''{#AppExe}''');
    Result := Processes.Count > 0;
  except
  end;
end;

{ Asks a running LiftOak Sound to quit with --exit, which gives the Windows default output back
  to the real device. Only kills it as a last resort. }
procedure StopApp(const Exe: String);
var
  ResultCode, Waited: Integer;
begin
  if not IsAppRunning then
    Exit;
  if FileExists(Exe) then
    ExecAsOriginalUser(Exe, '--exit', '', SW_HIDE, ewNoWait, ResultCode);
  Waited := 0;
  while IsAppRunning and (Waited < 15000) do
  begin
    Sleep(300);
    Waited := Waited + 300;
  end;
  if IsAppRunning then
  begin
    Exec(ExpandConstant('{sys}\taskkill.exe'), '/F /IM {#AppExe}', '', SW_HIDE, ewWaitUntilTerminated, ResultCode);
    Sleep(500);
  end;
end;

procedure StopAnyRunningApp;
var
  OldExe: String;
begin
  OldExe := ExpandConstant('{localappdata}\Programs\{#AppName}\{#AppExe}');
  if FileExists(ExpandConstant('{app}\{#AppExe}')) then
    StopApp(ExpandConstant('{app}\{#AppExe}'))
  else
    StopApp(OldExe);
  { A copy may still be running from the other location. }
  if IsAppRunning then
    StopApp(OldExe);
end;

function PrepareToInstall(var NeedsRestart: Boolean): String;
begin
  Result := '';
  StopAnyRunningApp;
end;

procedure InstallDriver;
var
  Exe, Params: String;
  ResultCode: Integer;
begin
  if DriverInstalled then
  begin
    Log('FxSound Audio Enhancer driver already installed; skipping.');
    Exit;
  end;

  WizardForm.StatusLabel.Caption := 'Installing the audio driver...';
  Exe := ExpandConstant('{app}\Driver\fxdevcon64.exe');
  Params := '"' + ExpandConstant('{app}\Driver\fxvad.inf') + '"';
  if IsArm64 then
    Params := 'install ' + Params + ' root\fxvad'
  else
    Params := 'install ' + Params;

  if not Exec(Exe, Params, ExpandConstant('{app}\Driver'), SW_HIDE, ewWaitUntilTerminated, ResultCode) then
    ResultCode := -1;
  Log(Format('fxdevcon %s -> %d', [Params, ResultCode]));

  { Give Windows a moment to create the "FxSound Speakers" output before the app starts. }
  Sleep(2000);
  if not DriverInstalled then
    MsgBox('The audio driver could not be installed (code ' + IntToStr(ResultCode) + ').' + #13#10#13#10 +
      'LiftOak Sound needs it to play sound. Try running this setup again, or restart Windows and retry.',
      mbError, MB_OK);
end;

procedure CurStepChanged(CurStep: TSetupStep);
begin
  if CurStep = ssPostInstall then
    InstallDriver;
end;

{ ---- Uninstall ---- }

function OfficialFxSoundInstalled: Boolean;
begin
  Result := FileExists(ExpandConstant('{commonpf64}\FxSound LLC\FxSound\FxSound.exe'));
end;

function InitializeUninstall: Boolean;
begin
  Result := True;
  StopApp(ExpandConstant('{app}\{#AppExe}'));
end;

procedure CurUninstallStepChanged(CurUninstallStep: TUninstallStep);
var
  ResultCode: Integer;
  Exe: String;
begin
  if CurUninstallStep <> usUninstall then
    Exit;

  { FxSound uses the same driver, so leave it alone when FxSound is installed. }
  Exe := ExpandConstant('{app}\Driver\fxdevcon64.exe');
  if DriverInstalled and FileExists(Exe) and not OfficialFxSoundInstalled then
    if (not UninstallSilent) and (MsgBox('Also remove the LiftOak Sound audio driver ("FxSound Speakers")?',
        mbConfirmation, MB_YESNO) = IDYES) then
    begin
      Exec(Exe, 'remove', ExpandConstant('{app}\Driver'), SW_HIDE, ewWaitUntilTerminated, ResultCode);
      Log(Format('fxdevcon remove -> %d', [ResultCode]));
    end;
end;
