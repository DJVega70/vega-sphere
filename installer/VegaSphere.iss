; Vega Productions Sphere — Windows installer (Inno Setup 6)
#define AppVersion GetEnv("VEGA_VERSION")
#if AppVersion == ""
  #define AppVersion "1.0.0"
#endif

[Setup]
AppId={{8D3E6B1A-5C2F-4E7B-9A61-56E0B7A1C2D4}
AppName=Vega Productions Sphere
AppVersion={#AppVersion}
AppPublisher=Vega Productions
DefaultDirName={commoncf64}\VST3
DisableDirPage=yes
DisableProgramGroupPage=yes
OutputDir=..\dist
OutputBaseFilename=VegaSphere-Windows-Installer
Compression=lzma2
SolidCompression=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
UninstallDisplayName=Vega Productions Sphere
WizardStyle=modern

[Files]
Source: "..\build\VegaSphere_artefacts\Release\VST3\Vega Productions Sphere.vst3\*"; DestDir: "{commoncf64}\VST3\Vega Productions Sphere.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs

[Dirs]
Name: "{userdocs}\Vega Productions\Sphere Presets"

[Messages]
FinishedLabel=Vega Productions Sphere is installed.%n%nIn FL Studio: Options > Manage plugins > Find more plugins, then add it from the Channel rack (+) under Vega Productions.
