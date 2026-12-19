# ---------------------------------------------------------------------------
# Sets up the build runners of this Windows machine from what gucefLabLink got
# from the lab: one per CI solution (0 to N: forgejo, jenkins, ...) that the
# lab gives this machine. Run by the scheduled task gucef-lablink-runner-sync
# (install.ps1 -WithRunner) every ten minutes, and by install.ps1. Idempotent
# and quiet: while the lab has no runner configuration for this machine (not
# approved yet, or not allowed) there is nothing to do, and once a runner is
# set up the run changes nothing.
#
# For every name in <mcp dir>\runner\solutions the handler
# runner-handlers\<name>.ps1 is called (%ProgramData%\gucef-lablink\runner-handlers
# first, then the one next to this script) with the directory of the solution
# in GUCEF_LAB_RUNNER_DIR.
#
# Usage: .\runner-sync.ps1 [handler arguments...]
# ---------------------------------------------------------------------------

Set-StrictMode -Version 2.0
$ErrorActionPreference = "Stop"

$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$StateDir = if ( $env:GUCEF_LAB_STATE ) { $env:GUCEF_LAB_STATE } else { Join-Path $env:ProgramData "gucef-lablink" }
$McpDir = if ( $env:GUCEF_LAB_MCP ) { $env:GUCEF_LAB_MCP } else { Join-Path $env:ProgramData "gucef-mcp" }
$RunnerConf = Join-Path $StateDir "runner.conf"

$WithRunner = $false
$ForgejoUrl = ""
$RunnerLabels = ""
$ForgejoRunnerBin = ""
if ( Test-Path -LiteralPath $RunnerConf )
{
    foreach ( $line in Get-Content -LiteralPath $RunnerConf )
    {
        $text = $line.Trim()
        if ( $text -eq "" -or $text.StartsWith( "#" ) ) { continue }
        if ( $text -match '^([A-Z_][A-Z0-9_]*)=(.*)$' )
        {
            $key = $Matches[ 1 ]
            $val = $Matches[ 2 ].Trim()
            switch ( $key )
            {
                "K_WITH_RUNNER" { $WithRunner = ( $val -eq "true" ) }
                "K_FORGEJO_URL" { $ForgejoUrl = $val }
                "K_RUNNER_LABELS" { $RunnerLabels = $val }
                "K_FORGEJO_RUNNER_BIN" { $ForgejoRunnerBin = $val }
            }
        }
    }
}
if ( $env:K_WITH_RUNNER -eq "true" ) { $WithRunner = $true }
if ( -not $WithRunner ) { exit 0 }

$SolutionsFile = Join-Path $McpDir "runner\solutions"
if ( -not ( Test-Path -LiteralPath $SolutionsFile ) -or ( Get-Item -LiteralPath $SolutionsFile ).Length -eq 0 )
{
    Write-Host "The lab has no runner configuration for this machine yet ($McpDir\runner): waiting for the lab link"
    exit 0
}

$env:GUCEF_LAB_MCP = $McpDir
$status = 0
foreach ( $raw in Get-Content -LiteralPath $SolutionsFile )
{
    $name = $raw.Trim()
    if ( $name -eq "" -or $name -notmatch '^[A-Za-z0-9_-]+$' ) { continue }
    $handler = ""
    foreach ( $dir in ( Join-Path $StateDir "runner-handlers" ), ( Join-Path $ScriptDir "runner-handlers" ) )
    {
        $candidate = Join-Path $dir "$name.ps1"
        if ( Test-Path -LiteralPath $candidate -PathType Leaf ) { $handler = $candidate; break }
    }
    if ( $handler -eq "" )
    {
        Write-Host "The lab gives this machine a runner of $name; there is no handler runner-handlers\$name.ps1 for it: skipped"
        continue
    }
    Write-Host "== $name"
    $env:GUCEF_LAB_RUNNER_DIR = Join-Path $McpDir "runner\$name"
    $handlerArgs = @() + $args
    if ( $name -eq "forgejo" )
    {
        if ( $ForgejoUrl -ne "" ) { $env:FORGEJO_URL = $ForgejoUrl }
        if ( $RunnerLabels -ne "" ) { $env:FORGEJO_RUNNER_WINDOWS_LABELS = $RunnerLabels }
        if ( $ForgejoRunnerBin -ne "" ) { $env:FORGEJO_RUNNER_BIN = $ForgejoRunnerBin }
    }
    & powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File $handler @handlerArgs
    if ( $LASTEXITCODE -ne 0 ) { $status = 1 }
}
exit $status
