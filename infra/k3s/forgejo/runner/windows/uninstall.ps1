# ---------------------------------------------------------------------------
# Removes the Forgejo Actions runner on this Windows machine that
# forgejo/runner/windows/setup.ps1 installed: stops and deletes the Windows
# service gucef-forgejo-runner. The registration and work directory in
# %ProgramData%\gucef-forgejo-runner stay unless -Purge is passed.
#
# Usage (an elevated PowerShell): .\uninstall.ps1 [-Purge] [-DryRun]
# ---------------------------------------------------------------------------

param(
    [switch] $Purge,
    [switch] $DryRun
)

Set-StrictMode -Version 2.0
$ErrorActionPreference = "Stop"

$Service = "gucef-forgejo-runner"
$BaseDir = if ( $env:FORGEJO_RUNNER_WINDOWS_DIR ) { $env:FORGEJO_RUNNER_WINDOWS_DIR } else { Join-Path $env:ProgramData "gucef-forgejo-runner" }
$InstallBinDir = Join-Path $env:ProgramFiles "gucef-forgejo-runner"

$principal = New-Object Security.Principal.WindowsPrincipal( [Security.Principal.WindowsIdentity]::GetCurrent() )
if ( -not $principal.IsInRole( [Security.Principal.WindowsBuiltInRole]::Administrator ) )
{
    Write-Host "ERROR: run this from an elevated PowerShell (Run as administrator)."
    exit 1
}

$existingTask = Get-ScheduledTask -TaskName $Service -ErrorAction SilentlyContinue
if ( $null -ne $existingTask )
{
    if ( $DryRun )
    {
        Write-Host "+ stop and unregister scheduled task $Service"
    }
    else
    {
        if ( $existingTask.State -eq "Running" )
        {
            Stop-ScheduledTask -TaskName $Service -ErrorAction SilentlyContinue
        }
        Unregister-ScheduledTask -TaskName $Service -Confirm:$false
        Write-Host "Removed scheduled task $Service."
    }
}

$existing = Get-Service -Name $Service -ErrorAction SilentlyContinue
if ( $null -ne $existing )
{
    if ( $DryRun )
    {
        Write-Host "+ stop and delete service $Service"
    }
    else
    {
        if ( $existing.Status -ne "Stopped" )
        {
            Stop-Service -Name $Service -Force -ErrorAction SilentlyContinue
            try { ( Get-Service -Name $Service ).WaitForStatus( "Stopped", ( New-TimeSpan -Seconds 60 ) ) } catch { }
        }
        & sc.exe delete $Service | Out-Null
        if ( $LASTEXITCODE -ne 0 )
        {
            Write-Host "ERROR: the service $Service could not be removed (sc.exe delete: $LASTEXITCODE)."
            exit 1
        }
        Write-Host "Removed the service $Service."
    }
}

if ( $Purge )
{
    foreach ( $dir in $BaseDir, $InstallBinDir )
    {
        if ( Test-Path -LiteralPath $dir )
        {
            if ( $DryRun ) { Write-Host "+ remove $dir" }
            else { Remove-Item -LiteralPath $dir -Recurse -Force }
        }
    }
    if ( -not $DryRun ) { Write-Host "Removed $BaseDir and $InstallBinDir." }
}
else
{
    Write-Host "Kept $BaseDir (registration, work directory). -Purge removes it."
}
exit 0
