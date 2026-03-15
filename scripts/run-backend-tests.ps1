$ErrorActionPreference = "Stop"

. "$PSScriptRoot\setup-test-toolkit.ps1" | Out-Null

$repoRoot = Split-Path $PSScriptRoot -Parent
$buildDir = Join-Path $repoRoot "build-vscode-mingw"
$cmake = "C:\Qt\Tools\CMake_64\bin\cmake.exe"
$ctest = "C:\Qt\Tools\CMake_64\bin\ctest.exe"

& $cmake --build $buildDir --target CardHQBackendTests
& $ctest --test-dir $buildDir --output-on-failure -R CardHQBackendTests
