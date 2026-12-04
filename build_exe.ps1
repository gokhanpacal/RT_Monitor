# Builds dist\RT_Monitor\RT_Monitor.exe with PyInstaller (Python 3.11).
# Copy the whole dist\RT_Monitor folder to another PC; RT_Monitor.exe needs its _internal folder.
Set-Location (Split-Path -Parent $MyInvocation.MyCommand.Path)

py -3.11 -m pip install -q --disable-pip-version-check -r requirements.txt pyinstaller
if ($LASTEXITCODE -ne 0) { Write-Error "Paket kurulumu başarısız."; exit 1 }

py -3.11 -m unittest discover -s tests
if ($LASTEXITCODE -ne 0) { Write-Error "Testler başarısız, exe üretilmedi."; exit 1 }

py -3.11 -m PyInstaller RT_Monitor.spec --noconfirm --clean
if ($LASTEXITCODE -ne 0) { Write-Error "PyInstaller başarısız."; exit 1 }

Write-Host "Hazır: dist\RT_Monitor\RT_Monitor.exe"
