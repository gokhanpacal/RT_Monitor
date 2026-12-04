"""Left panel: searchable tree of the ELF's variables with check boxes on loggable ones."""
from __future__ import annotations

from PySide6.QtCore import Qt, QTimer, Signal
from PySide6.QtGui import QBrush, QColor
from PySide6.QtWidgets import QLabel, QLineEdit, QTreeWidget, QTreeWidgetItem, QVBoxLayout, QWidget

from ..core.elf_parser import MAX_ARRAY_CHILDREN, ElfSymbols, VarNode

NODE_ROLE = Qt.ItemDataRole.UserRole
CHECKED = Qt.CheckState.Checked
UNCHECKED = Qt.CheckState.Unchecked
GRAY = QBrush(QColor(140, 140, 140))

COL_NAME, COL_TYPE, COL_ADDR, COL_SIZE, COL_FILE = range(5)


class VariableTree(QWidget):
    """Emits `toggled(node, checked)` when the user ticks or unticks a variable.
    Children of structs and arrays are created only when their parent is expanded."""

    toggled = Signal(object, bool)

    def __init__(self, parent=None):
        super().__init__(parent)
        self._items_by_path: dict[str, QTreeWidgetItem] = {}
        self._checked: set[str] = set()
        self._quiet = False  # True while the code (not the user) changes check boxes

        layout = QVBoxLayout(self)
        layout.setContentsMargins(0, 0, 0, 0)
        self.search = QLineEdit()
        self.search.setPlaceholderText("Değişken ara…")
        self.search.setClearButtonEnabled(True)
        self._search_timer = QTimer(self)
        self._search_timer.setSingleShot(True)
        self._search_timer.setInterval(150)
        self._search_timer.timeout.connect(self.apply_filter)
        self.search.textChanged.connect(lambda _: self._search_timer.start())

        self.tree = QTreeWidget()
        self.tree.setHeaderLabels(["Değişken", "Tip", "Adres", "Boyut", "Dosya"])
        self.tree.setUniformRowHeights(True)
        self.tree.setAlternatingRowColors(True)
        self.tree.itemExpanded.connect(self._on_item_expanded)
        self.tree.itemChanged.connect(self._on_item_changed)
        self.tree.itemDoubleClicked.connect(self._on_item_double_clicked)
        header = self.tree.header()
        header.resizeSection(COL_NAME, 280)
        header.resizeSection(COL_TYPE, 170)
        header.resizeSection(COL_ADDR, 95)
        header.resizeSection(COL_SIZE, 50)

        layout.addWidget(QLabel("<b>ELF değişkenleri</b> — loglamak istediklerinizi işaretleyin"))
        layout.addWidget(self.search)
        layout.addWidget(self.tree, 1)

    # --- public --------------------------------------------------------------
    def set_symbols(self, symbols: ElfSymbols, checked_paths) -> None:
        self._checked = set(checked_paths)
        self._quiet = True
        self.tree.setUpdatesEnabled(False)
        self.tree.clear()
        self._items_by_path.clear()
        for node in symbols.variables:
            self.tree.addTopLevelItem(self._make_item(node))
        self.tree.setUpdatesEnabled(True)
        self._quiet = False
        self.apply_filter()

    def set_checked(self, path: str, checked: bool) -> None:
        """Changes a check box without emitting `toggled`."""
        if checked:
            self._checked.add(path)
        else:
            self._checked.discard(path)
        item = self._items_by_path.get(path)
        if item is not None:
            self._quiet = True
            item.setCheckState(0, CHECKED if checked else UNCHECKED)
            self._quiet = False

    def item_for(self, path: str) -> QTreeWidgetItem | None:
        """The tree item of a loggable variable, if it has been created (parent expanded)."""
        return self._items_by_path.get(path)

    def apply_filter(self) -> None:
        text = self.search.text().strip().lower()
        for i in range(self.tree.topLevelItemCount()):
            item = self.tree.topLevelItem(i)
            item.setHidden(bool(text) and text not in item.text(COL_NAME).lower())

    # --- internals -----------------------------------------------------------
    def _make_item(self, node: VarNode) -> QTreeWidgetItem:
        item = QTreeWidgetItem([node.name, node.type_label, f"0x{node.address:08X}", str(node.size), node.file])
        item.setData(0, NODE_ROLE, node)
        item.setToolTip(COL_NAME, node.path)
        if node.to_leaf() is not None:
            item.setFlags(item.flags() | Qt.ItemFlag.ItemIsUserCheckable)
            item.setCheckState(0, CHECKED if node.path in self._checked else UNCHECKED)
            self._items_by_path[node.path] = item
        elif node.has_children():
            item.setChildIndicatorPolicy(QTreeWidgetItem.ChildIndicatorPolicy.ShowIndicator)
        else:
            for col in range(5):
                item.setForeground(col, GRAY)
            item.setToolTip(COL_NAME, f"{node.path}\nBu tip loglanamaz")
        return item

    def _on_item_expanded(self, item: QTreeWidgetItem) -> None:
        if item.childCount() > 0:
            return
        node: VarNode = item.data(0, NODE_ROLE)
        if node is None:
            return
        self._quiet = True
        item.addChildren([self._make_item(child) for child in node.children()])
        total = node.array_length()
        if total > MAX_ARRAY_CHILDREN:
            more = QTreeWidgetItem([f"… ilk {MAX_ARRAY_CHILDREN} eleman gösteriliyor (toplam {total})"])
            more.setForeground(0, GRAY)
            more.setFlags(Qt.ItemFlag.NoItemFlags)
            item.addChild(more)
        self._quiet = False

    def _on_item_double_clicked(self, item: QTreeWidgetItem, column: int) -> None:
        if item.flags() & Qt.ItemFlag.ItemIsUserCheckable:
            item.setCheckState(0, UNCHECKED if item.checkState(0) == CHECKED else CHECKED)

    def _on_item_changed(self, item: QTreeWidgetItem, column: int) -> None:
        if column != 0 or self._quiet:
            return
        node: VarNode = item.data(0, NODE_ROLE)
        if node is None or not item.flags() & Qt.ItemFlag.ItemIsUserCheckable:
            return
        checked = item.checkState(0) == CHECKED
        if checked == (node.path in self._checked):
            return
        if checked:
            self._checked.add(node.path)
        else:
            self._checked.discard(node.path)
        self.toggled.emit(node, checked)
