$ErrorActionPreference = 'Stop'
$taskRoot = Split-Path $PSScriptRoot -Parent
Set-Location $taskRoot
if (-not (Test-Path 'external/JUCE/CMakeLists.txt')) {
    git clone --depth 1 --branch 8.0.12 https://github.com/juce-framework/JUCE.git external/JUCE
    if ($LASTEXITCODE -ne 0) { throw 'JUCE checkout failed' }
}
$juceCommit = git -C external/JUCE rev-parse HEAD
if ($juceCommit -ne '29396c22c93392d6738e021b83196283d6e4d850') { throw 'Unexpected JUCE commit' }
$webviewPackage = 'external/nuget/Microsoft.Web.WebView2.1.0.3485.44'
if (-not (Test-Path "$webviewPackage/build/native/include/WebView2.h")) {
    New-Item -ItemType Directory -Force external/nuget | Out-Null
    Invoke-WebRequest -Uri 'https://api.nuget.org/v3-flatcontainer/microsoft.web.webview2/1.0.3485.44/microsoft.web.webview2.1.0.3485.44.nupkg' -OutFile external/nuget/webview2.zip
    $packageHash = (Get-FileHash external/nuget/webview2.zip -Algorithm SHA256).Hash
    if ($packageHash -ne 'BC09150B179246AC90189649B13BE8E6B11B3AC200E817E18DF106E1F3CF489E') { throw 'WebView2 package checksum mismatch' }
    Expand-Archive -LiteralPath external/nuget/webview2.zip -DestinationPath $webviewPackage
}
npm.cmd --prefix ui ci
if ($LASTEXITCODE -ne 0) { throw 'Frontend dependency installation failed' }
npm.cmd --prefix ui run build
if ($LASTEXITCODE -ne 0) { throw 'Frontend build failed' }
cmake -S . -B build -G 'Visual Studio 17 2022' -A x64 "-DJUCE_WEBVIEW2_PACKAGE_LOCATION=$taskRoot/external/nuget"
if ($LASTEXITCODE -ne 0) { throw 'CMake configure failed' }
cmake --build build --config Release --parallel 4
if ($LASTEXITCODE -ne 0) { throw 'Native build failed' }
& "$PSScriptRoot/stage-companion.ps1"
ctest --test-dir build -C Release --output-on-failure
if ($LASTEXITCODE -ne 0) { throw 'Native tests failed' }
