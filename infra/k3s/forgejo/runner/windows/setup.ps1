# ---------------------------------------------------------------------------
# Installs a Forgejo Actions runner on this Windows machine, registered with the
# central Forgejo instance, as the Windows service gucef-forgejo-runner.
# Idempotent: a rerun registers again only when the instance, name, or labels
# changed, and restarts the service only when its files, config, or
# registration changed.
#
# Usage (an elevated PowerShell):
#   .\setup.ps1 [-TokenFile FILE] [-Binary FILE] [-ForgejoUrl URL] [-Labels LABELS] [-NoStart] [-DryRun]
#   -TokenFile FILE  file holding the registration token of the instance.
#                    Without it the token comes from: FORGEJO_RUNNER_TOKEN env
#                    var, or what gucefLabLink received from the lab
#                    (%ProgramData%\gucef-mcp\runner\forgejo\registration-token).
#   -Binary FILE     the forgejo-runner.exe executable to use (else
#                    FORGEJO_RUNNER_BIN, %ProgramFiles%\gucef-forgejo-runner\forgejo-runner.exe,
#                    PATH, %ProgramData%\gucef-forgejo-runner\bin\forgejo-runner.exe,
#                    or 'go install' when Go is available).
#   -ForgejoUrl URL  override the Forgejo instance URL.
#   -Labels LABELS   override the runner labels (default from LabLink, else
#                    gucef-windows:host).
#   -NoStart         do everything except starting the Windows service.
#   -DryRun          print what would be done and change nothing.
#
# Settings (environment, or ../../config.env):
#   FORGEJO_URL                       instance URL (default from LabLink)
#   FORGEJO_RUNNER_WINDOWS_LABELS     labels (default from LabLink, else gucef-windows:host)
#   GUCEF_LAB_MCP                     LabLink MCP dir (default %ProgramData%\gucef-mcp)
#   GUCEF_LAB_RUNNER_SOLUTION         solution name (default forgejo)
#   GUCEF_LAB_RUNNER_DIR              explicit solution dir (overrides GUCEF_LAB_MCP/runner/<solution>)
#   FORGEJO_RUNNER_WINDOWS_NAME       runner name (default <computername>-windows)
#   FORGEJO_RUNNER_WINDOWS_CAPACITY   concurrent jobs (default 1)
#   FORGEJO_RUNNER_WINDOWS_DIR        state/config/work dir (default %ProgramData%\gucef-forgejo-runner)
#   FORGEJO_RUNNER_VERSION            version for 'go install' fallback (default 13.2.1)
# ---------------------------------------------------------------------------

param(
    [string] $TokenFile = "",
    [string] $Binary = "",
    [string] $ForgejoUrl = "",
    [string] $Labels = "",
    [switch] $NoStart,
    [switch] $DryRun
)

Set-StrictMode -Version 2.0
$ErrorActionPreference = "Stop"

$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$ForgejoDir = Split-Path -Parent ( Split-Path -Parent $ScriptDir )
$Service = "gucef-forgejo-runner"
$SystemSid = "*S-1-5-18"
$AdministratorsSid = "*S-1-5-32-544"
$script:LastOutput = ""

function Fail( [string] $message, [string] $hint = "" )
{
    Write-Host "ERROR: $message"
    if ( $hint -ne "" ) { Write-Host "       $hint" }
    exit 1
}

function Quote( [string] $argument )
{
    if ( $argument -ne "" -and $argument -notmatch '[\s"]' ) { return $argument }
    $escaped = [regex]::Replace( $argument, '(\\*)"', { param( $m ) $m.Groups[ 1 ].Value + $m.Groups[ 1 ].Value + '\"' } )
    $escaped = [regex]::Replace( $escaped, '(\\+)$', { param( $m ) $m.Groups[ 1 ].Value + $m.Groups[ 1 ].Value } )
    return '"' + $escaped + '"'
}

function Invoke-Program( [string] $program, [string] $arguments, [string] $workingDir = "" )
{
    $out = [System.IO.Path]::GetTempFileName()
    $err = [System.IO.Path]::GetTempFileName()
    try
    {
        $start = @{ FilePath = $program; Wait = $true; PassThru = $true; NoNewWindow = $true;
                    RedirectStandardOutput = $out; RedirectStandardError = $err }
        if ( $arguments -ne "" ) { $start.ArgumentList = $arguments }
        if ( $workingDir -ne "" ) { $start.WorkingDirectory = $workingDir }
        $process = Start-Process @start
        $script:LastOutput = ( Get-Content -LiteralPath $out -Raw -ErrorAction SilentlyContinue ) + ( Get-Content -LiteralPath $err -Raw -ErrorAction SilentlyContinue )
        return $process.ExitCode
    }
    finally
    {
        Remove-Item -LiteralPath $out, $err -Force -ErrorAction SilentlyContinue
    }
}

function Invoke-Sc( [string] $arguments )
{
    return Invoke-Program "sc.exe" $arguments
}

function Read-Settings( [string] $path )
{
    $settings = @{}
    if ( -not ( Test-Path -LiteralPath $path ) ) { return $settings }
    foreach ( $line in Get-Content -LiteralPath $path )
    {
        $text = $line.Trim()
        if ( $text -eq "" -or $text.StartsWith( "#" ) ) { continue }
        if ( $text -match '^([A-Z_][A-Z0-9_]*)=(.*)$' )
        {
            $value = $Matches[ 2 ].Trim()
            if ( $value.Length -ge 2 -and ( ( $value.StartsWith( '"' ) -and $value.EndsWith( '"' ) ) -or ( $value.StartsWith( "'" ) -and $value.EndsWith( "'" ) ) ) )
            {
                $value = $value.Substring( 1, $value.Length - 2 )
            }
            $settings[ $Matches[ 1 ] ] = $value
        }
    }
    return $settings
}

function Protect-Directory( [string] $path )
{
    New-Item -ItemType Directory -Force -Path $path | Out-Null
    & icacls.exe $path /inheritance:r /grant:r "${SystemSid}:(OI)(CI)F" "${AdministratorsSid}:(OI)(CI)F" /Q | Out-Null
    if ( $LASTEXITCODE -ne 0 ) { Fail "the access of $path cannot be limited to SYSTEM and the Administrators" }
    & icacls.exe $path /setowner $AdministratorsSid /Q | Out-Null
    if ( $LASTEXITCODE -ne 0 ) { Fail "the owner of $path cannot be set" }
}

$principal = New-Object Security.Principal.WindowsPrincipal( [Security.Principal.WindowsIdentity]::GetCurrent() )
if ( -not $principal.IsInRole( [Security.Principal.WindowsBuiltInRole]::Administrator ) )
{
    Fail "run this from an elevated PowerShell (Run as administrator): it installs a Windows service."
}

$configEnv = Read-Settings ( Join-Path $ForgejoDir "config.env" )
$ForgejoHttpPort = if ( $env:FORGEJO_HTTP_PORT ) { $env:FORGEJO_HTTP_PORT } elseif ( $configEnv.ContainsKey( "FORGEJO_HTTP_PORT" ) ) { $configEnv[ "FORGEJO_HTTP_PORT" ] } else { "32001" }
$RunnerVersion = if ( $env:FORGEJO_RUNNER_VERSION ) { $env:FORGEJO_RUNNER_VERSION } elseif ( $configEnv.ContainsKey( "FORGEJO_RUNNER_VERSION" ) ) { $configEnv[ "FORGEJO_RUNNER_VERSION" ] } else { "13.2.1" }

$McpDir = if ( $env:GUCEF_LAB_MCP ) { $env:GUCEF_LAB_MCP } else { Join-Path $env:ProgramData "gucef-mcp" }
$SolutionName = if ( $env:GUCEF_LAB_RUNNER_SOLUTION ) { $env:GUCEF_LAB_RUNNER_SOLUTION } else { "forgejo" }
$LabLinkRunnerDir = if ( $env:GUCEF_LAB_RUNNER_DIR ) { $env:GUCEF_LAB_RUNNER_DIR } else { Join-Path $McpDir ( "runner\" + $SolutionName ) }

function Read-LabLinkValue( [string] $name )
{
    $p = Join-Path $LabLinkRunnerDir $name
    if ( -not ( Test-Path -LiteralPath $p ) ) { return "" }
    $items = @()
    foreach ( $line in Get-Content -LiteralPath $p -ErrorAction SilentlyContinue )
    {
        $trimmed = $line.Trim()
        if ( $trimmed -ne "" )
        {
            $firstToken = ( $trimmed -split '\s+' )[ 0 ]
            if ( $firstToken -ne "" ) { $items += $firstToken }
        }
    }
    return ( $items -join "," )
}

$ResolvedUrl = $ForgejoUrl
if ( $ResolvedUrl -eq "" -and $env:FORGEJO_URL ) { $ResolvedUrl = $env:FORGEJO_URL }
if ( $ResolvedUrl -eq "" ) { $ResolvedUrl = Read-LabLinkValue "url" }
if ( $ResolvedUrl -eq "" -and $configEnv.ContainsKey( "FORGEJO_HOST" ) -and $configEnv[ "FORGEJO_HOST" ] -ne "" )
{
    $ResolvedUrl = "http://" + $configEnv[ "FORGEJO_HOST" ] + ":" + $ForgejoHttpPort
}
if ( $ResolvedUrl -eq "" )
{
    Fail "the address of Forgejo is not known" "The lab link has none for this machine yet ($LabLinkRunnerDir\url: the lab has to approve this machine and allow it a runner), or pass -ForgejoUrl / set FORGEJO_URL."
}
$ResolvedUrl = $ResolvedUrl.TrimEnd( '/' )

$ResolvedLabels = $Labels
if ( $ResolvedLabels -eq "" -and $env:FORGEJO_RUNNER_WINDOWS_LABELS ) { $ResolvedLabels = $env:FORGEJO_RUNNER_WINDOWS_LABELS }
if ( $ResolvedLabels -eq "" ) { $ResolvedLabels = Read-LabLinkValue "labels" }
if ( $ResolvedLabels -eq "" ) { $ResolvedLabels = "gucef-windows:host" }

$HostName = $env:COMPUTERNAME.ToLowerInvariant()
$RunnerName = if ( $env:FORGEJO_RUNNER_WINDOWS_NAME ) { $env:FORGEJO_RUNNER_WINDOWS_NAME } else { "$HostName-windows" }
$Capacity = if ( $env:FORGEJO_RUNNER_WINDOWS_CAPACITY ) { $env:FORGEJO_RUNNER_WINDOWS_CAPACITY } else { "1" }
$BaseDir = if ( $env:FORGEJO_RUNNER_WINDOWS_DIR ) { $env:FORGEJO_RUNNER_WINDOWS_DIR } else { Join-Path $env:ProgramData "gucef-forgejo-runner" }
$InstallBinDir = Join-Path $env:ProgramFiles "gucef-forgejo-runner"
$ConfigFile = Join-Path $BaseDir "config.yml"
$RegistrationFile = Join-Path $BaseDir ".runner"
$StateFile = Join-Path $BaseDir ".registered"
$WorkDir = Join-Path $BaseDir "work"
$LogDir = Join-Path $BaseDir "logs"

# ---- prerequisites check (advisory for tools that jobs may use)
Write-Host "Checking the build tools"
foreach ( $tool in "git", "cmake", "node" )
{
    if ( $null -eq ( Get-Command $tool -ErrorAction SilentlyContinue ) )
    {
        Write-Host "NOTE: $tool is not on the PATH; CI jobs that need $tool will require it installed on the system PATH."
    }
}

# ---- locate forgejo-runner.exe
$RunnerBin = ""
$candidates = @()
if ( $Binary -ne "" ) { $candidates += $Binary }
if ( $env:FORGEJO_RUNNER_BIN ) { $candidates += $env:FORGEJO_RUNNER_BIN }
$candidates += ( Join-Path $InstallBinDir "forgejo-runner.exe" )
$cmd = Get-Command "forgejo-runner.exe" -ErrorAction SilentlyContinue
if ( $null -ne $cmd ) { $candidates += $cmd.Source }
$candidates += ( Join-Path $BaseDir "bin\forgejo-runner.exe" )

foreach ( $candidate in $candidates )
{
    if ( $candidate -ne "" -and ( Test-Path -LiteralPath $candidate -PathType Leaf ) )
    {
        $RunnerBin = ( Resolve-Path -LiteralPath $candidate ).Path
        break
    }
}

if ( $RunnerBin -eq "" )
{
    $goCmd = Get-Command "go" -ErrorAction SilentlyContinue
    if ( $null -ne $goCmd )
    {
        $binDir = Join-Path $BaseDir "bin"
        $major = ( $RunnerVersion -split '\.' )[ 0 ]
        Write-Host "Building forgejo-runner $RunnerVersion with Go"
        if ( $DryRun )
        {
            Write-Host "+ GOBIN=$binDir go install code.forgejo.org/forgejo/runner/v$major@v$RunnerVersion"
            $RunnerBin = Join-Path $binDir "forgejo-runner.exe"
        }
        else
        {
            New-Item -ItemType Directory -Force -Path $binDir | Out-Null
            $prevGoBin = $env:GOBIN
            $env:GOBIN = $binDir
            try
            {
                & $goCmd.Source install "code.forgejo.org/forgejo/runner/v$major@v$RunnerVersion"
                if ( $LASTEXITCODE -ne 0 ) { Fail "go install of forgejo-runner failed" }
            }
            finally
            {
                $env:GOBIN = $prevGoBin
            }
            $builtRunner = Join-Path $binDir "runner.exe"
            $targetRunner = Join-Path $binDir "forgejo-runner.exe"
            if ( Test-Path -LiteralPath $builtRunner ) { Move-Item -LiteralPath $builtRunner -Destination $targetRunner -Force }
            $RunnerBin = $targetRunner
        }
    }
    else
    {
        Fail "no forgejo-runner.exe executable found" "Pass -Binary FILE, set FORGEJO_RUNNER_BIN, or place forgejo-runner.exe in $InstallBinDir."
    }
}

if ( -not $DryRun )
{
    if ( -not ( Test-Path -LiteralPath $RunnerBin -PathType Leaf ) ) { Fail "$RunnerBin is not found" }
    $verOut = & $RunnerBin --version 2>$null | Select-Object -First 1
    Write-Host "Runner executable: $RunnerBin ($verOut)"
}

# ---- state directory and configuration
if ( -not $DryRun )
{
    Protect-Directory $BaseDir
    New-Item -ItemType Directory -Force -Path $WorkDir, $LogDir | Out-Null
}
else
{
    Write-Host "+ ensure protected directory $BaseDir"
}

$ConfigText = @"
log:
  level: info
runner:
  file: '$RegistrationFile'
  capacity: $Capacity
  timeout: 3h
cache:
  enabled: true
host:
  workdir_parent: '$WorkDir'
"@
$ConfigText = ( $ConfigText -replace "`r?`n", "`r`n" )

$ConfigChanged = $false
$OldConfig = ""
if ( Test-Path -LiteralPath $ConfigFile ) { $OldConfig = [System.IO.File]::ReadAllText( $ConfigFile ) }
if ( $OldConfig -ne $ConfigText )
{
    $ConfigChanged = $true
    if ( $DryRun )
    {
        Write-Host "+ write $ConfigFile"
    }
    else
    {
        [System.IO.File]::WriteAllText( $ConfigFile, $ConfigText, ( New-Object System.Text.UTF8Encoding( $false ) ) )
    }
}

# ---- registration (idempotent)
$WantedState = "$ResolvedUrl $RunnerName $ResolvedLabels"
$Registered = $false
if ( ( Test-Path -LiteralPath $RegistrationFile ) -and ( Test-Path -LiteralPath $StateFile ) )
{
    $ExistingState = ( Get-Content -LiteralPath $StateFile -Raw -ErrorAction SilentlyContinue ).Trim()
    if ( $ExistingState -eq $WantedState )
    {
        $Registered = $true
        Write-Host "Already registered with $ResolvedUrl as $RunnerName ($ResolvedLabels)"
    }
}

if ( -not $Registered )
{
    $Token = if ( $env:FORGEJO_RUNNER_TOKEN ) { $env:FORGEJO_RUNNER_TOKEN.Trim() } else { "" }
    if ( $Token -eq "" -and $TokenFile -ne "" -and ( Test-Path -LiteralPath $TokenFile ) )
    {
        $Token = ( Get-Content -LiteralPath $TokenFile -Raw -ErrorAction SilentlyContinue ).Trim()
    }
    if ( $Token -eq "" )
    {
        $labTokenFile = Join-Path $LabLinkRunnerDir "registration-token"
        if ( Test-Path -LiteralPath $labTokenFile )
        {
            $Token = ( Get-Content -LiteralPath $labTokenFile -Raw -ErrorAction SilentlyContinue ).Trim()
            if ( $Token -ne "" ) { Write-Host "Took the registration token from the lab link ($LabLinkRunnerDir)" }
        }
    }
    if ( $Token -eq "" -and -not $DryRun )
    {
        Fail "a registration token is needed" "The lab link has none for this machine yet (the lab has to approve this machine and hand out the solution forgejo), or pass -TokenFile FILE."
    }

    Write-Host "Registering with $ResolvedUrl as $RunnerName ($ResolvedLabels)"
    if ( $DryRun )
    {
        Write-Host "+ $RunnerBin register --no-interactive --instance $ResolvedUrl --token <token> --name $RunnerName --labels $ResolvedLabels --config $ConfigFile"
    }
    else
    {
        $existingTask = Get-ScheduledTask -TaskName $Service -ErrorAction SilentlyContinue
        if ( $null -ne $existingTask -and $existingTask.State -eq "Running" )
        {
            Stop-ScheduledTask -TaskName $Service -ErrorAction SilentlyContinue
        }
        $existingSvc = Get-Service -Name $Service -ErrorAction SilentlyContinue
        if ( $null -ne $existingSvc -and $existingSvc.Status -ne "Stopped" )
        {
            Stop-Service -Name $Service -Force -ErrorAction SilentlyContinue
            try { ( Get-Service -Name $Service ).WaitForStatus( "Stopped", ( New-TimeSpan -Seconds 60 ) ) } catch { }
        }
        Remove-Item -LiteralPath $RegistrationFile -Force -ErrorAction SilentlyContinue

        $regArgs = "register --no-interactive --instance " + ( Quote $ResolvedUrl ) + " --token " + ( Quote $Token ) +
                   " --name " + ( Quote $RunnerName ) + " --labels " + ( Quote $ResolvedLabels ) + " --config " + ( Quote $ConfigFile )
        if ( 0 -ne ( Invoke-Program $RunnerBin $regArgs $BaseDir ) )
        {
            Write-Host $script:LastOutput
            Fail "the registration failed" "Check the address, that the token is the one of the instance, and that this machine reaches $ResolvedUrl."
        }
        [System.IO.File]::WriteAllText( $StateFile, $WantedState + "`r`n", ( New-Object System.Text.UTF8Encoding( $false ) ) )
        & icacls.exe $RegistrationFile /inheritance:r /grant:r "${SystemSid}:F" "${AdministratorsSid}:F" /Q | Out-Null
        & icacls.exe $StateFile /inheritance:r /grant:r "${SystemSid}:F" "${AdministratorsSid}:F" /Q | Out-Null
    }
}

# ---- Windows scheduled task (runs forgejo-runner.exe daemon as SYSTEM at startup, since it is a console binary)
$RunnerLog = Join-Path $LogDir "runner.log"
$TaskCmd = ( Quote $RunnerBin ) + " daemon --config " + ( Quote $ConfigFile ) + " >> " + ( Quote $RunnerLog ) + " 2>&1"
$TaskArgs = '/c "' + $TaskCmd + '"'

if ( $DryRun )
{
    Write-Host "+ ensure scheduled task $Service (cmd.exe $TaskArgs)"
    exit 0
}

# remove any legacy SCM service from an earlier version
$legacySvc = Get-Service -Name $Service -ErrorAction SilentlyContinue
if ( $null -ne $legacySvc )
{
    if ( $legacySvc.Status -ne "Stopped" )
    {
        Stop-Service -Name $Service -Force -ErrorAction SilentlyContinue
        try { ( Get-Service -Name $Service ).WaitForStatus( "Stopped", ( New-TimeSpan -Seconds 30 ) ) } catch { }
    }
    Invoke-Sc "delete $Service" | Out-Null
}

$ServiceChanged = $false
$existingTask = Get-ScheduledTask -TaskName $Service -ErrorAction SilentlyContinue
if ( $null -eq $existingTask )
{
    $ServiceChanged = $true
}
else
{
    $curAction = $existingTask.Actions | Select-Object -First 1
    if ( $null -eq $curAction -or $curAction.Execute -ne "cmd.exe" -or $curAction.Arguments -ne $TaskArgs )
    {
        $ServiceChanged = $true
    }
}

if ( $ServiceChanged )
{
    $taskAction = New-ScheduledTaskAction -Execute "cmd.exe" -Argument $TaskArgs -WorkingDirectory $BaseDir
    $taskTrigger = New-ScheduledTaskTrigger -AtStartup
    $taskPrincipal = New-ScheduledTaskPrincipal -UserId "NT AUTHORITY\SYSTEM" -LogonType ServiceAccount -RunLevel Highest
    $taskSettings = New-ScheduledTaskSettingsSet -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries -StartWhenAvailable `
                        -ExecutionTimeLimit ( [TimeSpan]::Zero ) -RestartCount 999 -RestartInterval ( New-TimeSpan -Minutes 1 ) `
                        -MultipleInstances IgnoreNew
    Register-ScheduledTask -TaskName $Service -Action $taskAction -Trigger $taskTrigger -Principal $taskPrincipal -Settings $taskSettings -Force | Out-Null
}

if ( $NoStart )
{
    Write-Host "The scheduled task $Service is configured and not started (-NoStart)."
}
else
{
    $taskNow = Get-ScheduledTask -TaskName $Service
    if ( $taskNow.State -ne "Running" )
    {
        Start-ScheduledTask -TaskName $Service
    }
    elseif ( $ConfigChanged -or $ServiceChanged -or -not $Registered )
    {
        Stop-ScheduledTask -TaskName $Service -ErrorAction SilentlyContinue
        Start-Sleep -Seconds 2
        Start-ScheduledTask -TaskName $Service
    }
    Start-Sleep -Seconds 2
    $taskAfter = Get-ScheduledTask -TaskName $Service
    if ( $taskAfter.State -ne "Running" )
    {
        Fail "$Service does not run (state: $($taskAfter.State)). See $RunnerLog."
    }
    Write-Host "The runner $RunnerName runs as scheduled task $Service; log: $RunnerLog"
}
exit 0
