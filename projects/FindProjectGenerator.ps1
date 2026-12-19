$ErrorActionPreference = 'Stop'

function Get-PeMachine($path) {
    try {
        $stream = [System.IO.File]::Open($path, 'Open', 'Read', 'ReadWrite')
        try {
            $reader = New-Object System.IO.BinaryReader($stream)
            if ($stream.Length -lt 64 -or $reader.ReadUInt16() -ne 0x5a4d) { throw 'Invalid DOS header' }
            $stream.Position = 0x3c
            $offset = $reader.ReadUInt32()
            if ($offset -gt ($stream.Length - 6)) { throw 'Invalid PE header offset' }
            $stream.Position = $offset
            if ($reader.ReadUInt32() -ne 0x00004550) { throw 'Invalid PE signature' }
            return $reader.ReadUInt16()
        } finally {
            $stream.Dispose()
        }
    } catch {
        [Console]::Error.WriteLine("Skipping unreadable or invalid executable '$path': " + $_.Exception.Message)
        return $null
    }
}

try {
    $root = [System.IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
    $architecture = $env:PROCESSOR_ARCHITEW6432
    if (-not $architecture) { $architecture = $env:PROCESSOR_ARCHITECTURE }
    switch ($architecture) {
        'AMD64' { $machines = @(0x014c, 0x8664) }
        'x86'   { $machines = @(0x014c) }
        'ARM64' { $machines = @(0x014c, 0xaa64) }
        default { throw "Unsupported Windows architecture: $architecture" }
    }

    $candidates = @()
    $toolsBin = Join-Path $root 'tools\ProjectGenerator\bin'
    if (Test-Path -LiteralPath $toolsBin -PathType Container) {
        $candidates += Get-ChildItem -LiteralPath $toolsBin -Filter 'ProjectGenerator.exe' -File -Recurse
    }
    $commonBin = Join-Path $root 'common\bin'
    if (Test-Path -LiteralPath $commonBin -PathType Container) {
        foreach ($build in Get-ChildItem -LiteralPath $commonBin -Directory) {
            if ($build.Name -match '(?i)ProjectGenerator|(?:^|[_-])(?:tag[_-])?tools(?:$|[_-])') {
                $candidates += Get-ChildItem -LiteralPath $build.FullName -Filter 'ProjectGenerator.exe' -File -Recurse
            }
        }
    }

    $viable = foreach ($candidate in $candidates) {
        $relative = $candidate.FullName.Substring($root.Length + 1)
        if ($relative -match '(?i)\\(linux(?:32|64)?|android(?:32|64)?|macos|osx|ios|unix)\\') { continue }
        $machine = Get-PeMachine $candidate.FullName
        if ($machine -notin $machines) { continue }
        if ($relative -match '(?i)\\win32\\' -and $machine -ne 0x014c) { continue }
        if ($relative -match '(?i)\\win64\\' -and $machine -ne 0x8664) { continue }

        $configuration = $null
        if ($relative -match '(?i)\\(debug|release|relwithdebinfo|minsizerel)\\') {
            $configuration = $Matches[1]
        } elseif ($relative -match '(?i)^tools\\ProjectGenerator\\bin\\ReleasedBins\\') {
            $configuration = 'Release'
        } else {
            # Single-configuration CMake builds put their executables directly in bin.
            $directory = $candidate.Directory
            while ($directory -and $directory.FullName.Length -gt $commonBin.Length) {
                $cache = Join-Path $directory.FullName 'CMakeCache.txt'
                if (Test-Path -LiteralPath $cache -PathType Leaf) {
                    $line = Select-String -LiteralPath $cache -Pattern '^CMAKE_BUILD_TYPE:STRING=(Debug|Release|RelWithDebInfo|MinSizeRel)$' | Select-Object -First 1
                    if ($line) { $configuration = $line.Matches[0].Groups[1].Value }
                    break
                }
                $directory = $directory.Parent
            }
        }
        if (-not $configuration) { continue }
        $configFile = 'ProjectGenerator.ini'
        if ($configuration -ieq 'Debug') { $configFile = 'ProjectGenerator_d.ini' }
        [PSCustomObject]@{ File = $candidate; Config = $configFile }
    }
    $selected = $viable | Sort-Object -Property @{ Expression = { $_.File.LastWriteTimeUtc }; Descending = $true }, @{ Expression = { $_.File.FullName }; Descending = $false } | Select-Object -First 1
    if (-not $selected) {
        Write-Output 'NONE|No compatible executable'
        exit 1
    }
    Write-Output ($selected.Config + '|' + $selected.File.FullName)
} catch {
    [Console]::Error.WriteLine("ProjectGenerator discovery failed: " + $_.Exception.Message)
    Write-Output 'ERROR|Discovery failed'
    exit 1
}
