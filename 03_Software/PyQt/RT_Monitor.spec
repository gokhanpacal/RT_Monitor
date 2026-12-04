# PyInstaller recipe for RT_Monitor.exe. Build with:  .\build_exe.ps1
# Output: 04_Release\PyQt\RT_Monitor_v<version>\RT_Monitor.exe  (+ _internal\ with Python,
# Qt and probe drivers). The version comes from rt_monitor\__init__.py.
import os
import re

from PyInstaller.utils.hooks import collect_all, collect_dynamic_libs, copy_metadata

with open(os.path.join(SPECPATH, "rt_monitor", "__init__.py"), encoding="utf-8") as _f:
    VERSION = re.search(r'__version__\s*=\s*"([^"]+)"', _f.read()).group(1)

datas, binaries, hiddenimports = [], [], []

# pyOCD finds its probe drivers (ST-Link, J-Link, CMSIS-DAP) through package metadata
# entry points and loads target definitions from data files: bundle all of it.
for package in ("pyocd", "cmsis_pack_manager", "pylink"):
    d, b, h = collect_all(package)
    datas += d
    binaries += b
    hiddenimports += h
datas += copy_metadata("pyocd")
# libusb (needed by the ST-Link driver): libusb_package looks for it inside its own
# folder, but its hook only copies it to the top level, so put it in both places.
binaries += [(path, "libusb_package") for path, _ in collect_dynamic_libs("libusb_package")]

a = Analysis(
    ["main.py"],
    pathex=[],
    binaries=binaries,
    datas=datas,
    hiddenimports=hiddenimports,
    excludes=[
        # other Qt bindings and big libraries installed next to PySide6 but not used
        "PyQt5",
        "PyQt6",
        "pyqtgraph",
        "tkinter",
        "matplotlib",
        "numpy",
        "pandas",
        "scipy",
        "IPython",
    ],
    noarchive=False,
)

# Qt parts a widgets-only app never loads (software OpenGL, QML/Quick, PDF, virtual
# keyboard, TLS): about 45 MB less.
UNUSED_QT = (
    "opengl32sw.dll",
    "qt6pdf",
    "qt6quick",
    "qt6qml",
    "qt6virtualkeyboard",
    "imageformats\\qpdf.dll",
    "platforminputcontexts",
    "plugins\\tls",
    "networkinformation",
)
a.binaries = [b for b in a.binaries if not any(x in b[0].lower().replace("/", "\\") for x in UNUSED_QT)]
# Keep only the Turkish Qt translation (Evet/Hayır buttons, file dialogs).
a.datas = [
    d for d in a.datas
    if "pyside6\\translations" not in d[0].lower().replace("/", "\\") or "qtbase_tr" in d[0].lower()
]

pyz = PYZ(a.pure)
exe = EXE(
    pyz,
    a.scripts,
    [],
    exclude_binaries=True,
    name="RT_Monitor",
    console=False,
    upx=False,
)
coll = COLLECT(exe, a.binaries, a.datas, name=f"RT_Monitor_v{VERSION}", upx=False)
