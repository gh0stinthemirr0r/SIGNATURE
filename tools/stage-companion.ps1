$ErrorActionPreference = 'Stop'
$taskRoot = Split-Path $PSScriptRoot -Parent
$previousFlags = $env:CARGO_ENCODED_RUSTFLAGS
# Cargo reads the pinned rust-toolchain.toml from its working directory.
# Keep absolute user and checkout paths out of compiled panic strings.
Push-Location (Join-Path $taskRoot 'services/workshop')
try {
    $separator = [char]31
    $flags = if ($null -ne $previousFlags) { $previousFlags.Split($separator) }
             elseif ($env:RUSTFLAGS) { $env:RUSTFLAGS.Trim() -split '\s+' }
    $flags = @($flags) + @(
        "--remap-path-prefix=$HOME=/home/build",
        "--remap-path-prefix=$taskRoot=/src/signature"
    )
    if ($env:CARGO_HOME) { $flags += "--remap-path-prefix=$env:CARGO_HOME=/cargo" }
    if ($env:RUSTUP_HOME) { $flags += "--remap-path-prefix=$env:RUSTUP_HOME=/rustup" }
    $env:CARGO_ENCODED_RUSTFLAGS = ($flags | Where-Object { $_ }) -join $separator
    cargo build --release --locked
    if ($LASTEXITCODE -ne 0) { throw 'Companion build failed' }
} finally {
    $env:CARGO_ENCODED_RUSTFLAGS = $previousFlags
    Pop-Location
}
$taskDestinations = @(
    'build/Signature_artefacts/Release/Standalone',
    'build/Signature_artefacts/Release/VST3/SIGNATURE.vst3/Contents/x86_64-win',
    'build/signature_runtime_tests_artefacts/Release'
)
foreach ($taskDestination in $taskDestinations) {
    $destination = Join-Path $taskRoot $taskDestination
    if (Test-Path -LiteralPath $destination) {
        Copy-Item -LiteralPath (Join-Path $taskRoot 'services/workshop/target/release/signature-workshop.exe') -Destination $destination -Force
    }
}
