$ErrorActionPreference = "Stop"

. "$PSScriptRoot\setup-test-toolkit.ps1" | Out-Null

$repoRoot = Split-Path $PSScriptRoot -Parent
$qmlTestRunner = "C:\Qt\6.10.2\mingw_64\bin\qmltestrunner.exe"
$qmlInput = Join-Path $repoRoot "tests\ui\qml"

& $qmlTestRunner -input $qmlInput
