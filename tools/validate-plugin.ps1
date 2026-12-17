$ErrorActionPreference = 'Stop'
$taskRoot = Split-Path $PSScriptRoot -Parent
Set-Location $taskRoot
$validatorPath = Join-Path $taskRoot 'external/pluginval/1.0.4/pluginval.exe'
if (-not (Test-Path -LiteralPath $validatorPath)) {
    New-Item -ItemType Directory -Force external/pluginval | Out-Null
    Invoke-WebRequest -Uri 'https://github.com/Tracktion/pluginval/releases/download/v1.0.4/pluginval_Windows.zip' -OutFile external/pluginval/pluginval_Windows.zip
    if ((Get-FileHash external/pluginval/pluginval_Windows.zip -Algorithm SHA256).Hash -ne 'C08E61CE3B96DB41636F8EC7E76F4C7E2C13EBDAC7FA1B5A1F52B4F32EC715AB') { throw 'Pluginval archive checksum mismatch' }
    Expand-Archive -LiteralPath external/pluginval/pluginval_Windows.zip -DestinationPath external/pluginval/1.0.4
}
$pluginPath = Join-Path $taskRoot 'build/Signature_artefacts/Release/VST3/SIGNATURE.vst3'
$validatorArguments = "--strictness-level 5 --skip-gui-tests --random-seed 73019 --timeout-ms 30000 --validate `"$pluginPath`""
# Keep machine-local raw output in the build tree. Only portable logs belong in release evidence.
$validatorRun = Start-Process -FilePath $validatorPath -ArgumentList $validatorArguments -WindowStyle Hidden -Wait -PassThru -RedirectStandardOutput "$taskRoot/build/pluginval.txt" -RedirectStandardError "$taskRoot/build/pluginval-stderr.txt"
foreach ($file in 'pluginval.txt', 'pluginval-stderr.txt') {
    $log = [System.IO.File]::ReadAllText("$taskRoot/build/$file")
    $log = $log -replace [regex]::Escape($taskRoot), '<workspace>' -replace [regex]::Escape($taskRoot.Replace('\', '/')), '<workspace>'
    $log = $log -replace [regex]::Escape($HOME), '<home>' -replace [regex]::Escape($HOME.Replace('\', '/')), '<home>'
    [System.IO.File]::WriteAllText("$taskRoot/tests/evidence/$file", $log)
}
$validationLog = Get-Content tests/evidence/pluginval.txt -Raw
if ($validatorRun.ExitCode -ne 0 -or $validationLog -notmatch '(?m)^SUCCESS\s*$') { throw 'Pluginval validation failed; inspect tests/evidence/pluginval.txt' }
Write-Output 'Pluginval 1.0.4 strictness 5 passed, GUI tests skipped. This is not FL Studio compatibility evidence.'
