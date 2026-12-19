  ; ---- the service gucefLabLink, set up by install.ps1 of this package ----
  !include "x64.nsh"
  ${IfNot} ${RunningX64}
    MessageBox MB_OK|MB_ICONSTOP "gucefLabLink needs a 64-bit Windows." /SD IDOK
    SetErrorLevel 3
    Abort
  ${EndIf}
  SetRegView 64

  ; /SECRET=<lab secret> on the command line links the machine without approval on the cluster; it goes to the script
  ; in an environment variable, not on the command line of a program
  StrCpy $R1 ""
  Push $CMDLINE
  Push "/SECRET="
  Call StrStr
  Pop $R0
  ${If} $R0 != ""
    StrCpy $R0 $R0 "" 8
    StrCpy $R7 $R0 1
    ${If} $R7 == '"'
      StrCpy $R0 $R0 "" 1
      StrCpy $R8 0
      loop_secret_q:
        StrCpy $R7 $R0 1 $R8
        ${If} $R7 == ""
        ${OrIf} $R7 == '"'
          Goto done_secret_parse
        ${EndIf}
        IntOp $R8 $R8 + 1
        Goto loop_secret_q
    ${Else}
      StrCpy $R8 0
      loop_secret_uq:
        StrCpy $R7 $R0 1 $R8
        ${If} $R7 == ""
        ${OrIf} $R7 == " "
        ${OrIf} $R7 == "$\t"
          Goto done_secret_parse
        ${EndIf}
        IntOp $R8 $R8 + 1
        Goto loop_secret_uq
    ${EndIf}
    done_secret_parse:
    StrCpy $R1 $R0 $R8
  ${EndIf}
  ${If} $R1 != ""
    System::Call 'Kernel32::SetEnvironmentVariable(t "GUCEF_LAB_SECRET", t r11)i'
  ${EndIf}

  ; a setup program that runs again on a machine with the service upgrades it: the settings stay
  StrCpy $R2 ""
  ReadRegStr $R3 HKLM "SYSTEM\CurrentControlSet\Services\gucefLabLink" "ImagePath"
  ${If} $R3 != ""
    StrCpy $R2 " -Upgrade"
  ${EndIf}

  ; the update service (gup-patching) with its public key of the releases, when this setup program carries it
  StrCpy $R5 ""
  IfFileExists "$INSTDIR\patching\bin\GUPPatchingService.exe" 0 skip_patching
    StrCpy $R5 ' -PatchingPrebuilt "$INSTDIR\patching\bin"'
    IfFileExists "$INSTDIR\patching\release-key.pub" 0 +2
    StrCpy $R5 '$R5 -ReleaseKey "$INSTDIR\patching\release-key.pub"'
  skip_patching:

  ; the Forgejo CI runner: enabled when the runner component was installed (unless /NO_RUNNER is passed)
  StrCpy $R6 ""
  Push $CMDLINE
  Push "/NO_RUNNER"
  Call StrStr
  Pop $R7
  ${If} $R7 == ""
    Push $CMDLINE
    Push "/WITH_RUNNER"
    Call StrStr
    Pop $R7
    ${If} $R7 != ""
      StrCpy $R6 " -WithRunner"
    ${Else}
      IfFileExists "$INSTDIR\scripts\runner-sync.ps1" 0 +2
      StrCpy $R6 " -WithRunner"
    ${EndIf}
    ${If} $R6 != ""
      IfFileExists "$INSTDIR\forgejo-runner\forgejo-runner.exe" 0 +2
      StrCpy $R6 '$R6 -ForgejoRunnerBin "$INSTDIR\forgejo-runner\forgejo-runner.exe"'
    ${EndIf}
  ${EndIf}

  ; the 32-bit setup program starts the 64-bit PowerShell, so that %ProgramFiles% is the same for the script
  DetailPrint "Setting up the service gucefLabLink"
  ${DisableX64FSRedirection}
  nsExec::ExecToLog '"$SYSDIR\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -NonInteractive -ExecutionPolicy Bypass -File "$INSTDIR\scripts\install.ps1" -Prebuilt "$INSTDIR\bin" -SkipTests$R2$R5$R6'
  Pop $R4
  ${EnableX64FSRedirection}
  System::Call 'Kernel32::SetEnvironmentVariable(t "GUCEF_LAB_SECRET", n)i'

  ${If} $R4 != "0"
    MessageBox MB_OK|MB_ICONSTOP "The service gucefLabLink could not be set up (exit code $R4). The details are in the list of this setup program; the log of the service is %ProgramData%\gucef-lablink\logs\gucefLabLink.log." /SD IDOK
    SetErrorLevel 2
    Abort
  ${EndIf}
  ${If} $R1 != ""
    MessageBox MB_OK|MB_ICONINFORMATION "The service gucefLabLink runs. It finds the cluster by itself and links with the lab secret you gave." /SD IDOK
  ${Else}
    MessageBox MB_OK|MB_ICONINFORMATION "The service gucefLabLink runs. It finds the cluster by itself and waits for approval there: sudo gucefLabLink --approve <name of this PC>.$\r$\n$\r$\nTo link without approval run the setup program with /SECRET=<lab secret>." /SD IDOK
  ${EndIf}
