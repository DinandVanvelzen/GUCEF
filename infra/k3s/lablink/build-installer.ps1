# ---------------------------------------------------------------------------
# Makes the Windows setup program of gucefLabLink (gucefLabLink-<version>-setup.exe):
# builds gucefLabLink from this checkout, as install.ps1 does, and packs the
# program, its DLLs, install.ps1 and uninstall.ps1 with CPack and NSIS
# (windows-installer\CMakeLists.txt). The setup program is run as an
# administrator on the machines of the lab and installs the Windows service
# gucefLabLink, see README.md.
#
# Usage (a Developer PowerShell; an administrator is not needed):
#   .\build-installer.ps1 [-Prebuilt DIR] [-OutDir DIR] [-Version X.Y.Z] [-PatchingPrebuilt DIR] [-NoPatching] [-ReleaseKey FILE]
#                         [-ForgejoRunnerBin FILE] [-ForgejoRunnerVersion VER] [-NoRunner]
#   -Prebuilt DIR  pack the built files in DIR (gucefLabLink.exe and its DLLs,
#                  as a Windows build puts them in its bin directory) instead
#                  of building
#   -OutDir DIR    where the setup program goes; default:
#                  common\bin\lablink-windows-installer of this checkout
#   -Version X.Y.Z the version of the package; default: that of the program
#   -WithPatching  (default) build and include GUPPatchingService
#   -NoPatching    exclude GUPPatchingService from the setup program
#   -PatchingPrebuilt DIR  use prebuilt GUPPatchingService files in DIR (GUPPatchingService.exe, its DLLs and
#                  GUPPatchingService_bootstrap.ini) instead of building
#   -ReleaseKey FILE  the public key of the releases of the lab (the .pub file of PatchSetGenerator keygen)
#   -ForgejoRunnerBin FILE  path to forgejo-runner.exe (or directory containing it) to bundle; without it, the official
#                  Windows release of -ForgejoRunnerVersion is downloaded and cached
#   -ForgejoRunnerVersion VER  Forgejo runner version to download when -ForgejoRunnerBin is omitted (default: 13.2.1)
#   -NoRunner      exclude the Forgejo CI runner component from the setup program
# Needs cmake, and for building ninja and the compiler of Visual Studio, in the
# PATH. NSIS (makensis.exe, https://nsis.sourceforge.io, winget install
# NSIS.NSIS) makes the setup program; without it a ZIP is made.
# ---------------------------------------------------------------------------

param(
    [string] $Prebuilt = "",
    [string] $OutDir = "",
    [string] $Version = "",
    [switch] $WithPatching,
    [switch] $NoPatching,
    [string] $PatchingPrebuilt = "",
    [string] $ReleaseKey = "",
    [string] $ForgejoRunnerBin = "",
    [string] $ForgejoRunnerVersion = "13.2.1",
    [switch] $NoRunner
)

Set-StrictMode -Version 2.0
$ErrorActionPreference = "Stop"

$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$GucefRoot = Split-Path -Parent ( Split-Path -Parent ( Split-Path -Parent $ScriptDir ) )
$InstallerSource = Join-Path $ScriptDir "windows-installer"
$Work = Join-Path $env:LOCALAPPDATA "gucef-lablink-installer"
if ( $OutDir -eq "" ) { $OutDir = Join-Path $GucefRoot "common\bin\lablink-windows-installer" }

function Fail( [string] $message )
{
    Write-Host "ERROR: $message"
    exit 1
}

if ( $null -eq ( Get-Command "cmake" -ErrorAction SilentlyContinue ) ) { Fail "cmake is not in the PATH." }

if ( $Prebuilt -ne "" )
{
    $BinDir = ( Resolve-Path -LiteralPath $Prebuilt ).Path
}
else
{
    foreach ( $tool in "ninja", "cl" )
    {
        if ( $null -eq ( Get-Command $tool -ErrorAction SilentlyContinue ) )
        {
            Fail "$tool is not in the PATH: run this from a Developer PowerShell of Visual Studio, or give -Prebuilt DIR."
        }
    }
    $source = Join-Path $GucefRoot "projects\CMake\targets\GUCEF_exe_gucefLabLink"
    if ( -not ( Test-Path -LiteralPath $source ) ) { Fail "$source is not there: run this from a checkout, or give -Prebuilt DIR." }
    New-Item -ItemType Directory -Force -Path $Work | Out-Null
    $AppDir = Join-Path $Work "app"
    $buildLog = Join-Path $Work "build.log"
    Remove-Item -LiteralPath $buildLog -Force -ErrorAction SilentlyContinue
    Write-Host "Building gucefLabLink from $GucefRoot (log: $buildLog)"
    $prevPref = $ErrorActionPreference
    $ErrorActionPreference = "Continue"
    try
    {
        & cmake -S $source -B $AppDir -G Ninja "-DCMAKE_POLICY_VERSION_MINIMUM=3.5" -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON *>> $buildLog
        if ( $LASTEXITCODE -eq 0 ) { & cmake --build $AppDir *>> $buildLog }
    }
    finally
    {
        $ErrorActionPreference = $prevPref
    }
    if ( $LASTEXITCODE -ne 0 )
    {
        Select-String -LiteralPath $buildLog -Pattern "error" | Select-Object -First 20 | ForEach-Object { Write-Host $_.Line }
        Fail "the build failed, see $buildLog."
    }
    $BinDir = Join-Path $AppDir "bin"
}
if ( -not ( Test-Path -LiteralPath ( Join-Path $BinDir "gucefLabLink.exe" ) ) ) { Fail "$BinDir\gucefLabLink.exe is not there." }

# the update service (included by default unless -NoPatching is passed)
$PatchingDir = ""
if ( -not $NoPatching )
{
    if ( $PatchingPrebuilt -ne "" )
    {
        $PatchingDir = ( Resolve-Path -LiteralPath $PatchingPrebuilt ).Path
    }
    else
    {
        $patchingSource = Join-Path $GucefRoot "projects\CMake\targets\GUCEF_exe_GUPPatchingService"
        if ( -not ( Test-Path -LiteralPath $patchingSource ) ) { Fail "$patchingSource is not there: run this from a checkout, or give -PatchingPrebuilt DIR." }
    New-Item -ItemType Directory -Force -Path $Work | Out-Null
    $PatchingBuild = Join-Path $Work "patching"
    $patchingLog = Join-Path $Work "build-patching.log"
    Remove-Item -LiteralPath $patchingLog -Force -ErrorAction SilentlyContinue
    Write-Host "Building GUPPatchingService from $GucefRoot (log: $patchingLog)"
    $prevPref = $ErrorActionPreference
    $ErrorActionPreference = "Continue"
    try
    {
        & cmake -S $patchingSource -B $PatchingBuild -G Ninja "-DCMAKE_POLICY_VERSION_MINIMUM=3.5" -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON *>> $patchingLog
        if ( $LASTEXITCODE -eq 0 ) { & cmake --build $PatchingBuild *>> $patchingLog }
    }
    finally
    {
        $ErrorActionPreference = $prevPref
    }
        if ( $LASTEXITCODE -ne 0 )
        {
            Select-String -LiteralPath $patchingLog -Pattern "error" | Select-Object -First 20 | ForEach-Object { Write-Host $_.Line }
            Fail "the build of GUPPatchingService failed, see $patchingLog."
        }
        $PatchingDir = Join-Path $PatchingBuild "bin"
    }
}
if ( $PatchingDir -ne "" -and -not ( Test-Path -LiteralPath ( Join-Path $PatchingDir "GUPPatchingService.exe" ) ) ) { Fail "$PatchingDir\GUPPatchingService.exe is not there." }

# the Forgejo CI runner binary (included by default unless -NoRunner is passed)
function Test-PeExecutable( [string] $path )
{
    if ( -not ( Test-Path -LiteralPath $path -PathType Leaf ) ) { return $false }
    if ( ( Get-Item -LiteralPath $path ).Length -lt 65536 ) { return $false }
    $bytes = [System.IO.File]::ReadAllBytes( $path )
    return ( $bytes.Length -ge 2 -and $bytes[ 0 ] -eq 0x4D -and $bytes[ 1 ] -eq 0x5A )
}

$RunnerExe = ""
if ( -not $NoRunner )
{
    if ( $ForgejoRunnerBin -ne "" )
    {
        $resolved = ( Resolve-Path -LiteralPath $ForgejoRunnerBin ).Path
        if ( Test-Path -LiteralPath $resolved -PathType Container ) { $resolved = Join-Path $resolved "forgejo-runner.exe" }
        if ( -not ( Test-PeExecutable $resolved ) ) { Fail "$resolved is not a valid Windows executable." }
        $RunnerExe = $resolved
    }
    else
    {
        $onPath = Get-Command "forgejo-runner.exe" -ErrorAction SilentlyContinue
        if ( $null -ne $onPath -and ( Test-PeExecutable $onPath.Source ) )
        {
            $RunnerExe = $onPath.Source
        }
        else
        {
            $runnerArch = if ( $env:PROCESSOR_ARCHITECTURE -eq "ARM64" ) { "arm64" } else { "amd64" }
            $runnerCache = Join-Path $Work "forgejo-runner"
            New-Item -ItemType Directory -Force -Path $runnerCache | Out-Null
            $cachedExe = Join-Path $runnerCache "forgejo-runner-$ForgejoRunnerVersion-windows-$runnerArch.exe"
            if ( Test-PeExecutable $cachedExe )
            {
                $RunnerExe = $cachedExe
            }
            else
            {
                Remove-Item -LiteralPath $cachedExe -Force -ErrorAction SilentlyContinue
                $goExe = ""
                $goCmd = Get-Command "go" -ErrorAction SilentlyContinue
                if ( $null -ne $goCmd ) { $goExe = $goCmd.Source }
                elseif ( Test-Path -LiteralPath ( Join-Path $env:ProgramFiles "Go\bin\go.exe" ) -PathType Leaf )
                {
                    $goExe = Join-Path $env:ProgramFiles "Go\bin\go.exe"
                }
                else
                {
                    $portableGoRoot = Join-Path $Work "go"
                    $portableGoExe = Join-Path $portableGoRoot "bin\go.exe"
                    if ( -not ( Test-Path -LiteralPath $portableGoExe -PathType Leaf ) )
                    {
                        Write-Host "Fetching portable Go toolchain for windows/$runnerArch"
                        $releases = Invoke-RestMethod "https://go.dev/dl/?mode=json" -UseBasicParsing
                        $winZip = $releases[ 0 ].files | Where-Object { $_.os -eq "windows" -and $_.arch -eq $runnerArch -and $_.kind -eq "archive" } | Select-Object -First 1
                        if ( $null -eq $winZip ) { Fail "could not find a Go Windows $runnerArch archive on go.dev" }
                        $zipPath = Join-Path $Work $winZip.filename
                        Invoke-WebRequest -Uri ( "https://go.dev/dl/" + $winZip.filename ) -OutFile "$zipPath.tmp" -UseBasicParsing
                        $actualHash = ( Get-FileHash -Algorithm SHA256 -LiteralPath "$zipPath.tmp" ).Hash.ToLowerInvariant()
                        if ( $actualHash -ne $winZip.sha256.ToLowerInvariant() )
                        {
                            Remove-Item -LiteralPath "$zipPath.tmp" -Force -ErrorAction SilentlyContinue
                            Fail "SHA-256 mismatch for $($winZip.filename)"
                        }
                        Move-Item -LiteralPath "$zipPath.tmp" -Destination $zipPath -Force
                        if ( Test-Path -LiteralPath $portableGoRoot ) { Remove-Item -LiteralPath $portableGoRoot -Recurse -Force }
                        Expand-Archive -LiteralPath $zipPath -DestinationPath $Work -Force
                        Remove-Item -LiteralPath $zipPath -Force -ErrorAction SilentlyContinue
                    }
                    if ( Test-Path -LiteralPath $portableGoExe -PathType Leaf ) { $goExe = $portableGoExe }
                }

                if ( $goExe -eq "" ) { Fail "could not obtain Go to build forgejo-runner.exe. Pass -ForgejoRunnerBin FILE or -NoRunner." }

                $major = ( $ForgejoRunnerVersion -split '\.' )[ 0 ]
                Write-Host "Building forgejo-runner $ForgejoRunnerVersion (windows/$runnerArch) with Go"
                $goBin = Join-Path $runnerCache "gobin"
                New-Item -ItemType Directory -Force -Path $goBin | Out-Null
                $prevGoBin = $env:GOBIN; $prevCgo = $env:CGO_ENABLED; $prevOs = $env:GOOS; $prevArch = $env:GOARCH; $prevGoCache = $env:GOCACHE; $prevGoPath = $env:GOPATH
                $env:GOBIN = $goBin; $env:CGO_ENABLED = "0"; $env:GOOS = "windows"; $env:GOARCH = $runnerArch
                $env:GOCACHE = Join-Path $runnerCache "gocache"; $env:GOPATH = Join-Path $runnerCache "gopath"
                try
                {
                    & $goExe install "code.forgejo.org/forgejo/runner/v$major@v$ForgejoRunnerVersion"
                    if ( $LASTEXITCODE -ne 0 ) { Fail "go install of forgejo-runner $ForgejoRunnerVersion failed." }
                    $built = Join-Path $goBin "runner.exe"
                    if ( -not ( Test-Path -LiteralPath $built ) ) { $built = Join-Path $goBin "forgejo-runner.exe" }
                    if ( -not ( Test-PeExecutable $built ) ) { Fail "built forgejo-runner.exe is missing or invalid." }
                    Move-Item -LiteralPath $built -Destination $cachedExe -Force
                    $RunnerExe = $cachedExe
                }
                finally
                {
                    $env:GOBIN = $prevGoBin; $env:CGO_ENABLED = $prevCgo; $env:GOOS = $prevOs; $env:GOARCH = $prevArch; $env:GOCACHE = $prevGoCache; $env:GOPATH = $prevGoPath
                }
            }
        }
    }
}

New-Item -ItemType Directory -Force -Path $Work, $OutDir | Out-Null
$PackageDir = Join-Path $Work "package"
Remove-Item -LiteralPath $PackageDir -Recurse -Force -ErrorAction SilentlyContinue
$arguments = @( "-S", $InstallerSource, "-B", $PackageDir, "-G", "Ninja", "-DLABLINK_BIN_DIR=$BinDir" )
if ( $Version -ne "" ) { $arguments += "-DLABLINK_VERSION=$Version" }
if ( $PatchingDir -ne "" ) { $arguments += "-DPATCHING_BIN_DIR=$PatchingDir" }
if ( $ReleaseKey -ne "" ) { $arguments += "-DRELEASE_PUBLIC_KEY=$( ( Resolve-Path -LiteralPath $ReleaseKey ).Path )" }
if ( $NoRunner )
{
    $arguments += "-DWITH_RUNNER=OFF"
}
else
{
    $arguments += "-DWITH_RUNNER=ON"
    if ( $RunnerExe -ne "" ) { $arguments += "-DFORGEJO_RUNNER_BIN=$RunnerExe" }
}
& cmake @arguments
if ( $LASTEXITCODE -ne 0 ) { Fail "the installer project could not be configured." }
& cpack --config ( Join-Path $PackageDir "CPackConfig.cmake" ) -B $OutDir
if ( $LASTEXITCODE -ne 0 ) { Fail "cpack failed." }

Write-Host ""
Write-Host "Made:"
Get-ChildItem -LiteralPath $OutDir -Filter "gucefLabLink-*" -File | Sort-Object LastWriteTime -Descending | Select-Object -First 2 | ForEach-Object { Write-Host ( "  " + $_.FullName ) }
Write-Host "Run the setup program as an administrator on the machine; /SECRET=<lab secret> links it without approval on the cluster."
exit 0
