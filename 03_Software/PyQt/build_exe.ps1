# Builds the exe with PyInstaller (Python 3.11) into the repo's release folder:
#   04_Release\PyQt\RT_Monitor_v<version>\RT_Monitor.exe
# Copy that whole folder to another PC; RT_Monitor.exe needs its _internal folder.
# Bump __version__ in rt_monitor\__init__.py before a new release to keep older ones.
Set-Location (Split-Path -Parent $MyInvocation.MyCommand.Path)
$release = Join-Path (Resolve-Path "..\..") "04_Release\PyQt"

py -3.11 -m pip install -q --disable-pip-version-check -r requirements.txt pyinstaller
if ($LASTEXITCODE -ne 0) { Write-Error "Paket kurulumu başarısız."; exit 1 }

py -3.11 -m unittest discover -s tests
if ($LASTEXITCODE -ne 0) { Write-Error "Testler başarısız, exe üretilmedi."; exit 1 }

py -3.11 -m PyInstaller RT_Monitor.spec --noconfirm --clean --distpath "$release"
if ($LASTEXITCODE -ne 0) { Write-Error "PyInstaller başarısız."; exit 1 }

$version = (Select-String -Path "rt_monitor\__init__.py" -Pattern '__version__\s*=\s*"([^"]+)"').Matches[0].Groups[1].Value
Write-Host "Hazır: $release\RT_Monitor_v$version\RT_Monitor.exe"
