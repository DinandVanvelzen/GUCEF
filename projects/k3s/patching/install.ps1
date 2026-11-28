# ---------------------------------------------------------------------------
# Installs the update service GUPPatchingService on this Windows machine and runs it as the Windows service gup-patching,
# the counterpart of install.sh of this directory (see README.md there): the lab products installed on the machine
# (gucefLabLink, as the Windows service gucefLabLink) and the update service itself are updated from signed releases that
# the hub of the lab pushes.
#
#   - the files: the program in %ProgramFiles%\gup-patching\<version>, reached through the junction current; the settings
#     %ProgramData%\gup-patching\GUPPatchingService.json, made from what is installed on this machine (the same settings
#     as settings.sh makes on Linux: a target per product, force push accepted, the section Hub on and waiting for the
#     pairing that gucefLabLink makes by itself once the machine is approved); the public key of the releases in
#     %ProgramData%\gup-patching\release-keys.txt
#   - the state directory %ProgramData%\gup-patching (the credentials of the pairing with the hub, the log): only SYSTEM and
#     the Administrators
#   - the service: automatic start, restarted when it fails, registered with sc.exe; the settings and the plugin list reach it
#     through its command line and, in case the service control manager does not deliver that, through the environment the
#     service control manager gives the service (GUP_CONFIG_PATH, GUP_BOOTSTRAP_CONFIG_PATH)
#
# NOT TESTED on Windows: this script and everything it starts has been written without a Windows toolchain at hand (see
# the section Windows of projects/k3s/lablink/README.md for what that means).
#
# Usage (an elevated PowerShell; normally run by lablink\install.ps1 or the setup program):
#   .\install.ps1 -Prebuilt DIR [-ReleaseKey FILE] [-Upgrade] [-Channel stable] [-Policy downloadOnly] [-RegenerateSettings]
#   -Prebuilt DIR    GUPPatchingService.exe, its DLLs and the plugin list (GUPPatchingService_bootstrap.ini), as a Windows build
#                    puts them in its bin directory
#   -ReleaseKey FILE the public key (64 hex digits) the releases are checked against; added to release-keys.txt
#   -Upgrade         only when the service is installed already: install the new files, keep the settings
#   -Channel         the channel of the releases; the platform and architecture are added: stable-windows-amd64
#   -Policy          manual, downloadOnly (default: a release is staged, the hub orders its apply) or automatic
# ---------------------------------------------------------------------------

param(
    [Parameter( Mandatory = $true )] [string] $Prebuilt,
    [string] $ReleaseKey = "",
    [switch] $Upgrade,
    [string] $Channel = "stable",
    [string] $Policy = "downloadOnly",
    [switch] $RegenerateSettings
)

Set-StrictMode -Version 2.0
$ErrorActionPreference = "Stop"

$Service = "gup-patching"
$InstallRoot = Join-Path $env:ProgramFiles "gup-patching"
$StateDir = Join-Path $env:ProgramData "gup-patching"
$ConfigFile = Join-Path $StateDir "GUPPatchingService.json"
$KeysFile = Join-Path $StateDir "release-keys.txt"
$LogFile = Join-Path $StateDir "logs\GUPPatchingService.log"
$KeepVersions = 3
$SystemSid = "*S-1-5-18"
$AdministratorsSid = "*S-1-5-32-544"
$HealthPort = 47820

function Fail( [string] $message )
{
    Write-Host "ERROR: $message"
    exit 1
}

function Get-DirectoryVersion( [string] $path )
{
    $root = ( Resolve-Path -LiteralPath $path ).Path.TrimEnd( '\' )
    $lines = Get-ChildItem -LiteralPath $root -Recurse -File | Sort-Object FullName | ForEach-Object {
        ( Get-FileHash -Algorithm SHA256 -LiteralPath $_.FullName ).Hash + "  " + $_.FullName.Substring( $root.Length + 1 )
    }
    $sha = [System.Security.Cryptography.SHA256]::Create()
    $digest = $sha.ComputeHash( [System.Text.Encoding]::UTF8.GetBytes( ( $lines -join "`n" ) ) )
    return ( -join ( $digest | ForEach-Object { $_.ToString( "x2" ) } ) ).Substring( 0, 12 )
}

function Invoke-Sc( [string] $arguments )
{
    $process = Start-Process -FilePath "sc.exe" -ArgumentList $arguments -Wait -PassThru -NoNewWindow
    return $process.ExitCode
}

# The settings of the update service of this machine, as settings.sh makes them on Linux: the same sections and values
function New-PatchingSettings
{
    $arch = "amd64"
    if ( $env:PROCESSOR_ARCHITECTURE -eq "ARM64" ) { $arch = "arm64" }
    $channelName = "$Channel-windows-$arch"
    $repositories = @()
    $targets = @()

    $labInstall = Join-Path $env:ProgramFiles "gucef-lablink"
    if ( Test-Path -LiteralPath ( Join-Path $labInstall "current" ) )
    {
        $repositories += [ordered] @{ id = "hub-lablink"; source = "hubShare"; product = "gucef-lablink"; channel = $channelName; trustedKeysFile = "config/release-keys.txt"; refreshIntervalMs = 60000 }
        $targets += [ordered] @{ id = "lablink"; product = "gucef-lablink"; installPath = $labInstall; repositories = @( "hub-lablink" ); kind = "service"; serviceName = "gucefLabLink";
                                 policy = $Policy; forcePush = "accept"; healthType = "process"; healthParams = [ordered] @{ minimumRunningMs = "10000" }; healthSettleMs = 10000; healthTimeoutMs = 120000 }
    }
    $repositories += [ordered] @{ id = "hub-self"; source = "hubShare"; product = "GUPPatchingService"; channel = $channelName; trustedKeysFile = "config/release-keys.txt"; refreshIntervalMs = 60000 }
    $targets += [ordered] @{ id = "self"; product = "GUPPatchingService"; installPath = $InstallRoot; repositories = @( "hub-self" ); kind = "service"; serviceName = $Service; selfUpdate = $true;
                             policy = $Policy; forcePush = "accept"; healthType = "external";
                             healthParams = [ordered] @{ url = "http://127.0.0.1:$HealthPort/health/ready"; expectedStatus = "200"; timeout = "3000" }; healthSettleMs = 5000; healthTimeoutMs = 120000 }

    $section = [ordered] @{
        pulseIntervalMs = 100
        shutdownApplyWaitMs = 60000
        Repositories = $repositories
        Targets = $targets
        ServiceControl = [ordered] @{ command = ""; scope = "system" }
        SelfUpdate = [ordered] @{ launchCommand = "none"; launchOptions = @(); copyToHelperDirectory = $true; keepCopies = 1 }
        Health = [ordered] @{ httpEnabled = $true; bindAddress = "127.0.0.1"; port = $HealthPort; checkDetails = "automatic" }
        Hub = [ordered] @{ enabled = $true; discovery = "mdns"; addresses = @(); key = ""; credentialDirectory = ( Join-Path $StateDir "credentials" ); name = $env:COMPUTERNAME.ToLowerInvariant() }
        Logging = [ordered] @{ logFile = $LogFile; minimalLogLevel = 1; maxRolloverFiles = 10 }
    }
    return [ordered] @{ GUPPatchingService = $section }
}

# Owner the Administrators, access for SYSTEM and the Administrators only
function Protect-Directory( [string] $path )
{
    New-Item -ItemType Directory -Force -Path $path | Out-Null
    & icacls.exe $path /inheritance:r /grant:r "${SystemSid}:(OI)(CI)F" "${AdministratorsSid}:(OI)(CI)F" /Q | Out-Null
    if ( $LASTEXITCODE -ne 0 ) { Fail "the access of $path cannot be limited to SYSTEM and the Administrators" }
    & icacls.exe $path /setowner $AdministratorsSid /Q | Out-Null
}

$principal = New-Object Security.Principal.WindowsPrincipal( [Security.Principal.WindowsIdentity]::GetCurrent() )
if ( -not $principal.IsInRole( [Security.Principal.WindowsBuiltInRole]::Administrator ) )
{
    Fail "run this from an elevated PowerShell (Run as administrator): it installs a Windows service."
}
$existing = Get-Service -Name $Service -ErrorAction SilentlyContinue
if ( $Upgrade -and ( $null -eq $existing -or -not ( Test-Path -LiteralPath $ConfigFile ) ) ) { exit 0 }
if ( -not ( Test-Path -LiteralPath ( Join-Path $Prebuilt "GUPPatchingService.exe" ) ) ) { Fail "$Prebuilt\GUPPatchingService.exe is not there." }

# ---- the files: a version directory and the junction current ----
$Stage = Join-Path $InstallRoot ( ".stage." + [Guid]::NewGuid().ToString( "N" ).Substring( 0, 8 ) )
New-Item -ItemType Directory -Force -Path $InstallRoot, $Stage | Out-Null
try
{
    Copy-Item -Path ( Join-Path $Prebuilt "*" ) -Destination $Stage -Recurse -Force
    $Version = Get-DirectoryVersion $Stage
    $Current = Join-Path $InstallRoot "current"
    $CurrentVersion = ""
    $ownRelease = $false
    if ( Test-Path -LiteralPath $Current )
    {
        $item = Get-Item -LiteralPath $Current
        if ( $null -ne $item.Target ) { $CurrentVersion = Split-Path -Leaf ( [string] $item.Target ) } else { $ownRelease = $true }
    }
    if ( $Version -eq $CurrentVersion )
    {
        Write-Host "Version $Version is installed already."
    }
    elseif ( $ownRelease )
    {
        # the update service has put a release of its own there: it is newer than a package unless the operator says otherwise
        Write-Host "The update service runs a release of its own in $Current: the package is not installed over it."
    }
    else
    {
        $VersionDir = Join-Path $InstallRoot $Version
        if ( Test-Path -LiteralPath $VersionDir ) { Remove-Item -LiteralPath $VersionDir -Recurse -Force }
        Move-Item -LiteralPath $Stage -Destination $VersionDir
        if ( Test-Path -LiteralPath $Current ) { ( Get-Item -LiteralPath $Current ).Delete() }
        New-Item -ItemType Junction -Path $Current -Target $VersionDir | Out-Null
        Write-Host "Installed version $Version in $VersionDir"
        Get-ChildItem -LiteralPath $InstallRoot -Directory | Where-Object { $_.Name -ne "current" -and -not $_.Name.StartsWith( "." ) -and $_.Name -ne $Version } |
            Sort-Object LastWriteTime -Descending | Select-Object -Skip ( $KeepVersions - 1 ) | Remove-Item -Recurse -Force -ErrorAction SilentlyContinue
    }
}
finally
{
    if ( Test-Path -LiteralPath $Stage ) { Remove-Item -LiteralPath $Stage -Recurse -Force -ErrorAction SilentlyContinue }
}
$Program = Join-Path $InstallRoot "current\GUPPatchingService.exe"
$Bootstrap = Join-Path $InstallRoot "current\GUPPatchingService_bootstrap.ini"

# ---- the state directory, the key and the settings ----
Protect-Directory $StateDir
New-Item -ItemType Directory -Force -Path ( Join-Path $StateDir "logs" ), ( Join-Path $StateDir "credentials" ) | Out-Null
$keyProblem = ""
if ( $ReleaseKey -ne "" -and ( Test-Path -LiteralPath $ReleaseKey ) )
{
    $keys = @( Get-Content -LiteralPath $ReleaseKey | ForEach-Object { $_.Trim().ToLowerInvariant() } | Where-Object { $_ -match '^[0-9a-f]{64}$' } )
    $known = @()
    if ( Test-Path -LiteralPath $KeysFile ) { $known = @( Get-Content -LiteralPath $KeysFile | ForEach-Object { $_.Trim() } | Where-Object { $_ -match '^[0-9a-f]{64}$' } ) }
    $all = @( $known + $keys | Select-Object -Unique )
    if ( $all.Count -gt 0 ) { [System.IO.File]::WriteAllText( $KeysFile, ( "# the public keys of the releases of this lab`r`n" + ( $all -join "`r`n" ) + "`r`n" ), ( New-Object System.Text.UTF8Encoding( $false ) ) ) }
}
if ( -not ( Test-Path -LiteralPath $KeysFile ) ) { $keyProblem = "there is no public key of the releases (-ReleaseKey FILE)" }

if ( -not ( Test-Path -LiteralPath $ConfigFile ) -or $RegenerateSettings )
{
    $new = New-PatchingSettings
    if ( ( Test-Path -LiteralPath $ConfigFile ) -and $RegenerateSettings )
    {
        # the pairing with the hub is in the section Hub: it stays
        $old = Get-Content -LiteralPath $ConfigFile -Raw | ConvertFrom-Json
        if ( $null -ne $old.GUPPatchingService.Hub ) { $new.GUPPatchingService.Hub = $old.GUPPatchingService.Hub }
        Copy-Item -LiteralPath $ConfigFile -Destination "$ConfigFile.old" -Force
    }
    [System.IO.File]::WriteAllText( $ConfigFile, ( $new | ConvertTo-Json -Depth 10 ), ( New-Object System.Text.UTF8Encoding( $false ) ) )
    Write-Host "Settings: $ConfigFile"
}
& icacls.exe $ConfigFile /inheritance:r /grant:r "${SystemSid}:F" "${AdministratorsSid}:F" /Q | Out-Null

# ---- the service ----
$BinPath = '"' + $Program + '" configPath="' + $ConfigFile + '" bootstrapConfigPath="' + $Bootstrap + '"'
$ScBinPath = '"' + $BinPath.Replace( '"', '\"' ) + '"'
$ServiceChanged = $false
if ( $null -eq $existing )
{
    if ( 0 -ne ( Invoke-Sc "create $Service binPath= $ScBinPath start= auto DisplayName= `"GUCEF update service`"" ) ) { Fail "the service $Service could not be made." }
    $ServiceChanged = $true
}
else
{
    $registered = ( Get-ItemProperty -LiteralPath "HKLM:\SYSTEM\CurrentControlSet\Services\$Service" -Name ImagePath ).ImagePath
    if ( $registered -ne $BinPath )
    {
        if ( 0 -ne ( Invoke-Sc "config $Service binPath= $ScBinPath start= auto" ) ) { Fail "the service $Service could not be changed." }
        $ServiceChanged = $true
    }
}
# the environment the service control manager gives the service: where its settings are, whether or not it gets arguments
Set-ItemProperty -LiteralPath "HKLM:\SYSTEM\CurrentControlSet\Services\$Service" -Name Environment -Type MultiString -Value @( "GUP_CONFIG_PATH=$ConfigFile", "GUP_BOOTSTRAP_CONFIG_PATH=$Bootstrap" )
Invoke-Sc "description $Service `"Updates the lab products from the signed releases of the hub (tools/GUPPatchingService)`"" | Out-Null
Invoke-Sc "failure $Service reset= 86400 actions= restart/10000/restart/30000/restart/60000" | Out-Null
Invoke-Sc "failureflag $Service 1" | Out-Null

if ( $keyProblem -ne "" )
{
    Write-Host "NOTE: $keyProblem. The service is not started until $KeysFile holds the public key of the releases."
    exit 0
}
$svc = Get-Service -Name $Service
if ( $svc.Status -ne "Running" ) { Start-Service -Name $Service }
elseif ( $ServiceChanged -or $Version -ne $CurrentVersion ) { Restart-Service -Name $Service }
try { ( Get-Service -Name $Service ).WaitForStatus( "Running", ( New-TimeSpan -Seconds 60 ) ) }
catch { Fail "$Service does not run. See $LogFile and the System event log (source Service Control Manager)." }
Write-Host "gup-patching runs: it updates the lab products from the hub of the lab."
exit 0
