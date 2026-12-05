param(
    [ValidateSet('Release', 'Debug')]
    [string]$Configuration = 'Release',
    [switch]$Tests
)

$ErrorActionPreference = 'Stop'
$projectRoot = $PSScriptRoot
$buildFolder = Join-Path $projectRoot 'build'
New-Item -ItemType Directory -Path $buildFolder -Force | Out-Null
$sources = @(Get-ChildItem -LiteralPath (Join-Path $projectRoot 'src') -Filter '*.cpp' |
    ForEach-Object { $_.FullName })
$targetPath = Join-Path $buildFolder 'civicore.exe'
if ($Tests) {
    $sources = @($sources | Where-Object { [IO.Path]::GetFileName($_) -ne 'main.cpp' })
    $sources += Join-Path $projectRoot 'tests\test_algorithms.cpp'
    $targetPath = Join-Path $buildFolder 'test_algorithms.exe'
}

Push-Location $buildFolder
try {
    $gpp = Get-Command 'g++' -ErrorAction SilentlyContinue
    $clangpp = Get-Command 'clang++' -ErrorAction SilentlyContinue
    $cl = Get-Command 'cl' -ErrorAction SilentlyContinue
    if ($gpp -or $clangpp) {
        $compiler = if ($gpp) { $gpp.Source } else { $clangpp.Source }
        $flags = @('-std=c++17', '-Wall', '-Wextra', '-Wpedantic', '-Werror',
                   '-I', (Join-Path $projectRoot 'include'))
        if ($Configuration -eq 'Debug') { $flags += @('-g', '-O0') }
        else { $flags += '-O2' }
        & $compiler @flags @sources '-o' $targetPath
        if ($LASTEXITCODE -ne 0) { throw 'C++ compilation failed.' }
    } else {
        $vcvarsPath = $null
        if (-not $cl) {
            $vswherePath = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
            if (Test-Path -LiteralPath $vswherePath) {
                $installations = @(& $vswherePath -all -products '*' -property installationPath)
                foreach ($installation in $installations) {
                    $candidate = Join-Path $installation 'VC\Auxiliary\Build\vcvars64.bat'
                    if (Test-Path -LiteralPath $candidate) {
                        $vcvarsPath = $candidate
                        break
                    }
                }
            }
            if (-not $vcvarsPath) {
                throw 'No C++17 compiler found. Use an MSVC Developer PowerShell or install a C++ compiler.'
            }
        }
        # A response file keeps paths containing spaces intact. Object files stay in build/.
        $responsePath = Join-Path $buildFolder 'compile.rsp'
        $arguments = @('/nologo', '/std:c++17', '/EHsc', '/W4', '/WX', '/permissive-', '/utf-8',
                       ('/I"' + (Join-Path $projectRoot 'include') + '"'),
                       ('/Fe:"' + $targetPath + '"'))
        if ($Configuration -eq 'Debug') { $arguments += @('/Od', '/Zi', '/RTC1', '/MTd') }
        else { $arguments += @('/O2', '/MT') }
        foreach ($source in $sources) { $arguments += '"' + $source + '"' }
        Set-Content -LiteralPath $responsePath -Value $arguments -Encoding UTF8
        if ($vcvarsPath) {
            $buildCommand = '"' + $vcvarsPath + '" >nul && cl @"' + $responsePath + '"'
            & $env:ComSpec /d /s /c $buildCommand
        } else {
            & $cl.Source ('@' + $responsePath)
        }
        if ($LASTEXITCODE -ne 0) { throw 'C++ compilation failed.' }
    }
    Write-Host ('Built ' + $targetPath + ' (' + $Configuration + ')')
} finally {
    Pop-Location
}
