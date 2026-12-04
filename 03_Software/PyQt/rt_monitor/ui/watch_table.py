"""Right panel: the variables chosen for logging, with their live values."""
from __future__ import annotations

from PySide6.QtCore import Qt, Signal
from PySide6.QtGui import QFont
from PySide6.QtWidgets import (
    QAbstractItemView,
    QHBoxLayout,
    QHeaderView,
    QLabel,
    QPushButton,
    QTableWidget,
    QTableWidgetItem,
    QVBoxLayout,
    QWidget,
)

TCOL_NAME, TCOL_TYPE, TCOL_ADDR, TCOL_VALUE = range(4)


class WatchTable(QWidget):
    """Emits `remove_requested(paths)` when the user removes rows."""

    remove_requested = Signal(list)

    def __init__(self, parent=None):
        super().__init__(parent)
        self._paths: list[str] = []

        layout = QVBoxLayout(self)
        layout.setContentsMargins(0, 0, 0, 0)
        self.label = QLabel()
        self.table = QTableWidget(0, 4)
        self.table.setHorizontalHeaderLabels(["Değişken", "Tip", "Adres", "Değer"])
        self.table.setEditTriggers(QAbstractItemView.EditTrigger.NoEditTriggers)
        self.table.setSelectionBehavior(QAbstractItemView.SelectionBehavior.SelectRows)
        self.table.verticalHeader().setVisible(False)
        self.table.verticalHeader().setDefaultSectionSize(24)
        self.table.setWordWrap(False)
        self.table.setAlternatingRowColors(True)
        th = self.table.horizontalHeader()
        th.setSectionResizeMode(TCOL_NAME, QHeaderView.ResizeMode.Stretch)
        th.setSectionResizeMode(TCOL_TYPE, QHeaderView.ResizeMode.ResizeToContents)
        th.setSectionResizeMode(TCOL_ADDR, QHeaderView.ResizeMode.ResizeToContents)
        th.setSectionResizeMode(TCOL_VALUE, QHeaderView.ResizeMode.Interactive)
        th.resizeSection(TCOL_VALUE, 160)

        buttons = QHBoxLayout()
        self.btn_remove = QPushButton("Seçileni Kaldır")
        self.btn_remove.clicked.connect(self._remove_selected)
        self.btn_clear = QPushButton("Tümünü Kaldır")
        self.btn_clear.clicked.connect(lambda: self.remove_requested.emit(list(self._paths)))
        buttons.addWidget(self.btn_remove)
        buttons.addWidget(self.btn_clear)
        buttons.addStretch(1)

        layout.addWidget(self.label)
        layout.addWidget(self.table, 1)
        layout.addLayout(buttons)
        self.set_leaves([])

    def set_leaves(self, leaves) -> None:
        self._paths = [leaf.path for leaf in leaves]
        self.table.setRowCount(len(leaves))
        mono = QFont("Consolas")
        for row, leaf in enumerate(leaves):
            value_item = QTableWidgetItem("")
            value_item.setTextAlignment(Qt.AlignmentFlag.AlignRight | Qt.AlignmentFlag.AlignVCenter)
            value_item.setFont(mono)
            self.table.setItem(row, TCOL_NAME, QTableWidgetItem(leaf.path))
            self.table.setItem(row, TCOL_TYPE, QTableWidgetItem(leaf.type_name))
            self.table.setItem(row, TCOL_ADDR, QTableWidgetItem(f"0x{leaf.address:08X}"))
            self.table.setItem(row, TCOL_VALUE, value_item)
        self.label.setText(f"<b>Loglanacak değişkenler</b> ({len(leaves)})")

    def show_values(self, leaves, values) -> None:
        for row, (leaf, value) in enumerate(zip(leaves, values)):
            item = self.table.item(row, TCOL_VALUE)
            if item is not None and value is not None:
                item.setText(leaf.format(value))

    def value_text(self, row: int) -> str:
        item = self.table.item(row, TCOL_VALUE)
        return item.text() if item is not None else ""

    def set_editable(self, editable: bool) -> None:
        self.btn_remove.setEnabled(editable)
        self.btn_clear.setEnabled(editable)

    def _remove_selected(self) -> None:
        rows = sorted({index.row() for index in self.table.selectedIndexes()})
        paths = [self._paths[row] for row in rows if row < len(self._paths)]
        if paths:
            self.remove_requested.emit(paths)
