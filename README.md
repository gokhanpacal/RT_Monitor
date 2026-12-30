<div align="center">

**🇬🇧 English** &nbsp;|&nbsp; [🇹🇷 Türkçe](README.tr.md)

<img src="01_Documents/images/banner.svg" alt="RT Monitor: watch a running MCU's variables live" width="100%">

<br>

![Version](https://img.shields.io/badge/version-v0.3.0-8B5CF6?style=for-the-badge)
![Windows](https://img.shields.io/badge/Windows-10%2B-0078D6?style=for-the-badge&logo=windows&logoColor=white)
![Qt](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)
![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
<br>
![Probes](https://img.shields.io/badge/probes-ST--Link%20%C2%B7%20J--Link%20%C2%B7%20CMSIS--DAP-F59E0B?style=for-the-badge)
![Languages](https://img.shields.io/badge/languages-11-0EA5E9?style=for-the-badge)
![Setup](https://img.shields.io/badge/setup-or%20portable%20zip-22C55E?style=for-the-badge)

### No breakpoints. No `printf`. No reset.

**Open the `.elf` → tick your variables → ▶ Start Logging.**<br>
While your firmware runs at full speed, its RAM streams over SWD into a live table, a plot and a CSV file.

[**⬇️ Download**](https://github.com/gokhanpacal/RT_Monitor/releases/latest) &nbsp;·&nbsp;
[**🚀 Quick start**](#-your-first-plot-in-30-seconds) &nbsp;·&nbsp;
[**✨ Features**](#-features) &nbsp;·&nbsp;
[**🧠 How it works**](#-how-it-works)

</div>

<br>

<p align="center">
  <img src="01_Documents/images/rt_monitor_demo.gif" alt="RT Monitor plotting the voltage of a potentiometer on a NUCLEO-G431KB live" width="100%">
  <br>
  <sub>🎥 <b>A real recording, not a simulation.</b> The potentiometer on a NUCLEO-G431KB is turned by hand while <code>pot_mv</code> is read at 100 Hz through the on-board STLINK-V3E.
  The steps in the curve come from the firmware, which updates the value every 100 ms.</sub>
</p>

---

## 🤔 Why RT Monitor?

You are tuning a PID loop, checking the noise on an ADC or chasing the state a state machine gets stuck in.
A breakpoint stops the whole system. A `printf` means changing the firmware and disturbing its timing.

**RT Monitor does the job in one window.** It finds your variables in the debug information of the ELF,
attaches to the probe and reads RAM in the background without touching the MCU. You add no code to your firmware.

## ✨ Features

<table>
<tr>
<td width="50%" valign="top">

### ⏯ The MCU never stops
The probe connects in *attach* mode: **no halt, no reset.** RAM is read over SWD in the background,
so interrupts, timers and control loops keep running exactly as before.

</td>
<td width="50%" valign="top">

### 🔍 Hand it the ELF, it does the rest
The built-in **ELF / DWARF 2–5** reader lists global, file-static and function-local `static` variables
with their addresses and types. Structs, unions, arrays and bitfields expand, and every member can be picked on its own.
Reads ELF files from GCC (STM32CubeIDE) and Keil ARMCC.

</td>
</tr>
<tr>
<td valign="top">

### 📈 Live plot with two measurement cursors
Plot **up to 8 variables** at once, each in a fixed color, with follow mode, auto Y and wheel zoom.
Two cursors show every variable's value at both points, their difference (**Δ**), **Δt** and **1/Δt (Hz)**.

</td>
<td valign="top">

### 💾 Every sample in a CSV
Each run starts a new `rtlog_YYYYMMDD_HHMMSS.csv`. Pick **Standard** (`,` / `.`) for Python and MATLAB,
or **Excel TR** (`;` / `,`), which opens correctly in Excel with Turkish regional settings.

</td>
</tr>
<tr>
<td valign="top">

### 🔌 Three probe families, nothing extra to install
**ST-Link** V2 / V2-1 / V3, **CMSIS-DAP** v1 (HID) and v2 (WinUSB), **J-Link**.
The drivers are built into the exe: no Python, no pyOCD, no libusb.

</td>
<td valign="top">

### 🚄 Smart reads
Variables that sit close together in memory are fetched in **a single USB read**. The real sample rate,
the reads per sample and the error count are shown live in the status bar.

</td>
</tr>
<tr>
<td valign="top">

### 🔁 Rebuild and carry on where you left off
**Reload** picks up the new addresses from the rebuilt ELF and keeps your selection. The last ELF,
the selected variables, the theme and all settings come back the next time you start the app.

</td>
<td valign="top">

### 🧰 Small things that matter
🌍 11 interface languages &nbsp;·&nbsp; 🌗 Light and dark theme &nbsp;·&nbsp; 🧪 try it without hardware with `--sim` &nbsp;·&nbsp;
🩺 a probe and driver report in one command with `--diag` &nbsp;·&nbsp; 🖱️ drag an `.elf` onto the exe to open it

</td>
</tr>
</table>

## 🚀 Your first plot in 30 seconds

1. **⬇️ Download** from the [latest release](https://github.com/gokhanpacal/RT_Monitor/releases/latest):
   - `RT_Monitor_v0.3.0_setup.exe` installs RT Monitor with Start menu shortcuts and an uninstaller, for all users or only for you.
   - `RT_Monitor_v0.3.0_win64.zip` is the portable version: extract it and run `RT_Monitor.exe`, keeping the Qt DLLs and subfolders next to it.

   The files are not signed, so Windows may show a SmartScreen warning the first time: click **More info → Run anyway**.
2. **🔨 Build your firmware with `-g`.** The Debug configuration of STM32CubeIDE already does.
3. **📂 Open ELF…** and pick `Debug/<project>.elf`.
4. **☑️ Tick your variables.** Type in the search box, tick the box or double-click the row.
5. **🔌 Choose the probe** and set the period (10 ms by default, about 100 Hz).
6. **▶ Start Logging**. That's it. 🎉

> [!NOTE]
> The interface starts in English. Pick another language from the box at the top right: Deutsch, Español, Français, Italiano,
> Português (Brasil), Türkçe, Русский, 简体中文, 日本語 or 한국어. It switches at once, no restart needed.

> [!TIP]
> No board at hand? `RT_Monitor.exe --sim` adds a simulated probe that returns the initial values stored in the ELF,
> so you can try the interface without any hardware.

> [!IMPORTANT]
> A probe can only be used by one program at a time. Close the debug session in STM32CubeIDE before you start logging.

### Supported probes

| Probe | What the PC needs |
|---|---|
| **ST-Link** V2 / V2-1 / V3 | The ST-Link USB driver (STSW-LINK009, also installed with STM32CubeIDE) |
| **CMSIS-DAP v2** (DAPLink, Pico debugprobe…) | Nothing, WinUSB loads by itself |
| **CMSIS-DAP v1** (HID) | Nothing |
| **J-Link** | The SEGGER J-Link software (the app uses `JLink_x64.dll`) |

## 📈 Plot and cursors

The **Plot** column of the table on the right picks which variables are drawn, and you can change it while logging.
The plot shows every sample written to the CSV, on the same time axis as the CSV.

| Mouse | What it does |
|---|---|
| **Left click** / drag | 🟡 Places or moves cursor 1 |
| **Right click** / drag | 🟢 Places or moves cursor 2 |
| **Wheel** | ⏱ Zooms time around the mouse pointer |
| **Ctrl + Wheel** | ↕ Zooms the Y axis |
| Drag with the **middle button** or **Ctrl + left button** | ✋ Pans the plot |
| Hover over the plot | 🔎 Shows the time and values of the nearest sample |

Cursors snap to the nearest sample. The cursor table shows enums by name and pointers in hex, with **Δt** and
**1/Δt** underneath. **Window** (1 s … 5 min or all), **Follow** and **Auto Y** set the view.
The plot keeps about 10 million values in memory. In longer logs the oldest samples drop off the plot, but **the CSV is always complete.**

## 🧪 Demo: NUCLEO-G431KB + potentiometer

The setup from the GIF is in the repository: [`03_Software/stm32_workspace/ADC_G431KBT6`](03_Software/stm32_workspace/ADC_G431KBT6).

- **Board:** NUCLEO-G431KB (STM32G431KB with an on-board STLINK-V3E)
- **Wiring:** the potentiometer's outer pins to 3V3 and GND, its wiper to **PA0** (ADC1_IN1)
- **Firmware:** every 100 ms it averages 8 ADC samples, stores the result in three globals,
  prints the same values to the VCP at 115200 baud and toggles the green LED.

```c
volatile uint16_t pot_raw     = 0;  /* raw ADC value, 0..4095 */
volatile uint32_t pot_mv      = 0;  /* pot voltage in mV, 0..3300 */
volatile uint8_t  pot_percent = 0;  /* pot position in %, 0..100 */
```

Build the project in STM32CubeIDE and flash the board, open `Debug/ADC_G431KBT6.elf` in RT Monitor,
tick the three variables and turn the pot.

> [!NOTE]
> A global or `static` variable is all RT Monitor needs: there is no logging code to add to your firmware.
> `volatile` makes sure the value stays current in RAM when optimization is on.

## 🧠 How it works

```mermaid
flowchart TD
    ELF["📦 firmware.elf<br/>DWARF debug info"] --> PARSER["🔍 ELF / DWARF reader"]
    PARSER --> TREE["🌳 Variable tree<br/>name · type · address"]
    TREE -->|"selected"| SAMPLER["⏱ Sampler<br/>merges nearby addresses"]
    SAMPLER <-->|"memory reads"| PROBE["🔌 ST-Link · J-Link · CMSIS-DAP"]
    PROBE <-->|"SWD · attach, no halt"| MCU["⚙️ Cortex-M RAM"]
    SAMPLER --> CSV["💾 rtlog_*.csv"]
    SAMPLER --> UI["📈 Table · plot · cursors"]
```

1. The **ELF / DWARF reader** extracts the name, type, address and size of every variable.
2. When you tick variables, the **sampler** builds a read plan: variables that sit next to each other in memory are fetched in one read.
3. Every period, the plan runs over SWD through the **probe driver**. The core is never halted.
4. The raw bytes are decoded by type (integer, float, enum, bitfield…) and go to the **CSV**, the **table** and the **plot** at the same time.

### CSV output

```csv
time_s,pot_raw,pot_mv,pot_percent
0.000000,2482,2000,61
0.010879,2482,2000,61
0.020862,2605,2099,64
0.030914,2731,2200,67
```

The first column is the time since the start of the log, in seconds. The other columns are named after
the full path of each variable, such as `g_motor.pid.kp`, `buf[3]` or `function::counter`.

<details>
<summary><b>📋 Supported types</b></summary>

<br>

8 / 16 / 32 / 64-bit integers, `float`, `double`, `bool`, `enum`, pointers and bitfields,
including those inside structs, unions and arrays. Global, file-static and function-local `static`
variables (listed as `function::variable`) are shown.

</details>

<details>
<summary><b>🩺 Troubleshooting</b></summary>

<br>

- **The probe is not listed:** create a diagnostic report. It lists USB devices, drivers, the J-Link DLL and the connected probes.
  ```powershell
  .\RT_Monitor.exe --diag report.txt
  ```
- **The probe is listed but will not connect:** close any program that holds it, such as an STM32CubeIDE debug session or STM32CubeProgrammer.
- **Reads stop when the MCU sleeps (WFI / STOP):** enable `HAL_DBGMCU_EnableDBGSleepMode()` and its siblings in the firmware.
- **J-Link will not connect:** type the chip name into **Target**, for example `STM32F407VG`. Only J-Link uses this field.
- **Logging stopped by itself:** logging stops after 20 read errors in a row. Check the cable and the board's power.
- **The rate is lower than expected:** the reachable rate depends on the probe and on how the selected variables are spread in memory. The status bar shows the real rate.

</details>

## 📁 Repository layout

```text
RT_Monitor/
├── 01_Documents/
│   └── images/                README images
├── 03_Software/
│   ├── Qt/                    ⭐ C++ / Qt 6 version (recommended)
│   ├── PyQt/                  Python / PySide6 + pyOCD version
│   └── stm32_workspace/
│       └── ADC_G431KBT6/      Demo firmware (NUCLEO-G431KB + pot)
└── 04_Release/
    ├── Qt/RT_Monitor_v0.3.0/  ⬅️ Ready-to-run exe, start here
    └── PyQt/RT_Monitor_v0.1.0/
```

### Two versions, one CSV format

| | **Qt / C++** ⭐ | PyQt / Python |
|---|:---:|:---:|
| Latest release | **v0.3.0** | v0.1.0 |
| Live plot and cursors | ✅ | ➖ |
| Probe access | Built-in drivers (WinUSB, HID, J-Link DLL) | pyOCD |
| Release folder size | **≈ 28 MB** | ≈ 111 MB |
| CSV format | same | same |
| Details (in Turkish) | [03_Software/Qt](03_Software/Qt/README.md) | [03_Software/PyQt](03_Software/PyQt/README.md) |

## 🔧 Building from source

You need Qt 6.2 for MinGW 64-bit, CMake and Ninja (all come with the Qt installer).

```powershell
cd 03_Software\Qt
.\build_release.ps1
```

The script builds in Release mode, runs the tests (`test_core`, `test_ui`), collects the Qt DLLs with `windeployqt`
and creates the `04_Release\Qt\RT_Monitor_v<version>` folder. Next to it go `RT_Monitor_v<version>_win64.zip` and,
when [Inno Setup 6](https://jrsoftware.org/isinfo.php) is installed, the `RT_Monitor_v<version>_setup.exe` installer,
both for the GitHub Release. For paths, parameters and tests, see
[03_Software/Qt/README.md](03_Software/Qt/README.md) (in Turkish).

## 📜 Releases

The installers and ready-to-run zips are on the [Releases page](https://github.com/gokhanpacal/RT_Monitor/releases/latest).

| Version | Highlights |
|---|---|
| **Qt v0.3.0** | 🌍 11 interface languages, switched live · 📦 Windows installer · 🎨 app icon and version info |
| **Qt v0.2.0** | 📈 Live plot (up to 8 variables), follow / auto Y / zoom, two measurement cursors (Δ, Δt, 1/Δt), nearest-sample readout on hover |
| **Qt v0.1.0** | ⚙️ Ported to C++ / Qt 6: built-in ELF / DWARF reader, ST-Link, CMSIS-DAP and J-Link drivers |
| **PyQt v0.1.0** | 🐣 First release: PySide6 interface, probe access through pyOCD, CSV logging |

## ⚖️ License

RT Monitor is under the [MIT license](LICENSE). Third-party parts keep their own licenses: Qt and the other libraries
in the release packages, and ST's HAL and CMSIS files in the demo firmware.

<div align="center">

<br>

**🔬 Look inside your firmware, without stopping it.**

<sub>Made by embedded developers, for embedded developers.</sub>

</div>
