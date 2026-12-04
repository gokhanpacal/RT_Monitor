"""Reads the selected variables at a fixed period and writes every sample to a CSV file."""
from __future__ import annotations

import csv
import threading
import time
from dataclasses import dataclass

from .elf_parser import Leaf

# Variables closer than this many bytes are fetched in one probe read.
MAX_GAP = 32
MAX_BLOCK = 512
# Stop after this many failed reads in a row (probe unplugged, target powered off...).
MAX_CONSECUTIVE_ERRORS = 20

CSV_STANDARD = "standard"  # comma separated, decimal point
CSV_EXCEL_TR = "excel_tr"  # semicolon separated, decimal comma (Turkish Excel)


@dataclass
class ReadBlock:
    address: int
    size: int


def plan_reads(leaves: list[Leaf], max_gap: int = MAX_GAP, max_block: int = MAX_BLOCK):
    """Groups nearby variables into as few memory reads as possible.

    Returns (blocks, placement) where placement[i] = (block index, offset) for leaves[i].
    """
    order = sorted(range(len(leaves)), key=lambda i: leaves[i].address)
    blocks: list[ReadBlock] = []
    placement: list = [None] * len(leaves)
    for i in order:
        leaf = leaves[i]
        end = leaf.address + leaf.read_size
        if blocks:
            last = blocks[-1]
            last_end = last.address + last.size
            if leaf.address <= last_end + max_gap and max(end, last_end) - last.address <= max_block:
                last.size = max(last_end, end) - last.address
                placement[i] = (len(blocks) - 1, leaf.address - last.address)
                continue
        blocks.append(ReadBlock(leaf.address, leaf.read_size))
        placement[i] = (len(blocks) - 1, 0)
    return blocks, placement


def format_csv_value(leaf: Leaf, value, style: str) -> str:
    if leaf.is_float:
        text = f"{value:.9g}" if leaf.read_size == 4 else repr(value)
        return text.replace(".", ",") if style == CSV_EXCEL_TR else text
    return str(value)


class Sampler:
    def __init__(self, probe, leaves: list[Leaf], period_s: float, csv_path: str, csv_style: str = CSV_STANDARD):
        self.probe = probe
        self.leaves = list(leaves)
        self.period_s = max(period_s, 0.0005)
        self.csv_path = csv_path
        self.csv_style = csv_style
        self.blocks, self._placement = plan_reads(self.leaves)

        self.state = "idle"  # idle, connecting, running, stopped, error
        self.error = ""
        self.samples = 0
        self.read_errors = 0
        self.last_read_error = ""
        self.elapsed_s = 0.0
        self._latest: list = [None] * len(self.leaves)
        self._lock = threading.Lock()
        self._stop = threading.Event()
        self._thread: threading.Thread | None = None

    # --- control -------------------------------------------------------------
    def start(self) -> None:
        self.state = "connecting"
        self._thread = threading.Thread(target=self._run, name="sampler", daemon=True)
        self._thread.start()

    def stop(self, timeout: float = 5.0) -> None:
        self._stop.set()
        if self._thread is not None:
            self._thread.join(timeout)

    @property
    def active(self) -> bool:
        return self.state in ("connecting", "running")

    def latest(self) -> list:
        with self._lock:
            return list(self._latest)

    @property
    def rate_hz(self) -> float:
        return self.samples / self.elapsed_s if self.elapsed_s > 0 else 0.0

    # --- worker --------------------------------------------------------------
    def _read_once(self) -> list:
        chunks = [self.probe.read(b.address, b.size) for b in self.blocks]
        values = []
        for leaf, (block, offset) in zip(self.leaves, self._placement):
            values.append(leaf.decode(chunks[block][offset : offset + leaf.read_size]))
        return values

    def _run(self) -> None:
        try:
            self.probe.open()
        except Exception as exc:
            self.error = str(exc)
            self.state = "error"
            return
        try:
            self.state = "running"
            self._loop()
        except Exception as exc:
            self.error = f"{type(exc).__name__}: {exc}"
            self.state = "error"
        finally:
            try:
                self.probe.close()
            except Exception:
                pass
            if self.state == "running":
                self.state = "stopped"

    def _loop(self) -> None:
        excel = self.csv_style == CSV_EXCEL_TR
        encoding = "utf-8-sig" if excel else "utf-8"
        with open(self.csv_path, "w", newline="", encoding=encoding) as stream:
            writer = csv.writer(stream, delimiter=";" if excel else ",")
            writer.writerow(["time_s"] + [leaf.path for leaf in self.leaves])

            t0 = time.perf_counter()
            next_t = t0
            last_flush = t0
            consecutive_errors = 0
            while not self._stop.is_set():
                t_read = time.perf_counter()
                try:
                    values = self._read_once()
                except Exception as exc:
                    self.read_errors += 1
                    consecutive_errors += 1
                    self.last_read_error = str(exc)
                    if consecutive_errors >= MAX_CONSECUTIVE_ERRORS:
                        raise RuntimeError(f"Okuma art arda {consecutive_errors} kez başarısız: {exc}") from exc
                else:
                    consecutive_errors = 0
                    stamp = f"{t_read - t0:.6f}"
                    if excel:
                        stamp = stamp.replace(".", ",")
                    row = [stamp] + [format_csv_value(l, v, self.csv_style) for l, v in zip(self.leaves, values)]
                    writer.writerow(row)
                    with self._lock:
                        self._latest = values
                    self.samples += 1

                now = time.perf_counter()
                self.elapsed_s = now - t0
                if now - last_flush > 0.5:
                    stream.flush()
                    last_flush = now

                next_t += self.period_s
                if next_t < now:
                    next_t = now  # fell behind (probe slower than the period): don't burst
                while not self._stop.is_set():
                    remaining = next_t - time.perf_counter()
                    if remaining <= 0:
                        break
                    time.sleep(min(remaining, 0.05))
