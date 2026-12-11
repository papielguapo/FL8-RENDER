#ifndef PayloadDir
  #error Define PayloadDir as the folder containing FL8 RENDER.exe and FL8 RENDER.vst3
#endif
#ifndef OutputDir
  #define OutputDir "..\Dist"
#endif
#define Product "FL8 RENDER"
#define Version "0.1.1"

[Setup]
AppId={{0974A031-695B-46EE-A840-7C7559BFCDF8}
AppName={#Product}
AppVersion={#Version}
AppVerName={#Product} - PAPIELGUAPO
AppPublisher=PAPIELGUAPO
AppPublisherURL=https://github.com/papielguapo/FL8-RENDER
DefaultDirName={autopf}\PAPIELGUAPO\FL8 RENDER
DefaultGroupName=FL8 RENDER
DisableProgramGroupPage=yes
DisableWelcomePage=no
ShowLanguageDialog=no
DisableDirPage=no
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
#ifdef TestBuild
PrivilegesRequired=lowest
Uninstallable=no
CreateUninstallRegKey=no
OutputBaseFilename=FL8-RENDER-Setup-Test
#else
PrivilegesRequired=admin
UninstallDisplayIcon={app}\FL8 RENDER.exe
OutputBaseFilename=FL8-RENDER-Setup-0.1.1-Windows-x64
#endif
OutputDir={#OutputDir}
Compression=lzma2/fast
SolidCompression=yes
WizardStyle=modern dark
WizardSizePercent=125,115
WizardImageFile=assets\logo.png
WizardSmallImageFile=assets\logo.png
WizardImageBackColor=$003B3731
WizardSmallImageBackColor=$003B3731
SetupLogging=yes
CloseApplications=yes
CloseApplicationsFilter=*.exe,*.vst3
RestartApplications=no
UsePreviousAppDir=yes
SetupMutex=papielguapo.FL8Render.Setup

[Languages]
Name: spanish; MessagesFile: compiler:Languages\Spanish.isl
Name: english; MessagesFile: compiler:Default.isl

[Types]
Name: full; Description: VST3 y aplicacion independiente
Name: custom; Description: Personalizada; Flags: iscustom

[Components]
Name: vst3; Description: FL8 RENDER VST3 de 64 bits y motor local; Types: full custom; Flags: fixed
Name: standalone; Description: Aplicacion independiente; Types: full

[Tasks]
Name: desktopicon; Description: Crear acceso directo en el escritorio; Flags: unchecked

[Files]
#ifndef PayloadFiles
  #error Generate PayloadFiles with scripts/generate_payload.py
#endif
#include PayloadFiles
Source: "{#PayloadDir}\FL8 RENDER.exe"; DestDir: "{app}"; Flags: ignoreversion; Components: standalone
Source: "..\README.md"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\GPL-3.0.txt"; DestDir: "{app}"; Flags: ignoreversion
Source: "assets\music.wav"; Flags: dontcopy solidbreak

#ifndef TestBuild
[Icons]
Name: "{group}\FL8 RENDER"; Filename: "{app}\FL8 RENDER.exe"; Components: standalone
Name: "{autodesktop}\FL8 RENDER"; Filename: "{app}\FL8 RENDER.exe"; Components: standalone; Tasks: desktopicon
Name: "{group}\Desinstalar FL8 RENDER"; Filename: "{uninstallexe}"
#endif

[Code]
var
  MusicEnabled: Boolean;
  PreviewOnly: Boolean;

function PlayMusic(FileName: String; Module: Integer; Flags: Cardinal): Boolean;
  external 'PlaySoundW@winmm.dll stdcall';
function StopMusic(FileName: Integer; Module: Integer; Flags: Cardinal): Boolean;
  external 'PlaySoundW@winmm.dll stdcall';

function HasSwitch(const Value: String): Boolean;
var I: Integer;
begin
  Result := False;
  for I := 1 to ParamCount do
    if CompareText(ParamStr(I), '/' + Value) = 0 then Result := True;
end;

function GetVST3Root(Param: String): String;
begin
#ifdef TestBuild
  Result := ExpandConstant('{app}\Test Common Files\VST3');
#else
  Result := ExpandConstant('{commoncf64}\VST3');
#endif
end;

procedure StartMusic;
begin
  MusicEnabled := PlayMusic(ExpandConstant('{tmp}\music.wav'), 0, $0002000B);
  if MusicEnabled then Log('Installer music playback started') else Log('Installer music playback unavailable');
end;

procedure InitializeWizard;
var ImageWidth, ImageHeight, TextLeft: Integer;
begin
  PreviewOnly := HasSwitch('PREVIEW');
  WizardForm.Caption := 'FL8 RENDER - Instalador';
  ImageWidth := ScaleX(224);
  ImageHeight := ScaleY(254);
  WizardForm.WizardBitmapImage.SetBounds(ScaleX(24), ScaleY(60), ImageWidth, ImageHeight);
  WizardForm.WizardBitmapImage2.SetBounds(ScaleX(24), ScaleY(60), ImageWidth, ImageHeight);
  TextLeft := ScaleX(278);
  WizardForm.WelcomeLabel1.Left := TextLeft;
  WizardForm.WelcomeLabel1.Width := WizardForm.WelcomePage.ClientWidth - TextLeft - ScaleX(24);
  WizardForm.WelcomeLabel1.Top := ScaleY(46);
  WizardForm.WelcomeLabel1.Height := ScaleY(60);
  WizardForm.WelcomeLabel1.Font.Name := 'Segoe UI';
  WizardForm.WelcomeLabel1.Font.Size := 28;
  WizardForm.WelcomeLabel1.Font.Style := [fsBold];
  WizardForm.WelcomeLabel1.Font.Color := $004BB9F3;
  WizardForm.WelcomeLabel1.Caption := 'FL8 RENDER';
  WizardForm.WelcomeLabel2.Left := TextLeft;
  WizardForm.WelcomeLabel2.Width := WizardForm.WelcomeLabel1.Width;
  WizardForm.WelcomeLabel2.Top := ScaleY(126);
  WizardForm.WelcomeLabel2.Height := ScaleY(220);
  WizardForm.WelcomeLabel2.Font.Size := 11;
  WizardForm.WelcomeLabel2.Caption := 'P A P I E L G U A P O' + #13#10#13#10 +
    'Motor original de Fruity Loops Studio 8.' + #13#10#13#10 +
    'VST3 de 64 bits, aplicacion independiente y procesamiento por lotes para stems y drumkits.' + #13#10#13#10 +
    'Cierra tu DAW y pulsa Siguiente para continuar.';
  if not WizardSilent then begin
    ExtractTemporaryFile('music.wav');
    StartMusic;
  end;
end;

function PrepareToInstall(var NeedsRestart: Boolean): String;
var OldDir, Backup, BackupRoot: String; Suffix: Integer;
begin
  Result := '';
  if PreviewOnly then begin
    Result := 'Modo de vista previa: no se modificara la instalacion.';
    Exit;
  end;
#ifndef TestBuild
  OldDir := GetVST3Root('') + '\FL8 Render Bridge.vst3';
  BackupRoot := ExpandConstant('{commoncf64}\PAPIELGUAPO\FL8 RENDER\Backups');
  Backup := BackupRoot + '\FL8 Render Bridge-' + GetDateTimeString('yyyymmdd-hhnnss', '-', ':');
  Suffix := 0;
  while DirExists(Backup) do begin Suffix := Suffix + 1; Backup := BackupRoot + '\FL8 Render Bridge-' + IntToStr(Suffix); end;
  if DirExists(OldDir) then begin
    if not ForceDirectories(BackupRoot) then begin Result := 'No se pudo crear la copia de seguridad de la version anterior.'; Exit; end;
    if not RenameFile(OldDir, Backup) then
      Result := 'Cierra el DAW que tiene cargado FL8 Render Bridge antes de continuar. No se pudo apartar la version anterior.';
  end;
#endif
end;

procedure CancelButtonClick(CurPageID: Integer; var Cancel, Confirm: Boolean);
begin
  if PreviewOnly then Confirm := False;
end;

procedure DeinitializeSetup;
begin
  StopMusic(0, 0, 0);
end;
