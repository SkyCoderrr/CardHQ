$ErrorActionPreference = "Stop"

$qtBin = "C:\Qt\6.10.2\mingw_64\bin"
$mingwBin = "C:\Qt\Tools\mingw1310_64\bin"
$cmakeBin = "C:\Qt\Tools\CMake_64\bin"
$ninjaBin = "C:\Qt\Tools\Ninja"

$requiredTools = @(
    @{ Name = "cmake"; Path = Join-Path $cmakeBin "cmake.exe" },
    @{ Name = "ctest"; Path = Join-Path $cmakeBin "ctest.exe" },
    @{ Name = "ninja"; Path = Join-Path $ninjaBin "ninja.exe" },
    @{ Name = "g++"; Path = Join-Path $mingwBin "g++.exe" },
    @{ Name = "qmltestrunner"; Path = Join-Path $qtBin "qmltestrunner.exe" }
)

$missing = @()
foreach ($tool in $requiredTools) {
    if (-not (Test-Path $tool.Path)) {
        $missing += $tool
    }
}

if ($missing.Count -gt 0) {
    $missingList = $missing | ForEach-Object { "$($_.Name): $($_.Path)" }
    throw "Missing required testing tools:`n$($missingList -join "`n")"
}

$prepend = @($qtBin, $mingwBin, $cmakeBin, $ninjaBin)
$env:PATH = ($prepend + $env:PATH.Split(";")) -join ";"

Write-Output "CardHQ testing toolkit is ready."
Write-Output "Configured PATH entries:"
$prepend | ForEach-Object { Write-Output "  $_" }

Write-Output ""
Write-Output "Verified tools:"
foreach ($tool in $requiredTools) {
    Write-Output "  $($tool.Name): $($tool.Path)"
}
