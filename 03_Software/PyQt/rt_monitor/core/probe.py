"""Debug probe access: reads target memory while the MCU keeps running.

PyOcdProbe works with ST-Link, J-Link and CMSIS-DAP probes through pyOCD. It attaches
without halting or resetting the target. SimProbe serves the initial values stored in
an ELF file, for trying the app without hardware (start with --sim).
"""
from __future__ import annotations

import logging
from dataclasses import dataclass

from elftools.elf.constants import SH_FLAGS
from elftools.elf.elffile import ELFFile

# pyOCD logs a lot of warnings (generic target, etc.); keep the console quiet.
logging.getLogger("pyocd").setLevel(logging.ERROR)

SIM_ID = "__sim__"


@dataclass
class ProbeInfo:
    unique_id: str
    description: str


class ProbeError(Exception):
    pass


def list_probes(include_sim: bool = False) -> list[ProbeInfo]:
    probes = []
    try:
        from pyocd.core.helpers import ConnectHelper

        for p in ConnectHelper.get_all_connected_probes(blocking=False, print_wait_message=False):
            probes.append(ProbeInfo(p.unique_id, f"{p.description} [{p.unique_id}]"))
    except Exception as exc:  # missing USB driver, libusb, etc.
        logging.getLogger(__name__).warning("Probe listesi alınamadı: %s", exc)
    if include_sim:
        probes.append(ProbeInfo(SIM_ID, "Simülasyon (ELF başlangıç değerleri)"))
    return probes


class PyOcdProbe:
    def __init__(self, unique_id: str, target: str = "cortex_m", frequency_hz: int = 4_000_000):
        self.unique_id = unique_id
        self.target_name = target or "cortex_m"
        self.frequency_hz = frequency_hz
        self._session = None
        self._target = None

    def open(self) -> None:
        from pyocd.core.helpers import ConnectHelper

        try:
            session = ConnectHelper.session_with_chosen_probe(
                blocking=False,
                unique_id=self.unique_id,
                auto_open=False,
                options={
                    "connect_mode": "attach",  # do not halt or reset the running MCU
                    "target_override": self.target_name,
                    "frequency": self.frequency_hz,
                    "resume_on_disconnect": False,
                },
            )
            if session is None:
                raise ProbeError("Probe bulunamadı. Bağlı mı, başka bir program (CubeIDE debug) kullanıyor mu?")
            try:
                session.open()
            except Exception:
                session.close()
                raise
        except ProbeError:
            raise
        except Exception as exc:
            raise ProbeError(f"Bağlanılamadı: {exc}") from exc
        self._session = session
        self._target = session.board.target

    def read(self, address: int, size: int) -> bytes:
        return bytes(self._target.read_memory_block8(address, size))

    def close(self) -> None:
        if self._session is not None:
            try:
                self._session.close()
            finally:
                self._session = None
                self._target = None


class SimProbe:
    """Reads from the ELF image: .data and other loaded sections give their initial
    values, .bss reads as zeros."""

    def __init__(self, elf_path: str):
        self.elf_path = elf_path
        self._regions: list[tuple[int, bytes]] = []

    def open(self) -> None:
        with open(self.elf_path, "rb") as stream:
            elf = ELFFile(stream)
            for s in elf.iter_sections():
                if not s["sh_flags"] & SH_FLAGS.SHF_ALLOC or s["sh_size"] == 0:
                    continue
                data = bytes(s["sh_size"]) if s["sh_type"] == "SHT_NOBITS" else s.data()
                self._regions.append((s["sh_addr"], data))

    def read(self, address: int, size: int) -> bytes:
        for start, data in self._regions:
            if start <= address and address + size <= start + len(data):
                offset = address - start
                return data[offset : offset + size]
        raise ProbeError(f"0x{address:08X} adresi ELF içinde yok")

    def close(self) -> None:
        self._regions = []
