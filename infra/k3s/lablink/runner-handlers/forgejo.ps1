# ---------------------------------------------------------------------------
# Runner handler of the solution "forgejo": sets up the Forgejo Actions build
# runner of this Windows machine (forgejo-runner\setup.ps1).
#
# Called by runner-sync.ps1 for every solution the lab gives this machine,
# with GUCEF_LAB_RUNNER_DIR=<mcp dir>\runner\<name>.
# ---------------------------------------------------------------------------

Set-StrictMode -Version 2.0
$ErrorActionPreference = "Stop"

$HandlerDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$ParentDir = Split-Path -Parent $HandlerDir

$setupScript = Join-Path $ParentDir "forgejo-runner\setup.ps1"
if ( -not ( Test-Path -LiteralPath $setupScript -PathType Leaf ) )
{
    $k3sDir = Split-Path -Parent $ParentDir
    $setupScript = Join-Path $k3sDir "forgejo\runner\windows\setup.ps1"
}
if ( -not ( Test-Path -LiteralPath $setupScript -PathType Leaf ) )
{
    Write-Host "ERROR: forgejo runner setup.ps1 not found"
    exit 1
}

$env:GUCEF_LAB_RUNNER_SOLUTION = "forgejo"
& powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File $setupScript @args
exit $LASTEXITCODE
