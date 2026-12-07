[Setup]
AppName=Force 3
AppVersion=1.0.0
AppPublisher=UTBM (BOUDJADJA Ismail, GENC Asye, DZIPOA Nina)
DefaultDirName={localappdata}\Programs\Force3
DefaultGroupName=Force 3
OutputBaseFilename=Force3-Setup-Windows-x64
Compression=lzma2
SolidCompression=yes
PrivilegesRequired=lowest
SetupIconFile=assets\icon.ico
UninstallDisplayIcon={app}\Force3.exe

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "french"; MessagesFile: "compiler:Languages\French.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"

[Files]
Source: "Force3-Windows-x64\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\Force 3"; Filename: "{app}\Force3.exe"; WorkingDir: "{app}"
Name: "{autodesktop}\Force 3"; Filename: "{app}\Force3.exe"; WorkingDir: "{app}"; Tasks: desktopicon

[Run]
Filename: "{app}\Force3.exe"; Description: "{cm:LaunchProgram,Force 3}"; Flags: nowait postinstall skipifsilent