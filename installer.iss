[Setup]
AppId={{7C1E2A54-9B3D-4F6E-A1C8-5D2B9E0F4A31}
AppName=MoodPrint
AppVersion=0.1.0
AppPublisher=Elaven
DefaultDirName={commoncf64}\VST3\MoodPrint.vst3
DisableDirPage=yes
DisableProgramGroupPage=yes
UninstallFilesDir={commonappdata}\Elaven\MoodPrint\uninstall
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
OutputDir=output
OutputBaseFilename=MoodPrint-Setup
Compression=lzma2
SolidCompression=yes
WizardStyle=modern

[Languages]
Name: "es"; MessagesFile: "compiler:Languages\Spanish.isl"

[Files]
Source: "build\MoodPrint_artefacts\Release\VST3\MoodPrint.vst3\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Messages]
es.FinishedLabelNoIcons=MoodPrint quedó instalado. Abrí FL Studio y andá a Options > Manage plugins > Find installed plugins.
es.FinishedLabel=MoodPrint quedó instalado. Abrí FL Studio y andá a Options > Manage plugins > Find installed plugins.
