"""Text report about the probe backends, for troubleshooting (main.py --diag)."""
from __future__ import annotations

import platform
import sys

from .. import __version__


def report(elf_path: str | None = None) -> str:
    lines = [
        f"RT Monitor {__version__}",
        f"Python {platform.python_version()} ({'exe' if getattr(sys, 'frozen', False) else 'script'})",
        f"Windows {platform.version()}",
    ]
    try:
        import pyocd
        from pyocd.probe.aggregator import PROBE_CLASSES

        lines.append(f"pyOCD {pyocd.__version__}")
        lines.append("Probe sürücüleri: " + (", ".join(sorted(PROBE_CLASSES)) or "YOK"))
    except Exception as exc:
        lines.append(f"pyOCD yüklenemedi: {exc}")
    try:
        import libusb_package

        backend = libusb_package.get_libusb1_backend()  # what pyOCD's ST-Link driver uses
        lines.append(f"libusb (ST-Link için): {'OK' if backend else 'YOK'} - {libusb_package.get_library_path()}")
    except Exception as exc:
        lines.append(f"libusb yüklenemedi: {exc}")

    from .probe import list_probes

    probes = list_probes()
    lines.append(f"Bağlı probe: {len(probes)}")
    lines.extend(f"  - {p.description}" for p in probes)

    if elf_path:
        from .elf_parser import load_elf

        try:
            symbols = load_elf(elf_path)
            lines.append(f"ELF: {elf_path} -> {len(symbols.variables)} değişken")
        except Exception as exc:
            lines.append(f"ELF okunamadı: {exc}")
    return "\n".join(lines)
