"""Main window: ties the variable tree, the watch table and the log panel to the core."""
from __future__ import annotations

import os
import threading
from datetime import datetime

from PySide6.QtCore import QObject, QSettings, Qt, QTimer, Signal
from PySide6.QtWidgets import (
    QFileDialog,
    QHBoxLayout,
    QLabel,
    QMainWindow,
    QMessageBox,
    QPushButton,
    QSplitter,
    QVBoxLayout,
    QWidget,
)

from .. import __version__
from ..core.elf_parser import ElfSymbols, Leaf, VarNode, load_elf
from ..core.probe import SIM_ID, PyOcdProbe, SimProbe
from ..core.sampler import Sampler
from .log_panel import LogPanel
from .variable_tree import VariableTree
from .watch_table import WatchTable


class _LoadSignals(QObject):
    progress = Signal(int, int)
    done = Signal(object, str)


def open_settings() -> QSettings:
    return QSettings("RT_Monitor", "RT_Monitor")


class MainWindow(QMainWindow):
    def __init__(self, sim: bool = False, elf_path: str | None = None):
        super().__init__()
        self.setWindowTitle(f"RT Monitor {__version__}")
        self.resize(1250, 780)
        self.settings = open_settings()

        self.symbols: ElfSymbols | None = None
        self.watched: dict[str, Leaf] = {}  # path -> Leaf, in table order
        self.sampler: Sampler | None = None
        self._sampler_handled = True
        self._loading = False
        self._pending_restore: list[str] = []

        self._load_signals = _LoadSignals()
        self._load_signals.progress.connect(self._on_load_progress)
        self._load_signals.done.connect(self._on_loaded)

        self._build_ui(sim)
        self._restore_settings()
        self.log_panel.refresh_probes(preferred=self.settings.value("probe", "", str))

        self._ui_timer = QTimer(self)
        self._ui_timer.setInterval(100)
        self._ui_timer.timeout.connect(self._on_ui_tick)
        self._ui_timer.start()

        start_elf = elf_path or self.settings.value("elf_path", "", str)
        if start_elf and os.path.isfile(start_elf):
            saved = self.settings.value("watched", [], list) or []
            self._load_elf(start_elf, restore=[str(p) for p in saved])

    # ------------------------------------------------------------------ UI
    def _build_ui(self, sim: bool) -> None:
        central = QWidget()
        root = QVBoxLayout(central)

        top = QHBoxLayout()
        self.btn_open = QPushButton("ELF Aç…")
        self.btn_open.clicked.connect(self._choose_elf)
        self.btn_reload = QPushButton("Yeniden Yükle")
        self.btn_reload.setToolTip("Firmware yeniden derlendiyse ELF'i tekrar okur, seçili değişkenleri korur.")
        self.btn_reload.clicked.connect(self._reload_elf)
        self.lbl_elf = QLabel("ELF dosyası seçilmedi")
        self.lbl_elf.setTextInteractionFlags(Qt.TextInteractionFlag.TextSelectableByMouse)
        top.addWidget(self.btn_open)
        top.addWidget(self.btn_reload)
        top.addWidget(self.lbl_elf, 1)
        root.addLayout(top)

        self.var_tree = VariableTree()
        self.var_tree.toggled.connect(self._on_variable_toggled)
        self.watch_table = WatchTable()
        self.watch_table.remove_requested.connect(self._remove_watched)
        self.splitter = QSplitter(Qt.Orientation.Horizontal)
        self.splitter.addWidget(self.var_tree)
        self.splitter.addWidget(self.watch_table)
        self.splitter.setSizes([680, 570])
        root.addWidget(self.splitter, 1)

        self.log_panel = LogPanel(include_sim=sim)
        self.log_panel.start_stop_clicked.connect(self._toggle_logging)
        root.addWidget(self.log_panel)

        self.setCentralWidget(central)
        self.lbl_status = QLabel("Hazır")
        self.statusBar().addWidget(self.lbl_status, 1)
        self._update_controls()

    def _update_controls(self) -> None:
        running = self.is_logging()
        idle = not running and not self._loading
        self.btn_open.setEnabled(idle)
        self.btn_reload.setEnabled(idle and self.symbols is not None)
        self.watch_table.set_editable(idle)
        self.log_panel.set_state(running=running, busy=self._loading)

    # ------------------------------------------------------------ settings
    def _restore_settings(self) -> None:
        geometry = self.settings.value("geometry")
        if geometry is not None:
            self.restoreGeometry(geometry)
        splitter = self.settings.value("splitter")
        if splitter is not None:
            self.splitter.restoreState(splitter)
        self.log_panel.restore(self.settings)

    def _save_settings(self) -> None:
        self.settings.setValue("geometry", self.saveGeometry())
        self.settings.setValue("splitter", self.splitter.saveState())
        self.settings.setValue("watched", list(self.watched.keys()))
        self.log_panel.save(self.settings)

    def closeEvent(self, event) -> None:
        if self.is_logging():
            answer = QMessageBox.question(self, "RT Monitor", "Log devam ediyor. Durdurup çıkılsın mı?")
            if answer != QMessageBox.StandardButton.Yes:
                event.ignore()
                return
            self.sampler.stop(timeout=3.0)
        self._save_settings()
        super().closeEvent(event)

    # ------------------------------------------------------------------- ELF
    def _choose_elf(self) -> None:
        start = os.path.dirname(self.symbols.path) if self.symbols else self.settings.value("elf_dir", "", str)
        path, _ = QFileDialog.getOpenFileName(self, "ELF dosyası seç", start, "ELF (*.elf *.axf *.out);;Tüm dosyalar (*)")
        if path:
            self.settings.setValue("elf_dir", os.path.dirname(path))
            self._load_elf(path, restore=list(self.watched.keys()))

    def _reload_elf(self) -> None:
        if self.symbols:
            self._load_elf(self.symbols.path, restore=list(self.watched.keys()))

    def _load_elf(self, path: str, restore: list[str]) -> None:
        if self._loading:
            return
        self._loading = True
        self._pending_restore = restore
        self._update_controls()
        self.lbl_status.setText(f"ELF okunuyor: {os.path.basename(path)} …")
        signals = self._load_signals

        def work():
            try:
                symbols = load_elf(path, progress=lambda done, total: signals.progress.emit(done, total))
                signals.done.emit(symbols, "")
            except Exception as exc:
                signals.done.emit(None, f"{exc}")

        threading.Thread(target=work, name="elf-loader", daemon=True).start()

    def _on_load_progress(self, done: int, total: int) -> None:
        self.lbl_status.setText(f"ELF okunuyor… {done}/{total} derleme birimi")

    def _on_loaded(self, symbols, error: str) -> None:
        self._loading = False
        if symbols is None:
            self._update_controls()
            self.lbl_status.setText("ELF okunamadı")
            QMessageBox.critical(self, "ELF okunamadı", error)
            return

        self.symbols = symbols
        self.settings.setValue("elf_path", symbols.path)
        stamp = datetime.fromtimestamp(os.path.getmtime(symbols.path)).strftime("%d.%m.%Y %H:%M:%S")
        self.lbl_elf.setText(f"{symbols.path}   <span style='color:gray'>(derleme: {stamp})</span>")

        # Re-resolve watched variables: addresses may have moved after a rebuild.
        self.watched.clear()
        missing = []
        for path in self._pending_restore:
            node = symbols.find(path)
            leaf = node.to_leaf() if node else None
            if leaf is None:
                missing.append(path)
            else:
                self.watched[leaf.path] = leaf
        self._pending_restore = []

        self.var_tree.set_symbols(symbols, self.watched.keys())
        self.watch_table.set_leaves(list(self.watched.values()))
        self._update_controls()
        self.lbl_status.setText(f"{len(symbols.variables)} global/static değişken bulundu")
        if missing:
            QMessageBox.warning(
                self,
                "Bazı değişkenler bulunamadı",
                "Yeni ELF içinde olmayan değişkenler listeden çıkarıldı:\n\n" + "\n".join(missing[:30]),
            )

    # ------------------------------------------------------------- selection
    def _on_variable_toggled(self, node: VarNode, checked: bool) -> None:
        if self.is_logging():
            self.var_tree.set_checked(node.path, not checked)
            self.statusBar().showMessage("Log sırasında değişken listesi değiştirilemez. Önce logu durdurun.", 4000)
            return
        if checked:
            leaf = node.to_leaf()
            self.watched[leaf.path] = leaf
        else:
            self.watched.pop(node.path, None)
        self.watch_table.set_leaves(list(self.watched.values()))

    def _remove_watched(self, paths: list) -> None:
        if self.is_logging():
            return
        for path in paths:
            self.watched.pop(path, None)
            self.var_tree.set_checked(path, False)
        self.watch_table.set_leaves(list(self.watched.values()))

    # --------------------------------------------------------------- logging
    def is_logging(self) -> bool:
        return self.sampler is not None and self.sampler.active

    def _toggle_logging(self) -> None:
        if self.is_logging():
            self.sampler.stop(timeout=0)  # the UI timer notices when it has finished
            self.log_panel.set_stopping()
            self.lbl_status.setText("Durduruluyor…")
            return
        self._start_logging()

    def _start_logging(self) -> None:
        panel = self.log_panel
        if self.symbols is None:
            QMessageBox.information(self, "RT Monitor", "Önce bir ELF dosyası açın.")
            return
        if not self.watched:
            QMessageBox.information(self, "RT Monitor", "Loglamak için en az bir değişken işaretleyin.")
            return
        probe_id = panel.probe_id()
        if not probe_id:
            QMessageBox.information(self, "RT Monitor", "Bağlı bir probe yok. Probe'u takıp 'Yenile'ye basın.")
            return
        folder = panel.log_dir()
        try:
            os.makedirs(folder, exist_ok=True)
        except OSError as exc:
            QMessageBox.critical(self, "Log klasörü", f"Klasör oluşturulamadı:\n{exc}")
            return
        csv_path = os.path.join(folder, f"rtlog_{datetime.now():%Y%m%d_%H%M%S}.csv")

        if probe_id == SIM_ID:
            probe = SimProbe(self.symbols.path)
        else:
            probe = PyOcdProbe(probe_id, panel.target(), panel.swd_hz())
        self.sampler = Sampler(
            probe,
            list(self.watched.values()),
            period_s=panel.period_s(),
            csv_path=csv_path,
            csv_style=panel.csv_style(),
        )
        self._sampler_handled = False
        self.sampler.start()
        self._save_settings()
        self._update_controls()
        self.lbl_status.setText("Bağlanıyor…")

    def _on_ui_tick(self) -> None:
        sampler = self.sampler
        if sampler is None:
            return
        if sampler.state == "running" or not self._sampler_handled:
            self.watch_table.show_values(sampler.leaves, sampler.latest())
        if self._sampler_handled:
            return

        name = os.path.basename(sampler.csv_path)
        if sampler.state == "connecting":
            self.lbl_status.setText("Bağlanıyor…")
        elif sampler.state == "running":
            text = (
                f"● Kaydediliyor  {sampler.samples} örnek  ·  {sampler.rate_hz:.1f} Hz  ·  "
                f"{len(sampler.blocks)} okuma/örnek  ·  {sampler.read_errors} hata  ·  {name}"
            )
            if sampler.read_errors:
                text += f"  (son hata: {sampler.last_read_error})"
            self.lbl_status.setText(text)
        else:
            self._sampler_handled = True
            self._update_controls()
            if sampler.state == "error":
                self.lbl_status.setText(f"Hata: {sampler.error}")
                QMessageBox.critical(self, "Log durdu", sampler.error)
            else:
                self.lbl_status.setText(
                    f"Log tamamlandı: {sampler.samples} örnek, {sampler.elapsed_s:.1f} s, "
                    f"ort. {sampler.rate_hz:.1f} Hz  →  {sampler.csv_path}"
                )
