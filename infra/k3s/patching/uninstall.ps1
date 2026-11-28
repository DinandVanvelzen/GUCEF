# ---------------------------------------------------------------------------
# Removes the service gup-patching from this Windows machine: the service, %ProgramFiles%\gup-patching and the settings. The
# products it updated stay as they are. %ProgramData%\gup-patching (the pairing with the hub, the log) is kept unless -Purge.
# NOT TESTED on Windows.
#
# Usage (an elevated PowerShell): .\uninstall.ps1 [-Purge]
# ---------------------------------------------------------------------------

param( [switch] $Purge )
Set-StrictMode -Version 2.0
$Service = "gup-patching"
$principal = New-Object Security.Principal.WindowsPrincipal( [Security.Principal.WindowsIdentity]::GetCurrent() )
if ( -not $principal.IsInRole( [Security.Principal.WindowsBuiltInRole]::Administrator ) ) { Write-Host "ERROR: run this from an elevated PowerShell."; exit 1 }
if ( $null -ne ( Get-Service -Name $Service -ErrorAction SilentlyContinue ) )
{
    Stop-Service -Name $Service -ErrorAction SilentlyContinue
    & sc.exe delete $Service | Out-Null
}
Remove-Item -LiteralPath ( Join-Path $env:ProgramFiles "gup-patching" ) -Recurse -Force -ErrorAction SilentlyContinue
$StateDir = Join-Path $env:ProgramData "gup-patching"
if ( $Purge ) { Remove-Item -LiteralPath $StateDir -Recurse -Force -ErrorAction SilentlyContinue; Write-Host "Removed $StateDir." }
else { Write-Host "Kept $StateDir (the pairing with the hub, the log). -Purge removes it." }
Write-Host "Removed the service $Service."
exit 0
