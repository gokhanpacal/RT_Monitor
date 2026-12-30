# RT_Monitor (Qt / C++)

**🇬🇧 English** | [🇹🇷 Türkçe](README.tr.md)

The version of RT_Monitor written in C++ and Qt 6. It does the same job as the version in `03_Software/PyQt`:
**choose an .elf → tick variables → log their values to a CSV while the MCU runs.**

The MCU is not halted or reset: the probe connects in attach mode and reads RAM over SWD in the background.
Python, pyOCD and libusb are not needed. The ELF/DWARF reader and the probe drivers are part of the program.

## The program

Ready-made builds are on the [GitHub Releases](https://github.com/gokhanpacal/RT_Monitor/releases/latest) page in two forms:

- `RT_Monitor_v<version>_setup.exe`: the installer. It installs the program in `Program Files\RT Monitor` (or, without
  administrator rights, in `%LOCALAPPDATA%\Programs` for that user only) and adds the Start menu shortcuts
  **RT Monitor** and **RT Monitor (simulator)** and, if you want, a desktop shortcut. The program can be removed from
  the Apps list in Windows. The installer of a new version installs over the old one.
- `RT_Monitor_v<version>_win64.zip`: the portable version. Extract it and run `RT_Monitor.exe`.

The folder in the zip is also in the repository: `04_Release\Qt\RT_Monitor_v<version>\RT_Monitor.exe`.
To use it on another computer, copy **the whole `RT_Monitor_v<version>` folder**. The exe needs the Qt DLLs next to it
and the subfolders such as `platforms`, `styles` and `translations`.

The probe drivers must be installed on that computer:

| Probe | What it needs |
|---|---|
| ST-Link V2 / V2-1 / V3 | The ST-Link USB driver (STSW-LINK009, also installed with CubeIDE) |
| CMSIS-DAP v2 (DAPLink, Pico debugprobe etc.) | No extra driver (WinUSB loads by itself) |
| CMSIS-DAP v1 (HID) | No extra driver |
| J-Link | The SEGGER J-Link software (the program uses `JLink_x64.dll`) |

If the probe is not listed, this command writes a diagnostic report (USB devices, drivers, the J-Link DLL, connected
probes):

```powershell
..\..\04_Release\Qt\RT_Monitor_v0.3.0\RT_Monitor.exe --diag report.txt
```

## Building

You need Qt 6.2 MinGW 64-bit, Qt's MinGW 8.1 compiler, CMake and Ninja (all come with the Qt installer).
The default paths are `C:\Qt\6.2.0\mingw81_64` and `C:\Qt\Tools\...`. If yours are different, pass them to the script
as parameters (`-QtDir`, `-MinGWDir`, `-CMakeDir`, `-NinjaDir`, and `-InnoDir` for the installer).

To make the release package (in this folder):

```powershell
.\build_release.ps1
```

The script builds in Release mode, runs the tests, collects the Qt DLLs with `windeployqt`, puts Qt's
`qtbase_<language>.qm` translation for each interface language in the `translations` folder and creates the
`04_Release\Qt\RT_Monitor_v<version>` folder. Next to it go the two files to upload to the GitHub Release (neither is
added to git):

- `RT_Monitor_v<version>_win64.zip`: that folder as a zip.
- `RT_Monitor_v<version>_setup.exe`: the installer, made from the `installer\rt_monitor.iss` script. This needs
  [Inno Setup 6](https://jrsoftware.org/isinfo.php) (`winget install JRSoftware.InnoSetup`). The script finds
  `ISCC.exe` by itself; if it is somewhere else, pass its folder with `-InnoDir`. Without Inno Setup this step is
  skipped with a warning.

The version number is the value of `project(RT_Monitor VERSION ...)` in `CMakeLists.txt`; the version on the
Properties > Details tab of the exe and the version of the installer come from there too. If you increase it, older
versions stay in place; if you do not, the same folder is deleted and created again.

The application icon is drawn from `resources\rt_monitor.svg`: `rt_monitor.ico` (16–256 px) is embedded in the exe,
the window and taskbar icon comes from the `icon_*.png` files. If the icon changes, make these files again from the SVG.

In Qt Creator, open `CMakeLists.txt` and select the Qt 6.2 MinGW 64-bit kit.
Qt 5.15 is not supported: without Qt 6, CMake stops with an error that mentions `Qt6Config.cmake`.

## Running

```powershell
RT_Monitor.exe [file.elf] [--sim] [--diag report.txt]
```

- `file.elf`: loads this ELF at the start (dragging an `.elf` file onto the exe also works).
- `--sim`: adds a simulated probe to the list, to try the program without hardware. It returns the initial values
  stored in the ELF.
- `--diag report.txt`: writes a diagnostic report without opening the window.

## Using it

1. Choose your firmware's `.elf` file with **Open ELF…** (in CubeIDE usually `Debug/<project>.elf`).
   The project must be built with `-g` (debug information).
2. Tick the variables you want to log in the tree on the left. You can expand structs, arrays and bitfields and pick
   their members one by one. A double-click also ticks a variable.
3. Choose the probe at the bottom (ST-Link, J-Link or CMSIS-DAP) and set the SWD speed, the period and the log folder.
4. **Start Logging**. The table on the right shows the current values. Every start creates a new
   `rtlog_YYYYMMDD_HHMMSS.csv` file.
5. If you have rebuilt the firmware, press **Reload**. Your selection is kept and the addresses are updated.

## Plot and cursors

Variables whose box is ticked in the **Plot** column of the table on the right are drawn in the plot below. Newly added
variables are ticked automatically. At most 8 variables are drawn at once; each gets a fixed color, shown in the table
and the cursor table. You can change these boxes while logging (only the drawing changes, not the log). The plot shows
every sample written to the CSV, and its time axis is the same as `time_s` in the CSV. After the log stops, the data
stays in the plot; the next **Start Logging** clears it.

- **Window**: the time range shown while Follow is on (1 s … 5 min or all).
- **Follow**: shows the latest samples, the plot scrolls while logging. Zooming or panning turns it off.
- **Auto Y**: scales the Y axis to the visible values. Zooming Y with Ctrl+Wheel turns it off.
- **Reset View**: turns Follow and Auto Y on again.

With the mouse:

| Action | Result |
|---|---|
| Left click / drag | Places or moves cursor 1 |
| Right click / drag | Places or moves cursor 2 |
| Click near a cursor and drag | Moves that cursor |
| Wheel | Zooms time in or out around the mouse pointer |
| Ctrl+Wheel | Zooms the Y axis in or out |
| Drag with the middle button or Ctrl+left button | Pans the plot |
| Hover over the plot | Shows the time and values of the nearest sample |

Cursors snap to the nearest sample. The cursor table on the right shows the value of each plotted variable at cursor 1
and cursor 2 and their difference (Δ = 2 − 1); enums are shown by name and pointers in hex. Below the table are Δt and
1/Δt (Hz). **Clear Cursors** removes both cursors.

The plot keeps about 10 million values in memory (divided by the number of variables, for example 1 million samples with
10 variables). In longer logs the oldest samples drop off the plot; the CSV file is always complete.

Choose **Light theme** or **Dark theme** at the top right.

The last ELF, the selected variables, the theme, the language and the settings are restored at the next start. They are
kept apart from the settings of the PyQt version (`HKCU\Software\RT_Monitor\RT_Monitor_Qt`).

## Language

Choose the interface language in the box at the top right, next to the theme box: English, Deutsch, Español, Français,
Italiano, Português (Brasil), Türkçe, Русский, 简体中文, 日本語 and 한국어. Each language is listed under its own name, so
you can find it whichever language is selected.

- The interface starts in English; the language of Windows is not used.
- The choice applies at once, without restarting the program. It is stored in the settings (`language`) and restored
  at the next start.
- Qt's own texts (the Yes/No/Cancel buttons in message boxes, `--help`) follow the chosen language too. They come from
  the `qtbase_<language>.qm` files in the `translations` folder next to the exe. The `--diag` report is also written in
  the stored language.
- The language only changes the texts on the screen. The CSV file is the same in every language: the column names, the
  `time_s` column, the `rtlog_YYYYMMDD_HHMMSS.csv` file name, the separators and the decimal marks do not change. Only the
  names of the two format options are translated.
- Error messages from the probe stay in the language that was active when they occurred.

The texts in the code are in English. The translations are in the `translations/rt_monitor_<language>.ts` files (edit
them with Qt Linguist) and are embedded in the exe as `.qm` when it is built. After changing or adding a text in the code,
update the `.ts` files with this command, then complete the missing translations in Qt Linguist:

```powershell
cmake --build build --target update_translations
```

To add a language, add `translations/rt_monitor_<code>.ts` to the `RTM_TS_FILES` list in `CMakeLists.txt` and the language
code and the language's own name to the list in `src/ui/language.cpp`, then run the command above.

## CSV format

The first column is `time_s` (seconds since the start of the log). The other columns are the variable names, for example
`g_motor.pid.kp` or `buf[3]`. The files have the same format as those of the PyQt version.

- **Standard**: `,` separator, `.` decimal mark (for Python, MATLAB and other tools)
- **Excel TR**: `;` separator, `,` decimal mark (opens correctly in Turkish Excel with a double-click)

## Notes

- A probe can only be used by one program at a time. Close the CubeIDE debug session before logging.
- The **Target** field is only used for J-Link: type the chip name (for example `STM32F407VG`). `cortex_m` connects as
  a generic Cortex-M. ST-Link and CMSIS-DAP do not use this field.
- If the MCU goes to sleep (WFI/STOP), the firmware must enable `HAL_DBGMCU_EnableDBGSleepMode()` and its siblings
  to keep debug access.
- The sample rate you can reach depends on the probe and the selected variables. Variables close to each other are
  fetched in one USB read. The status bar shows the real rate. Logging stops after 20 read errors in a row.
- Supported types: 8/16/32/64-bit integers, float, double, bool, enum, pointer and bitfield (also inside structs, unions
  and arrays). Global, file-static and function-local `static` variables (as `function::variable`) are listed.
  ELF files from GCC (CubeIDE) and Keil ARMCC can be read.

## Tests

`build_release.ps1` also runs the tests. To run them by hand (in this folder, after building):

```powershell
$env:QT_QPA_PLATFORM = "offscreen"; ctest --test-dir build --output-on-failure
```

- `test_core`: the ELF/DWARF reader (compared one to one with the output of the PyQt version), the read plan, CSV number
  formats, the sampler, the plot history and probe error cases.
- `test_ui`: opens the window without a screen, selects variables, logs with the simulated probe, tries the plot
  selection, cursor readouts, zooming and moving a cursor with the mouse, changes the theme and checks that the settings
  are restored. It also checks that the default language is English, that every language can be selected, the Turkish and
  German labels, Qt's own buttons and that the chosen language comes back after a restart.
  With `RTM_SCREENSHOT_LANG=<folder>` it saves a picture of the window in every language.

The tests use two ELF files built from `tests/fixtures/sample.c` (GCC 7 / DWARF 4 and GCC 14 / DWARF 5).
The `*.expected.txt` files are the variable lists that the PyQt version reads from these ELF files.
The `elfdump` tool writes the variable list of an ELF in the same format (`elfdump file.elf`).

## Files

| File | Purpose |
|---|---|
| `src/core/` | **Core without a user interface** (QtCore only) |
| `core/elf_file.*`, `core/dwarf.*` | ELF sections and the DWARF 2–5 reader |
| `core/symbols.*` | Finds variables, types and addresses, decodes values |
| `core/probe.*` | Probe interface, probe list, simulated probe |
| `core/stlink.*`, `core/cmsis_dap.*`, `core/jlink.*` | Probe drivers |
| `core/win_usb.*` | Finds USB devices, WinUSB / HID access |
| `core/sampler.*` | Periodic reads, merging reads and writing the CSV |
| `core/history.*` | Samples kept in memory for the plot |
| `core/diagnostics.*` | The `--diag` report |
| `src/ui/` | **Qt Widgets interface** |
| `ui/main_window.*` | Main window, connects the core and the panels |
| `ui/variable_tree.*` | Left panel: searchable variable tree |
| `ui/watch_table.*` | Right panel: logged variables, their current values and the plot selection |
| `ui/plot_view.*` | Plot drawing, zooming, cursors (QPainter) |
| `ui/plot_panel.*` | Bottom panel: plot, view buttons and cursor table |
| `ui/log_panel.*` | Bottom panel: probe, period, log folder, start/stop |
| `ui/theme.*` | Light / dark theme |
| `ui/language.*` | Interface languages and loading the translations |
| `src/main.cpp` | Entry point |
| `translations/` | Translation files (`rt_monitor_<language>.ts`) |
| `resources/` | Application icon (SVG source, `.ico`, PNGs) and the exe's Windows resources (icon, version information) |
| `installer/` | Inno Setup script (`rt_monitor.iss`) |
| `tests/` | Tests, `elfdump` and the test ELF files |
| `build_release.ps1` | Makes the release package (folder, zip, installer) |
