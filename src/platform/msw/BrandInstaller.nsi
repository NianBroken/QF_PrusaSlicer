Unicode true
!include "MUI2.nsh"
!include "x64.nsh"

!define UNINSTALL_KEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\${APP_KEY}"
!define PROGRAM_GROUP "$SMPROGRAMS\${APP_LABEL}"
!define MUI_ICON "${STAGE}\resources\icons\${APP_KEY}.ico"
!define MUI_UNICON "${STAGE}\resources\icons\${APP_KEY}.ico"
!define MUI_HEADERIMAGE
!define MUI_HEADERIMAGE_RIGHT
!define MUI_HEADERIMAGE_BITMAP "${ART}\header.bmp"
!define MUI_HEADERIMAGE_BITMAP_NOSTRETCH
!define MUI_HEADERIMAGE_UNBITMAP "${ART}\header.bmp"
!define MUI_HEADERIMAGE_UNBITMAP_NOSTRETCH
!define MUI_WELCOMEFINISHPAGE_BITMAP "${ART}\wizard.bmp"
!define MUI_WELCOMEFINISHPAGE_BITMAP_NOSTRETCH
!define MUI_UNWELCOMEFINISHPAGE_BITMAP "${ART}\wizard.bmp"
!define MUI_UNWELCOMEFINISHPAGE_BITMAP_NOSTRETCH

Name "${APP_LABEL}"
OutFile "${SETUP}"
InstallDir "$PROGRAMFILES64\${APP_LABEL}"
RequestExecutionLevel admin
SetCompressor /SOLID lzma
ShowInstDetails show
ShowUninstDetails show
VIProductVersion "${FILE_VERSION}"
VIAddVersionKey /LANG=2052 "CompanyName" "${PUBLISHER}"
VIAddVersionKey /LANG=2052 "ProductName" "${APP_LABEL}"
VIAddVersionKey /LANG=2052 "ProductVersion" "${APP_VERSION}"
VIAddVersionKey /LANG=2052 "FileVersion" "${FILE_VERSION}"
VIAddVersionKey /LANG=2052 "FileDescription" "${APP_LABEL} 安装程序"
VIAddVersionKey /LANG=2052 "LegalCopyright" "${OWNERSHIP}"
VIAddVersionKey /LANG=2052 "Comments" "${APP_ENGLISH_NAME} | Source revision ${BUILD_ID}"

!define MUI_WELCOMEPAGE_TEXT "${OWNERSHIP}"
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_WELCOME
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_UNPAGE_FINISH
!insertmacro MUI_LANGUAGE "SimpChinese"

!macro RemoveRegistration
    Delete "$DESKTOP\${APP_LABEL}.lnk"
    Delete "$DESKTOP\${VIEWER_LABEL}.lnk"
    Delete "${PROGRAM_GROUP}\${APP_LABEL}.lnk"
    Delete "${PROGRAM_GROUP}\${VIEWER_LABEL}.lnk"
    Delete "${PROGRAM_GROUP}\卸载.lnk"
    RMDir "${PROGRAM_GROUP}"
    DeleteRegKey HKLM "${UNINSTALL_KEY}"
!macroend

Function .onInit
    ${IfNot} ${RunningX64}
        MessageBox MB_ICONSTOP "此安装包需要 64 位 Windows。" /SD IDOK
        SetErrorLevel 2
        Abort
    ${EndIf}
    SetRegView 64
    SetShellVarContext all
    StrCpy $INSTDIR "$PROGRAMFILES64\${APP_LABEL}"
    IfFileExists "$INSTDIR\*.*" occupied
    Return
occupied:
    MessageBox MB_ICONSTOP "安装目录已有文件。若已安装，请先通过 Windows 应用设置卸载，再重试。" /SD IDOK
    SetErrorLevel 2
    Abort
FunctionEnd

Section "${APP_LABEL}"
    SetRegView 64
    SetShellVarContext all
    InitPluginsDir
    File /oname=$PLUGINSDIR\ensure_windows_runtime.ps1 "${RUNTIME_SETUP}"
    ${DisableX64FSRedirection}
    nsExec::ExecToLog '"$WINDIR\System32\WindowsPowerShell\v1.0\powershell.exe" -NoLogo -NoProfile -NonInteractive -ExecutionPolicy Bypass -File "$PLUGINSDIR\ensure_windows_runtime.ps1" -MinimumVersion ${VC_RUNTIME_VERSION}'
    Pop $0
    ${EnableX64FSRedirection}
    StrCmp $0 0 runtime_ready
    MessageBox MB_ICONSTOP "Visual C++ 运行库安装失败。请检查网络和系统安装记录。" /SD IDOK
    SetErrorLevel 4
    Abort
runtime_ready:
    ClearErrors
    !include "${INSTALL_LIST}"
    SetOutPath "$INSTDIR"
    WriteUninstaller "$INSTDIR\Uninstall.exe"
    CreateDirectory "${PROGRAM_GROUP}"
    CreateShortCut "${PROGRAM_GROUP}\${APP_LABEL}.lnk" "$INSTDIR\${EDITOR_EXE}" "" "$INSTDIR\${EDITOR_EXE}" 0
    CreateShortCut "${PROGRAM_GROUP}\${VIEWER_LABEL}.lnk" "$INSTDIR\${VIEWER_EXE}" "" "$INSTDIR\${VIEWER_EXE}" 0
    CreateShortCut "${PROGRAM_GROUP}\卸载.lnk" "$INSTDIR\Uninstall.exe" "" "$INSTDIR\Uninstall.exe" 0
    CreateShortCut "$DESKTOP\${APP_LABEL}.lnk" "$INSTDIR\${EDITOR_EXE}" "" "$INSTDIR\${EDITOR_EXE}" 0
    CreateShortCut "$DESKTOP\${VIEWER_LABEL}.lnk" "$INSTDIR\${VIEWER_EXE}" "" "$INSTDIR\${VIEWER_EXE}" 0
    IfErrors install_failed
    WriteRegStr HKLM "${UNINSTALL_KEY}" "DisplayName" "${APP_LABEL}"
    WriteRegStr HKLM "${UNINSTALL_KEY}" "DisplayVersion" "${APP_VERSION}"
    WriteRegStr HKLM "${UNINSTALL_KEY}" "Publisher" "${PUBLISHER}"
    WriteRegStr HKLM "${UNINSTALL_KEY}" "InstallLocation" "$INSTDIR"
    WriteRegStr HKLM "${UNINSTALL_KEY}" "DisplayIcon" '"$INSTDIR\${EDITOR_EXE}",0'
    WriteRegStr HKLM "${UNINSTALL_KEY}" "UninstallString" '"$INSTDIR\Uninstall.exe"'
    WriteRegDWORD HKLM "${UNINSTALL_KEY}" "NoModify" 1
    WriteRegDWORD HKLM "${UNINSTALL_KEY}" "NoRepair" 1
    IfErrors install_failed
    Goto install_done
install_failed:
    !include "${REMOVE_LIST}"
    !include "${REMOVE_DIRS}"
    !insertmacro RemoveRegistration
    Delete "$INSTDIR\Uninstall.exe"
    RMDir "$INSTDIR"
    SetErrorLevel 3
    Abort "安装失败。"
install_done:
SectionEnd

Section "Uninstall"
    SetRegView 64
    SetShellVarContext all
    ClearErrors
    !include "${REMOVE_LIST}"
    IfErrors uninstall_failed
    !include "${REMOVE_DIRS}"
    !insertmacro RemoveRegistration
    Delete "$INSTDIR\Uninstall.exe"
    RMDir "$INSTDIR"
    Goto uninstall_done
uninstall_failed:
    SetErrorLevel 3
    Abort "部分安装文件无法删除。请关闭程序后重试。"
uninstall_done:
SectionEnd
