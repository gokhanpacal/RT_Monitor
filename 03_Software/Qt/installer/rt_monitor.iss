; RT Monitor setup (Inno Setup 6). build_release.ps1 compiles it after building the release folder:
;   ISCC.exe /DAppVersion=0.2.0 /DSourceDir=<release folder> /DOutputDir=<04_Release\Qt> rt_monitor.iss
; and writes RT_Monitor_v<version>_setup.exe next to the zip.

#ifndef AppVersion
  #error Pass /DAppVersion=x.y.z
#endif
#ifndef SourceDir
  #error Pass /DSourceDir=<release folder with RT_Monitor.exe>
#endif
#ifndef OutputDir
  #define OutputDir "."
#endif

[Setup]
; AppId identifies the app for upgrades and the uninstaller: never change it.
AppId={{8375B113-A01F-4586-99F5-325FCBD66693}
AppName=RT Monitor
AppVersion={#AppVersion}
AppVerName=RT Monitor {#AppVersion}
AppPublisher=Gokhan PACAL
AppPublisherURL=https://github.com/gokhanpacal/RT_Monitor
AppSupportURL=https://github.com/gokhanpacal/RT_Monitor/issues
AppUpdatesURL=https://github.com/gokhanpacal/RT_Monitor/releases
VersionInfoVersion={#AppVersion}
DefaultDirName={autopf}\RT Monitor
DefaultGroupName=RT Monitor
DisableProgramGroupPage=yes
; Installs for all users (admin) by default; the dialog lets a user without admin rights install
; only for themselves.
PrivilegesRequired=admin
PrivilegesRequiredOverridesAllowed=dialog
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
MinVersion=10.0
SetupIconFile=..\resources\rt_monitor.ico
UninstallDisplayIcon={app}\RT_Monitor.exe
UninstallDisplayName=RT Monitor {#AppVersion}
WizardStyle=modern
Compression=lzma2/max
SolidCompression=yes
OutputDir={#OutputDir}
OutputBaseFilename=RT_Monitor_v{#AppVersion}_setup
; Closes a running RT Monitor before replacing its files.
CloseApplications=yes

[Languages]
Name: "en"; MessagesFile: "compiler:Default.isl"
Name: "tr"; MessagesFile: "compiler:Languages\Turkish.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[Files]
; The whole release folder: RT_Monitor.exe, the Qt DLLs and plugins, translations.
Source: "{#SourceDir}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{autoprograms}\RT Monitor"; Filename: "{app}\RT_Monitor.exe"
Name: "{autoprograms}\RT Monitor (simulator)"; Filename: "{app}\RT_Monitor.exe"; Parameters: "--sim"
Name: "{autodesktop}\RT Monitor"; Filename: "{app}\RT_Monitor.exe"; Tasks: desktopicon

[Run]
Filename: "{app}\RT_Monitor.exe"; Description: "{cm:LaunchProgram,RT Monitor}"; Flags: nowait postinstall skipifsilent
