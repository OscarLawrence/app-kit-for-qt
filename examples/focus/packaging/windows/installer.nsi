Unicode true
RequestExecutionLevel user
InstallDir "$LOCALAPPDATA\Programs\dev.nativeappkit.Focus"
Name "focus"
OutFile "${OUTPUT}"
Icon "icon.ico"
UninstallIcon "icon.ico"
SetCompressor /SOLID lzma

!define UNINSTALL_KEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\dev.nativeappkit.Focus"
!define SHORTCUT "$SMPROGRAMS\dev.nativeappkit.Focus\focus.lnk"
!define APP "$INSTDIR\payload\bin\focus.exe"

Page instfiles
UninstPage uninstConfirm
UninstPage instfiles

Section
    SetShellVarContext current
    SetOutPath "$INSTDIR\payload"
    File /r "${STAGE}\*"
    WriteUninstaller "$INSTDIR\uninstall.exe"
    CreateDirectory "$SMPROGRAMS\dev.nativeappkit.Focus"
    CreateShortCut "${SHORTCUT}" "${APP}"
    WriteRegStr HKCU "${UNINSTALL_KEY}" "DisplayName" "focus"
    WriteRegStr HKCU "${UNINSTALL_KEY}" "DisplayVersion" "${VERSION}"
    WriteRegStr HKCU "${UNINSTALL_KEY}" "DisplayIcon" "${APP}"
    WriteRegStr HKCU "${UNINSTALL_KEY}" "InstallLocation" "$INSTDIR"
    WriteRegStr HKCU "${UNINSTALL_KEY}" "UninstallString" '"$INSTDIR\uninstall.exe"'
    WriteRegDWORD HKCU "${UNINSTALL_KEY}" "NoModify" 1
    WriteRegDWORD HKCU "${UNINSTALL_KEY}" "NoRepair" 1
SectionEnd

Section "Uninstall"
    SetShellVarContext current
    RMDir /r "$INSTDIR\payload"
    Delete "${SHORTCUT}"
    RMDir "$SMPROGRAMS\dev.nativeappkit.Focus"
    DeleteRegKey HKCU "${UNINSTALL_KEY}"
    Delete "$INSTDIR\uninstall.exe"
    RMDir "$INSTDIR"
SectionEnd
