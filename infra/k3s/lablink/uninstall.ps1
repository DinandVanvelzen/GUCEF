# ---------------------------------------------------------------------------
# Removes the Windows service gucefLabLink from this machine, the counterpart
# of uninstall.sh on Linux: the service, the installed versions in
# %ProgramFiles%\gucef-lablink, the firewall rules of install.ps1 (group
# gucef-lab) and its build directory. %ProgramData%\gucef-lablink (the lab
# secret, the identity of the machine, lablink.conf and the logs) is kept
# unless -Purge is passed.
#
# Usage (an elevated PowerShell): .\uninstall.ps1 [-Purge]
# ---------------------------------------------------------------------------

param(
    [switch] $Purge
)

Set-StrictMode -Version 2.0
$ErrorActionPreference = "Stop"

$Service = "gucefLabLink"
$StateDir = Join-Path $env:ProgramData "gucef-lablink"
$BuildDir = Join-Path $env:ProgramData "gucef-lablink-build"
$InstallRoot = Join-Path $env:ProgramFiles "gucef-lablink"
$FirewallGroup = "gucef-lab"

$principal = New-Object Security.Principal.WindowsPrincipal( [Security.Principal.WindowsIdentity]::GetCurrent() )
if ( -not $principal.IsInRole( [Security.Principal.WindowsBuiltInRole]::Administrator ) )
{
    Write-Host "ERROR: run this from an elevated PowerShell (Run as administrator)."
    exit 1
}

$existing = Get-Service -Name $Service -ErrorAction SilentlyContinue
if ( $null -ne $existing )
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
}
# remove the runner sync scheduled task and the Forgejo runner service, if installed
if ( $null -ne ( Get-ScheduledTask -TaskName "gucef-lablink-runner-sync" -ErrorAction SilentlyContinue ) )
{
    Unregister-ScheduledTask -TaskName "gucef-lablink-runner-sync" -Confirm:$false
    Write-Host "Removed scheduled task gucef-lablink-runner-sync."
}
$RunnerUninstall = Join-Path ( Split-Path -Parent $MyInvocation.MyCommand.Path ) "forgejo-runner\uninstall.ps1"
if ( -not ( Test-Path -LiteralPath $RunnerUninstall ) ) { $RunnerUninstall = Join-Path $InstallRoot "current\scripts\forgejo-runner\uninstall.ps1" }
if ( -not ( Test-Path -LiteralPath $RunnerUninstall ) ) { $RunnerUninstall = Join-Path ( Split-Path -Parent ( Split-Path -Parent $MyInvocation.MyCommand.Path ) ) "forgejo\runner\windows\uninstall.ps1" }
if ( ( Test-Path -LiteralPath $RunnerUninstall ) -and ( ( $null -ne ( Get-ScheduledTask -TaskName "gucef-forgejo-runner" -ErrorAction SilentlyContinue ) ) -or ( $null -ne ( Get-Service -Name "gucef-forgejo-runner" -ErrorAction SilentlyContinue ) ) -or $Purge ) )
{
    if ( $Purge ) { & powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File $RunnerUninstall -Purge }
    else { & powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File $RunnerUninstall }
}

Get-NetFirewallRule -Group $FirewallGroup -ErrorAction SilentlyContinue | Remove-NetFirewallRule
$current = Join-Path $InstallRoot "current"
if ( Test-Path -LiteralPath $current ) { ( Get-Item -LiteralPath $current ).Delete() }
foreach ( $directory in $InstallRoot, $BuildDir )
{
    if ( Test-Path -LiteralPath $directory ) { Remove-Item -LiteralPath $directory -Recurse -Force }
}
Write-Host "Removed the service $Service."

# the update service, when it was set up with this one
$PatchingUninstall = Join-Path ( Split-Path -Parent $MyInvocation.MyCommand.Path ) "patching\uninstall.ps1"
if ( -not ( Test-Path -LiteralPath $PatchingUninstall ) ) { $PatchingUninstall = Join-Path ( Split-Path -Parent ( Split-Path -Parent $MyInvocation.MyCommand.Path ) ) "patching\uninstall.ps1" }
if ( ( Test-Path -LiteralPath $PatchingUninstall ) -and ( $null -ne ( Get-Service -Name "gup-patching" -ErrorAction SilentlyContinue ) ) )
{
    if ( $Purge ) { & powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File $PatchingUninstall -Purge } else { & powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File $PatchingUninstall }
}

if ( $Purge )
{
    if ( Test-Path -LiteralPath $StateDir ) { Remove-Item -LiteralPath $StateDir -Recurse -Force }
    Write-Host "Removed $StateDir."
}
else
{
    Write-Host "Kept $StateDir (lab secret, identity, lablink.conf, logs). -Purge removes it."
}
exit 0
