; Moment Organizer 1.13 - NSIS installer (built on Linux with makensis)
; COMBINED 32/64-bit installer: one Setup for every PC. It detects
; whether Windows is 64-bit or 32-bit and installs the matching exe:
;   64-bit Windows (Vista/7/8/8.1/10/11) -> MomentOrganizer-v1.13-64bit.exe
;                                           into Program Files
;   32-bit Windows (Vista/7/8/8.1/10/11) -> MomentOrganizer-v1.13-32bit.exe
;                                           into Program Files (the 32-bit one)
; In both cases the installed file is named MomentOrganizer.exe.
; Installs Start Menu + Desktop shortcuts, Add/Remove Programs entry,
; uninstaller, optional launch after install.
!include "MUI2.nsh"
!include "x64.nsh"
!include "LogicLib.nsh"

!define APPNAME "Moment Organizer"
!define VERSION "1.13"
!define AUTHOR "Abu Yousuf Pranto"

Name "${APPNAME} ${VERSION}"
OutFile "MomentOrganizer-Setup.exe"
; Placeholder only - .onInit below sets the real default folder for
; the PC's architecture (Program Files vs Program Files (x86)).
InstallDir "$PROGRAMFILES\Moment Organizer"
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

; Pick the install folder + registry view for this PC's architecture.
; The NSIS stub itself is 32-bit, so it runs on both 32-bit and
; 64-bit Windows; RunningX64 tells us which one we are on.
Function .onInit
  ${If} ${RunningX64}
    SetRegView 64
    StrCpy $INSTDIR "$PROGRAMFILES64\Moment Organizer"
  ${Else}
    SetRegView 32
    StrCpy $INSTDIR "$PROGRAMFILES32\Moment Organizer"
  ${EndIf}
FunctionEnd

Section "Install"
  SetOutPath "$INSTDIR"
  ; Install the exe that matches this PC, always as MomentOrganizer.exe.
  ; (Embedded under distinct names so the installer contents can be
  ; verified by extraction; renamed to MomentOrganizer.exe here.)
  Delete "$INSTDIR\MomentOrganizer.exe"
  ${If} ${RunningX64}
    SetRegView 64
    File /oname=MomentOrganizer-64bit.exe "MomentOrganizer-v1.13-64bit.exe"
    Rename "$INSTDIR\MomentOrganizer-64bit.exe" "$INSTDIR\MomentOrganizer.exe"
  ${Else}
    SetRegView 32
    File /oname=MomentOrganizer-32bit.exe "MomentOrganizer-v1.13-32bit.exe"
    Rename "$INSTDIR\MomentOrganizer-32bit.exe" "$INSTDIR\MomentOrganizer.exe"
  ${EndIf}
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
  ${If} ${RunningX64}
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Moment Organizer" "Architecture" "64-bit"
  ${Else}
    WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Moment Organizer" "Architecture" "32-bit"
  ${EndIf}
  WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Moment Organizer" "NoModify" 1
  WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Moment Organizer" "NoRepair" 1
SectionEnd

Section "Uninstall"
  ; Match the registry view the installer used on this PC.
  ${If} ${RunningX64}
    SetRegView 64
  ${Else}
    SetRegView 32
  ${EndIf}
  Delete "$INSTDIR\MomentOrganizer.exe"
  Delete "$INSTDIR\MomentOrganizer-64bit.exe"
  Delete "$INSTDIR\MomentOrganizer-32bit.exe"
  Delete "$INSTDIR\MomentOrganizer-logo.png"
  Delete "$INSTDIR\Uninstall.exe"
  Delete "$SMPROGRAMS\Moment Organizer\Moment Organizer.lnk"
  Delete "$DESKTOP\Moment Organizer.lnk"
  RMDir "$SMPROGRAMS\Moment Organizer"
  RMDir "$INSTDIR"
  DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\Moment Organizer"
SectionEnd
