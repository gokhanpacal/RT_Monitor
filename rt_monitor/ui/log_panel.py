"""Bottom panel: probe selection, sampling period, log folder, CSV format, start/stop."""
from __future__ import annotations

import os

from PySide6.QtCore import QSettings, Qt, Signal
from PySide6.QtGui import QFont
from PySide6.QtWidgets import (
    QComboBox,
    QDoubleSpinBox,
    QFileDialog,
    QGridLayout,
    QGroupBox,
    QHBoxLayout,
    QLabel,
    QLineEdit,
    QPushButton,
    QSpinBox,
)

from ..core.probe import list_probes
from ..core.sampler import CSV_EXCEL_TR, CSV_STANDARD

DEFAULT_LOG_DIR = os.path.join(os.path.expanduser("~"), "Documents", "RT_Monitor_Logs")


class LogPanel(QGroupBox):
    start_stop_clicked = Signal()

    def __init__(self, include_sim: bool = False, parent=None):
        super().__init__("Bağlantı ve Log", parent)
        self.include_sim = include_sim

        self.combo_probe = QComboBox()
        self.combo_probe.setMinimumWidth(320)
        self.btn_refresh = QPushButton("Yenile")
        self.btn_refresh.setToolTip("Bağlı probe'ları tekrar ara")
        self.btn_refresh.clicked.connect(lambda: self.refresh_probes())
        self.edit_target = QLineEdit("cortex_m")
        self.edit_target.setToolTip(
            "pyOCD hedef adı. Çoğu STM32 için 'cortex_m' yeterlidir;\n"
            "sorun olursa çipin adını yazın (ör. stm32f407vg, stm32g474re)."
        )
        self.spin_swd = QSpinBox()
        self.spin_swd.setRange(100, 24000)
        self.spin_swd.setSingleStep(500)
        self.spin_swd.setValue(4000)
        self.spin_swd.setSuffix(" kHz")
        self.spin_period = QDoubleSpinBox()
        self.spin_period.setRange(1, 60000)
        self.spin_period.setDecimals(0)
        self.spin_period.setValue(10)
        self.spin_period.setSuffix(" ms")
        self.lbl_rate = QLabel()
        self.spin_period.valueChanged.connect(self._update_rate_label)
        self.edit_dir = QLineEdit(DEFAULT_LOG_DIR)
        self.btn_dir = QPushButton("…")
        self.btn_dir.setFixedWidth(30)
        self.btn_dir.clicked.connect(self._choose_dir)
        self.combo_csv = QComboBox()
        self.combo_csv.addItem("Standart  ( ,  ve  . )", CSV_STANDARD)
        self.combo_csv.addItem("Excel TR  ( ;  ve  , )", CSV_EXCEL_TR)
        self.btn_start = QPushButton()
        self.btn_start.setMinimumHeight(44)
        bold = QFont()
        bold.setBold(True)
        bold.setPointSize(bold.pointSize() + 1)
        self.btn_start.setFont(bold)
        self.btn_start.clicked.connect(self.start_stop_clicked.emit)

        grid = QGridLayout(self)
        probe_row = QHBoxLayout()
        probe_row.addWidget(self.combo_probe, 1)
        probe_row.addWidget(self.btn_refresh)
        grid.addWidget(QLabel("Probe:"), 0, 0)
        grid.addLayout(probe_row, 0, 1, 1, 4)
        grid.addWidget(QLabel("Hedef:"), 0, 5)
        grid.addWidget(self.edit_target, 0, 6)
        grid.addWidget(QLabel("SWD:"), 0, 7)
        grid.addWidget(self.spin_swd, 0, 8)
        grid.addWidget(QLabel("Periyot:"), 1, 0)
        grid.addWidget(self.spin_period, 1, 1)
        grid.addWidget(self.lbl_rate, 1, 2)
        grid.addWidget(QLabel("Log klasörü:"), 1, 3, alignment=Qt.AlignmentFlag.AlignRight)
        grid.addWidget(self.edit_dir, 1, 4, 1, 3)
        grid.addWidget(self.btn_dir, 1, 7)
        grid.addWidget(self.combo_csv, 1, 8)
        grid.addWidget(self.btn_start, 0, 9, 2, 1)
        grid.setColumnStretch(1, 1)
        grid.setColumnStretch(4, 1)
        grid.setColumnMinimumWidth(9, 170)

        self._update_rate_label()
        self.set_state(running=False, busy=False)

    # --- values --------------------------------------------------------------
    def probe_id(self):
        return self.combo_probe.currentData()

    def target(self) -> str:
        return self.edit_target.text().strip() or "cortex_m"

    def swd_hz(self) -> int:
        return self.spin_swd.value() * 1000

    def period_s(self) -> float:
        return self.spin_period.value() / 1000.0

    def log_dir(self) -> str:
        return self.edit_dir.text().strip() or DEFAULT_LOG_DIR

    def csv_style(self) -> str:
        return self.combo_csv.currentData()

    # --- state ---------------------------------------------------------------
    def set_state(self, running: bool, busy: bool) -> None:
        """running: a log is active. busy: an ELF is loading."""
        idle = not running and not busy
        for widget in (
            self.combo_probe,
            self.btn_refresh,
            self.edit_target,
            self.spin_swd,
            self.spin_period,
            self.edit_dir,
            self.btn_dir,
            self.combo_csv,
        ):
            widget.setEnabled(idle)
        self.btn_start.setEnabled(not busy)
        self.btn_start.setText("■  Logu Durdur" if running else "▶  Logu Başlat")

    def set_stopping(self) -> None:
        self.btn_start.setEnabled(False)

    def refresh_probes(self, preferred: str = "") -> None:
        previous = self.combo_probe.currentData() or preferred
        self.combo_probe.clear()
        probes = list_probes(include_sim=self.include_sim)
        for p in probes:
            self.combo_probe.addItem(p.description, p.unique_id)
        if not probes:
            self.combo_probe.addItem("Probe bulunamadı — ST-Link / J-Link takılı mı?", None)
        index = self.combo_probe.findData(previous) if previous else -1
        if index >= 0:
            self.combo_probe.setCurrentIndex(index)

    # --- settings ------------------------------------------------------------
    def restore(self, s: QSettings) -> None:
        self.edit_target.setText(s.value("target", "cortex_m", str))
        self.spin_swd.setValue(int(s.value("swd_khz", 4000)))
        self.spin_period.setValue(float(s.value("period_ms", 10)))
        self.edit_dir.setText(s.value("log_dir", DEFAULT_LOG_DIR, str))
        index = self.combo_csv.findData(s.value("csv_style", CSV_STANDARD, str))
        self.combo_csv.setCurrentIndex(max(index, 0))

    def save(self, s: QSettings) -> None:
        s.setValue("target", self.target())
        s.setValue("swd_khz", self.spin_swd.value())
        s.setValue("period_ms", self.spin_period.value())
        s.setValue("log_dir", self.log_dir())
        s.setValue("csv_style", self.csv_style())
        if self.probe_id():
            s.setValue("probe", self.probe_id())

    # --- internals -----------------------------------------------------------
    def _update_rate_label(self) -> None:
        self.lbl_rate.setText(f"≈ {1000.0 / self.spin_period.value():g} Hz")

    def _choose_dir(self) -> None:
        folder = QFileDialog.getExistingDirectory(self, "Log klasörü seç", self.edit_dir.text())
        if folder:
            self.edit_dir.setText(folder)
