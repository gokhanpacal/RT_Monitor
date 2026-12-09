# Builds RT Monitor (C++ / Qt 6, MinGW) into the repo's release folder:
#   04_Release\Qt\RT_Monitor_v<version>\RT_Monitor.exe
#   04_Release\Qt\RT_Monitor_v<version>_win64.zip   (that folder zipped, for the GitHub Release)
#   04_Release\Qt\RT_Monitor_v<version>_setup.exe   (installer for the GitHub Release; needs Inno Setup 6)
# Copy that whole folder to another PC; RT_Monitor.exe needs the Qt DLLs next to it.
# The version comes from project(... VERSION x.y.z) in CMakeLists.txt. Bump it before a
# new release to keep older ones; otherwise the same folder is overwritten.
param(
    [string]$QtDir    = "C:\Qt\6.2.0\mingw81_64",
    [string]$MinGWDir = "C:\Qt\Tools\mingw810_64",
    [string]$CMakeDir = "C:\Qt\Tools\CMake_64",
    [string]$NinjaDir = "C:\Qt\Tools\Ninja",
    # Inno Setup 6's folder (ISCC.exe); empty = its usual install folders. Without it no setup.exe.
    [string]$InnoDir  = ""
)
$ErrorActionPreference = "Stop"
Set-Location (Split-Path -Parent $MyInvocation.MyCommand.Path)

foreach ($dir in $QtDir, $MinGWDir, $CMakeDir, $NinjaDir) {
    if (-not (Test-Path $dir)) { Write-Error "Bulunamadı: $dir (betiğin parametreleriyle yolu verin)"; exit 1 }
}
# Qt's own MinGW first: another MinGW on PATH (e.g. MSYS2) has incompatible runtime DLLs.
$env:PATH = "$QtDir\bin;$MinGWDir\bin;$CMakeDir\bin;$NinjaDir;" + $env:PATH

cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=$QtDir"
if ($LASTEXITCODE -ne 0) { Write-Error "CMake yapılandırması başarısız."; exit 1 }
cmake --build build
if ($LASTEXITCODE -ne 0) { Write-Error "Derleme başarısız."; exit 1 }

$env:QT_QPA_PLATFORM = "offscreen"
ctest --test-dir build --output-on-failure
$testResult = $LASTEXITCODE
Remove-Item Env:QT_QPA_PLATFORM
if ($testResult -ne 0) { Write-Error "Testler başarısız, sürüm klasörü üretilmedi."; exit 1 }

$version = (Select-String -Path "CMakeLists.txt" -Pattern 'project\(RT_Monitor VERSION ([0-9.]+)').Matches[0].Groups[1].Value
$release = Join-Path (Resolve-Path "..\..") "04_Release\Qt\RT_Monitor_v$version"
if (Test-Path $release) { Remove-Item -Recurse -Force $release }
New-Item -ItemType Directory -Force $release | Out-Null

Copy-Item "build\RT_Monitor.exe" $release
& "$QtDir\bin\windeployqt.exe" --release --compiler-runtime --no-translations --no-opengl-sw `
    --no-system-d3d-compiler "$release\RT_Monitor.exe"
if ($LASTEXITCODE -ne 0) { Write-Error "windeployqt başarısız."; exit 1 }
# Qt's own texts (dialog buttons, --help...) for every UI language: qtbase_<code>.qm for each
# translations\rt_monitor_<code>.ts. The app's own texts are built into RT_Monitor.exe.
New-Item -ItemType Directory -Force "$release\translations" | Out-Null
foreach ($ts in Get-ChildItem "translations\rt_monitor_*.ts") {
    $code = $ts.BaseName.Substring("rt_monitor_".Length)
    $qm = "$QtDir\translations\qtbase_$code.qm"
    if (Test-Path $qm) { Copy-Item $qm "$release\translations\" }
    else { Write-Warning "Qt has no qtbase_$code.qm: Qt's own dialogs stay in English for $code." }
}

# Zip for the GitHub Release (git ignores it). Windows' own tar writes zip paths with "/",
# so the archive opens the same in Explorer, 7-Zip and unzip.
$zip = "$release" + "_win64.zip"
if (Test-Path $zip) { Remove-Item $zip }
& "$env:SystemRoot\System32\tar.exe" -a -c -f $zip -C (Split-Path $release) (Split-Path $release -Leaf)
if ($LASTEXITCODE -ne 0) { Write-Error "Zip oluşturulamadı."; exit 1 }

# Installer (Start menu shortcuts, uninstaller, icon) from installer\rt_monitor.iss with Inno Setup 6.
$iscc = $null
foreach ($dir in @($InnoDir, "${env:ProgramFiles(x86)}\Inno Setup 6", "$env:ProgramFiles\Inno Setup 6",
                   "$env:LOCALAPPDATA\Programs\Inno Setup 6")) {
    if ($dir -and (Test-Path "$dir\ISCC.exe")) { $iscc = "$dir\ISCC.exe"; break }
}
$setup = Join-Path (Split-Path $release) "RT_Monitor_v$($version)_setup.exe"
if ($iscc) {
    & $iscc /Q "/DAppVersion=$version" "/DSourceDir=$release" "/DOutputDir=$(Split-Path $release)" "installer\rt_monitor.iss"
    if ($LASTEXITCODE -ne 0) { Write-Error "Kurulum dosyası oluşturulamadı."; exit 1 }
} else {
    Write-Warning "Inno Setup 6 bulunamadı, kurulum dosyası atlandı (kurmak için: winget install JRSoftware.InnoSetup)."
    $setup = $null
}

Write-Host "Hazır: $release\RT_Monitor.exe"
Write-Host "Zip:   $zip (GitHub Release'e yükleyin)"
if ($setup) { Write-Host "Setup: $setup (GitHub Release'e yükleyin)" }
