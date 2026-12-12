; Moment Organizer 1.13 - NSIS installer (built on Linux with makensis)
; Installs to Program Files\Moment Organizer, Start Menu + Desktop shortcuts,
; Add/Remove Programs entry, uninstaller, optional launch after install.
!include "MUI2.nsh"
!include "x64.nsh"

!define APPNAME "Moment Organizer"
!define VERSION "1.13"
!define AUTHOR "Abu Yousuf Pranto"

Name "${APPNAME} ${VERSION}"
OutFile "MomentOrganizer-Setup.exe"
InstallDir "$PROGRAMFILES64\Moment Organizer"
RequestExecutionLevel admin

VIProductVersion "1.13.0.0"
VIAddVersionKey "ProductName" "${APPNAME}"
VIAddVersionKey "CompanyName" "${AUTHOR}"
VIAddVersionKey "LegalCopyright" "Copyright (C) 2026 ${AUTHOR}"
VIAddVersionKey "FileDescription" "Moment Organizer - Sort photos and videos by the moment they were taken"
VIAddVersionKey "FileVersion" "1.13.0.0"
VIAddVersionKey "ProductVersion" "1.13.0.0"
VIAddVersionKey "Author" "${AUTHOR}"
BrandingText "Moment Organizer - by ${AUTHOR}"

; Installer icon = green folder logo (MomentOrganizer.ico). Without this
; NSIS uses its default blue/yellow icon for MomentOrganizer-Setup.exe.
Icon "MomentOrganizer.ico"
!define MUI_ICON "MomentOrganizer.ico"
!define MUI_UNICON "MomentOrganizer.ico"

!define MUI_FINISHPAGE_RUN "$INSTDIR\MomentOrganizer.exe"
!define MUI_FINISHPAGE_RUN_TEXT "Run Moment Organizer"
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_LANGUAGE "English"

; v1.7: the .exe is 64-bit only (PE32+ x86-64). Refuse 32-bit Windows
; (including 32-bit Vista/7/8) with a clear message instead of
; installing an .exe that cannot run there.
Function .onInit
  ${IfNot} ${RunningX64}
    MessageBox MB_OK|MB_ICONSTOP "Moment Organizer requires 64-bit Windows (Vista, 7, 8, 8.1, 10 or 11). This computer is running 32-bit Windows."
    Abort
  ${EndIf}
FunctionEnd

Section "Install"
  SetOutPath "$INSTDIR"
  File "MomentOrganizer.exe"
  File "MomentOrganizer-logo.png"
  WriteUninstaller "$INSTDIR\Uninstall.exe"
  CreateDirectory "$SMPROGRAMS\Moment Organizer"
  CreateShortcut "$SMPROGRAMS\Moment Organizer\Moment Organizer.lnk" "$INSTDIR\MomentOrganizer.exe"
  CreateShortcut "$DESKTOP\Moment Organizer.lnk" "$INSTDIR\MomentOrganizer.exe"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Moment Organizer" "DisplayName" "Moment Organizer 1.13"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Moment Organizer" "UninstallString" "$INSTDIR\Uninstall.exe"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Moment Organizer" "DisplayIcon" "$INSTDIR\MomentOrganizer.exe"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Moment Organizer" "Publisher" "${AUTHOR}"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Moment Organizer" "DisplayVersion" "1.13"
  WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Moment Organizer" "NoModify" 1
  WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Moment Organizer" "NoRepair" 1
SectionEnd

Section "Uninstall"
  Delete "$INSTDIR\MomentOrganizer.exe"
  Delete "$INSTDIR\MomentOrganizer-logo.png"
  Delete "$INSTDIR\Uninstall.exe"
  Delete "$SMPROGRAMS\Moment Organizer\Moment Organizer.lnk"
  Delete "$DESKTOP\Moment Organizer.lnk"
  RMDir "$SMPROGRAMS\Moment Organizer"
  RMDir "$INSTDIR"
  DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Moment Organizer"
SectionEnd
