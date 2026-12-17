param([ValidatePattern("^[A-Za-z0-9._-]+$")][string]$PackageName = "SIGNATURE-0.1.0-dev-windows-x64")
$ErrorActionPreference = 'Stop'
$taskRoot = Split-Path $PSScriptRoot -Parent
Set-Location $taskRoot
$verification = Get-Content tests/evidence/build-verification.json -Raw | ConvertFrom-Json
$files = @{
    'build/Signature_artefacts/Release/Standalone/SIGNATURE.exe' = 'Standalone/SIGNATURE.exe'
    'build/Signature_artefacts/Release/Standalone/signature-workshop.exe' = 'Standalone/signature-workshop.exe'
    'build/Signature_artefacts/Release/VST3/SIGNATURE.vst3/Contents/x86_64-win/SIGNATURE.vst3' = 'SIGNATURE.vst3/Contents/x86_64-win/SIGNATURE.vst3'
    'build/Signature_artefacts/Release/VST3/SIGNATURE.vst3/Contents/x86_64-win/signature-workshop.exe' = 'SIGNATURE.vst3/Contents/x86_64-win/signature-workshop.exe'
    'build/signature_cli_artefacts/Release/signature_cli.exe' = 'signature_cli.exe'
}
if ($verification.status -ne 'passed' -or -not $verification.checks -or
    ($verification.checks | Where-Object { $_.exit_code -ne 0 }) -or
    @($verification.artifacts_sha256.PSObject.Properties).Count -ne $files.Count) {
    throw 'Complete a successful run of python tools/verify.py before packaging.'
}
foreach ($artifact in $verification.artifacts_sha256.PSObject.Properties) {
    if (-not $files.ContainsKey($artifact.Name)) { throw "Unexpected build artifact: $($artifact.Name)" }
    if ((Get-FileHash -LiteralPath $artifact.Name -Algorithm SHA256).Hash.ToLowerInvariant() -ne $artifact.Value) {
        throw "Artifact changed since verification: $($artifact.Name)"
    }
}
$packageRoot = Join-Path (Join-Path $taskRoot 'artifacts') $PackageName
if ((Test-Path -LiteralPath $packageRoot) -or (Test-Path -LiteralPath "$packageRoot.zip")) {
    throw 'Development package already exists. Select a new version.'
}
New-Item -ItemType Directory -Path $packageRoot | Out-Null
# Only stage verified executables and known bundle metadata.
foreach ($source in $files.Keys) {
    $destination = Join-Path $packageRoot $files[$source]
    New-Item -ItemType Directory -Path (Split-Path $destination -Parent) -Force | Out-Null
    Copy-Item -LiteralPath $source -Destination $destination
}
$bundle = 'build/Signature_artefacts/Release/VST3/SIGNATURE.vst3'
$target = Join-Path $packageRoot 'SIGNATURE.vst3'
New-Item -ItemType Directory -Path "$target/Contents/Resources" | Out-Null
Copy-Item -LiteralPath "$bundle/Contents/Resources/moduleinfo.json" -Destination "$target/Contents/Resources"
foreach ($resource in 'Plugin.ico', 'desktop.ini') {
    if (Test-Path -LiteralPath "$bundle/$resource") {
        Copy-Item -LiteralPath "$bundle/$resource" -Destination $target -Force
    }
}
Copy-Item -LiteralPath 'README.md','IMPLEMENTATION.md','THIRD_PARTY_NOTICES.md' -Destination $packageRoot
Copy-Item -LiteralPath 'assets','third-party','docs','examples' -Destination $packageRoot -Recurse
New-Item -ItemType Directory -Path "$packageRoot/tests" | Out-Null
Copy-Item -LiteralPath 'tests/evidence','tests/prompts.json' -Destination "$packageRoot/tests" -Recurse
@'
SIGNATURE 0.1.0 unsigned development build.

Run Standalone/SIGNATURE.exe. Requires Windows x64, Microsoft Visual C++ 2022 runtime and Microsoft Edge WebView2 Evergreen.
See First session in README.md for chord cycles, swing, section loops and A/B review.
The sibling signature-workshop.exe is optional and only used for explicitly requested provider assistance.
The VST3 bundle is supplied for development testing; FL Studio compatibility is unverified.
See THIRD_PARTY_NOTICES.md and third-party/ for dependency notices. No project license is specified.
See IMPLEMENTATION.md for outstanding distribution, signing and host checks.
'@ | Set-Content -LiteralPath (Join-Path $packageRoot 'START-HERE.txt') -Encoding utf8
Compress-Archive -LiteralPath $packageRoot -DestinationPath "$packageRoot.zip"
$archive = [System.IO.Compression.ZipFile]::OpenRead("$packageRoot.zip")
try {
    foreach ($source in $files.Keys) {
        $path = "$PackageName/$($files[$source])"
        $entry = $archive.GetEntry($path)
        if (-not $entry) { throw "Package is missing $path" }
        $stream = $entry.Open()
        try {
            $hash = (Get-FileHash -InputStream $stream -Algorithm SHA256).Hash.ToLowerInvariant()
            if ($hash -ne $verification.artifacts_sha256.$source) { throw "Package hash mismatch for $path" }
        } finally {
            $stream.Dispose()
        }
    }
} finally {
    $archive.Dispose()
}
Get-FileHash -LiteralPath "$packageRoot.zip" -Algorithm SHA256
