"""RT Monitor: pick an ELF, select variables, log them live from the MCU over SWD.

Usage:
    py -3.11 main.py              # normal
    py -3.11 main.py --sim        # adds a simulated probe (no hardware needed)
    py -3.11 main.py firmware.elf
    py -3.11 main.py --diag rapor.txt   # probe/driver report, no window
"""
import argparse
import os
import sys


def main() -> int:
    # The windowed exe has no console: give libraries somewhere harmless to print to.
    if sys.stdout is None:
        sys.stdout = open(os.devnull, "w", encoding="utf-8")
    if sys.stderr is None:
        sys.stderr = open(os.devnull, "w", encoding="utf-8")

    parser = argparse.ArgumentParser(description="RT Monitor")
    parser.add_argument("elf", nargs="?", help="açılışta yüklenecek ELF dosyası")
    parser.add_argument("--sim", action="store_true", help="donanımsız deneme için simülasyon probe'u ekle")
    parser.add_argument("--diag", metavar="DOSYA", help="probe/sürücü raporunu dosyaya yaz ve çık")
    args = parser.parse_args()

    if args.diag:
        from rt_monitor.core.diagnostics import report

        with open(args.diag, "w", encoding="utf-8") as stream:
            stream.write(report(args.elf) + "\n")
        return 0

    import PySide6
    from PySide6.QtCore import QTranslator
    from PySide6.QtWidgets import QApplication

    from rt_monitor.ui.main_window import MainWindow

    app = QApplication(sys.argv)
    app.setApplicationName("RT Monitor")
    app.setStyle("Fusion")
    translator = QTranslator(app)  # Turkish texts for Qt's own buttons and dialogs
    if translator.load("qtbase_tr", os.path.join(os.path.dirname(PySide6.__file__), "translations")):
        app.installTranslator(translator)
    window = MainWindow(sim=args.sim, elf_path=args.elf)
    window.show()
    return app.exec()


if __name__ == "__main__":
    sys.exit(main())
