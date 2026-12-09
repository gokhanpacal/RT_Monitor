<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="de" sourcelanguage="en">
<context>
    <name>Diagnostics</name>
    <message>
        <source>%1 (kernel %2, %3)</source>
        <translation>%1 (Kernel %2, %3)</translation>
    </message>
    <message>
        <source>USB debug devices:</source>
        <translation>USB-Debug-Geräte:</translation>
    </message>
    <message>
        <source>%1:%2%3  %4  [%5]  driver=%6  WinUSB=%7</source>
        <translation>%1:%2%3  %4  [%5]  Treiber=%6  WinUSB=%7</translation>
    </message>
    <message>
        <source>no</source>
        <comment>WinUSB=no</comment>
        <translation>nein</translation>
    </message>
    <message>
        <source>yes</source>
        <comment>WinUSB=yes</comment>
        <translation>ja</translation>
    </message>
    <message>
        <source>Could not list the USB devices: %1</source>
        <translation>USB-Geräte konnten nicht aufgelistet werden: %1</translation>
    </message>
    <message>
        <source>(none)</source>
        <translation>(keine)</translation>
    </message>
    <message>
        <source>Connected probes: %1</source>
        <translation>Angeschlossene Probes: %1</translation>
    </message>
    <message>
        <source>Warning: %1</source>
        <translation>Warnung: %1</translation>
    </message>
    <message>
        <source>ELF: %1 -&gt; %2 variables</source>
        <translation>ELF: %1 -&gt; %2 Variablen</translation>
    </message>
    <message>
        <source>Could not read the ELF: %1</source>
        <translation>ELF konnte nicht gelesen werden: %1</translation>
    </message>
</context>
<context>
    <name>Elf</name>
    <message>
        <source>The DWARF data is corrupt (%1).</source>
        <translation>Die DWARF-Daten sind beschädigt (%1).</translation>
    </message>
    <message>
        <source>Unsupported DWARF form (0x%1).</source>
        <translation>Nicht unterstützte DWARF-Form (0x%1).</translation>
    </message>
    <message>
        <source>The ELF file is corrupt or incomplete.</source>
        <translation>Die ELF-Datei ist beschädigt oder unvollständig.</translation>
    </message>
    <message>
        <source>Could not open the file: %1
%2</source>
        <translation>Die Datei konnte nicht geöffnet werden: %1
%2</translation>
    </message>
    <message>
        <source>This is not an ELF file: %1</source>
        <translation>Dies ist keine ELF-Datei: %1</translation>
    </message>
    <message>
        <source>Unknown ELF class.</source>
        <translation>Unbekannte ELF-Klasse.</translation>
    </message>
    <message>
        <source>Big-endian ELF files are not supported.</source>
        <translation>Big-Endian-ELF-Dateien werden nicht unterstützt.</translation>
    </message>
    <message>
        <source>Unsupported compressed section: %1</source>
        <translation>Nicht unterstützter komprimierter Abschnitt: %1</translation>
    </message>
    <message>
        <source>Could not decompress the section: %1</source>
        <translation>Der Abschnitt konnte nicht entpackt werden: %1</translation>
    </message>
    <message>
        <source>&lt;anonymous&gt;</source>
        <translation>&lt;anonym&gt;</translation>
    </message>
    <message>
        <source>The ELF file has no debug (DWARF) information. Build the project with -g.</source>
        <translation>Die ELF-Datei enthält keine Debug-Informationen (DWARF). Bauen Sie das Projekt mit -g.</translation>
    </message>
</context>
<context>
    <name>LogPanel</name>
    <message>
        <source>Connection and Log</source>
        <translation>Verbindung und Aufzeichnung</translation>
    </message>
    <message>
        <source>Refresh</source>
        <translation>Aktualisieren</translation>
    </message>
    <message>
        <source>Search for connected probes again</source>
        <translation>Erneut nach angeschlossenen Probes suchen</translation>
    </message>
    <message>
        <source>J-Link only: device name (e.g. STM32F407VG, STM32G474RE).
&apos;cortex_m&apos; connects as a generic Cortex-M.
ST-Link and CMSIS-DAP do not use this field.</source>
        <translation>Nur für J-Link: Gerätename (z. B. STM32F407VG, STM32G474RE).
&apos;cortex_m&apos; verbindet als generischer Cortex-M.
ST-Link und CMSIS-DAP verwenden dieses Feld nicht.</translation>
    </message>
    <message>
        <source>Probe:</source>
        <translation>Probe:</translation>
    </message>
    <message>
        <source>Target:</source>
        <translation>Ziel:</translation>
    </message>
    <message>
        <source>Period:</source>
        <translation>Periode:</translation>
    </message>
    <message>
        <source>Log folder:</source>
        <translation>Log-Ordner:</translation>
    </message>
    <message>
        <source>Standard  ( ,  and  . )</source>
        <translation>Standard  ( ,  und  . )</translation>
    </message>
    <message>
        <source>Excel TR  ( ;  and  , )</source>
        <translation>Excel TR  ( ;  und  , )</translation>
    </message>
    <message>
        <source>■  Stop Logging</source>
        <translation>■  Aufzeichnung stoppen</translation>
    </message>
    <message>
        <source>▶  Start Logging</source>
        <translation>▶  Aufzeichnung starten</translation>
    </message>
    <message>
        <source>No probe found — is an ST-Link / J-Link / CMSIS-DAP plugged in?</source>
        <translation>Keine Probe gefunden — ist ein ST-Link / J-Link / CMSIS-DAP angeschlossen?</translation>
    </message>
    <message>
        <source>Choose the log folder</source>
        <translation>Log-Ordner wählen</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source>Ready</source>
        <translation>Bereit</translation>
    </message>
    <message>
        <source>Open ELF…</source>
        <translation>ELF öffnen…</translation>
    </message>
    <message>
        <source>Reload</source>
        <translation>Neu laden</translation>
    </message>
    <message>
        <source>Reads the ELF again after the firmware was rebuilt, keeping the selected variables.</source>
        <translation>Liest das ELF nach einem Neubau der Firmware erneut ein; die ausgewählten Variablen bleiben erhalten.</translation>
    </message>
    <message>
        <source>Light theme</source>
        <translation>Helles Design</translation>
    </message>
    <message>
        <source>Dark theme</source>
        <translation>Dunkles Design</translation>
    </message>
    <message>
        <source>Color theme</source>
        <translation>Farbdesign</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>Sprache</translation>
    </message>
    <message>
        <source>No ELF file selected</source>
        <translation>Keine ELF-Datei ausgewählt</translation>
    </message>
    <message>
        <source>built: %1</source>
        <translation>erstellt: %1</translation>
    </message>
    <message>
        <source>A log is running. Stop it and quit?</source>
        <translation>Eine Aufzeichnung läuft. Stoppen und beenden?</translation>
    </message>
    <message>
        <source>Choose an ELF file</source>
        <translation>ELF-Datei wählen</translation>
    </message>
    <message>
        <source>ELF (*.elf *.axf *.out);;All files (*)</source>
        <translation>ELF (*.elf *.axf *.out);;Alle Dateien (*)</translation>
    </message>
    <message>
        <source>Reading ELF: %1 …</source>
        <translation>ELF wird gelesen: %1 …</translation>
    </message>
    <message>
        <source>Reading ELF… %1/%2 compilation units</source>
        <translation>ELF wird gelesen… %1/%2 Übersetzungseinheiten</translation>
    </message>
    <message>
        <source>Could not read the ELF</source>
        <translation>ELF konnte nicht gelesen werden</translation>
    </message>
    <message>
        <source>Global/static variables found: %1</source>
        <translation>Gefundene globale/statische Variablen: %1</translation>
    </message>
    <message>
        <source>Some variables were not found</source>
        <translation>Einige Variablen wurden nicht gefunden</translation>
    </message>
    <message>
        <source>Variables that are not in the new ELF were removed from the list:</source>
        <translation>Variablen, die im neuen ELF fehlen, wurden aus der Liste entfernt:</translation>
    </message>
    <message>
        <source>The variable list cannot change while logging. Stop the log first.</source>
        <translation>Die Variablenliste kann während der Aufzeichnung nicht geändert werden. Stoppen Sie zuerst die Aufzeichnung.</translation>
    </message>
    <message>
        <source>The plot shows at most %1 variables. Untick the &apos;Plot&apos; box of one first.</source>
        <translation>Das Diagramm zeigt höchstens %1 Variablen. Entfernen Sie zuerst bei einer das Häkchen &apos;Diagramm&apos;.</translation>
    </message>
    <message>
        <source>Stopping…</source>
        <translation>Wird gestoppt…</translation>
    </message>
    <message>
        <source>Open an ELF file first.</source>
        <translation>Öffnen Sie zuerst eine ELF-Datei.</translation>
    </message>
    <message>
        <source>Tick at least one variable to log.</source>
        <translation>Markieren Sie mindestens eine Variable für die Aufzeichnung.</translation>
    </message>
    <message>
        <source>No probe is connected. Plug in the probe and press &apos;Refresh&apos;.</source>
        <translation>Keine Probe angeschlossen. Schließen Sie die Probe an und klicken Sie auf &apos;Aktualisieren&apos;.</translation>
    </message>
    <message>
        <source>Log folder</source>
        <translation>Log-Ordner</translation>
    </message>
    <message>
        <source>Could not create the folder:
%1</source>
        <translation>Der Ordner konnte nicht erstellt werden:
%1</translation>
    </message>
    <message>
        <source>Connecting…</source>
        <translation>Verbindung wird hergestellt…</translation>
    </message>
    <message>
        <source>● Recording  %1 samples  ·  %2 Hz  ·  %3 reads/sample  ·  %4 errors  ·  %5</source>
        <translation>● Aufzeichnung  %1 Samples  ·  %2 Hz  ·  %3 Lesezugriffe/Sample  ·  %4 Fehler  ·  %5</translation>
    </message>
    <message>
        <source>(last error: %1)</source>
        <translation>(letzter Fehler: %1)</translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>Fehler: %1</translation>
    </message>
    <message>
        <source>Log stopped</source>
        <translation>Aufzeichnung gestoppt</translation>
    </message>
    <message>
        <source>Log finished: %1 samples, %2 s, avg. %3 Hz  →  %4</source>
        <translation>Aufzeichnung beendet: %1 Samples, %2 s, Ø %3 Hz  →  %4</translation>
    </message>
</context>
<context>
    <name>PlotPanel</name>
    <message>
        <source>All</source>
        <translation>Alle</translation>
    </message>
    <message>
        <source>%1 min</source>
        <translation>%1 min</translation>
    </message>
    <message>
        <source>Time span shown while following</source>
        <translation>Angezeigter Zeitraum beim Folgen</translation>
    </message>
    <message>
        <source>Follow</source>
        <translation>Folgen</translation>
    </message>
    <message>
        <source>Show the newest samples: the plot scrolls while logging.
Turns off when you zoom or pan.</source>
        <translation>Neueste Samples zeigen: Das Diagramm scrollt während der Aufzeichnung.
Wird beim Zoomen oder Verschieben ausgeschaltet.</translation>
    </message>
    <message>
        <source>Auto Y</source>
        <translation>Auto-Y</translation>
    </message>
    <message>
        <source>Scale the Y axis to the visible values</source>
        <translation>Y-Achse an die sichtbaren Werte anpassen</translation>
    </message>
    <message>
        <source>Reset View</source>
        <translation>Ansicht zurücksetzen</translation>
    </message>
    <message>
        <source>Turns Follow and Auto Y back on</source>
        <translation>Schaltet Folgen und Auto-Y wieder ein</translation>
    </message>
    <message>
        <source>Clear Cursors</source>
        <translation>Cursor entfernen</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>Variable</translation>
    </message>
    <message>
        <source>Cursor 1</source>
        <translation>Cursor 1</translation>
    </message>
    <message>
        <source>Cursor 2</source>
        <translation>Cursor 2</translation>
    </message>
    <message>
        <source>Left click: Cursor 1  ·  Right click: Cursor 2  ·  drag a cursor to move it
Wheel: zoom time  ·  Ctrl+Wheel: zoom Y
Drag with the middle button or Ctrl+left button: pan</source>
        <translation>Linksklick: Cursor 1  ·  Rechtsklick: Cursor 2  ·  Cursor zum Verschieben ziehen
Mausrad: Zeit zoomen  ·  Strg+Mausrad: Y zoomen
Mit mittlerer Taste oder Strg+linker Taste ziehen: verschieben</translation>
    </message>
    <message>
        <source>Plot</source>
        <translation>Diagramm</translation>
    </message>
    <message>
        <source>Window:</source>
        <translation>Fenster:</translation>
    </message>
    <message>
        <source>Time (s)</source>
        <translation>Zeit (s)</translation>
    </message>
    <message>
        <source>This variable is not in the last log</source>
        <translation>Diese Variable ist nicht in der letzten Aufzeichnung</translation>
    </message>
    <message>
        <source>Place both cursors to measure Δt.</source>
        <translation>Setzen Sie beide Cursor, um Δt zu messen.</translation>
    </message>
</context>
<context>
    <name>PlotView</name>
    <message>
        <source>No variables to plot: tick the &apos;Plot&apos; box in the table.</source>
        <translation>Keine Variablen im Diagramm: Markieren Sie in der Tabelle das Feld &apos;Diagramm&apos;.</translation>
    </message>
    <message>
        <source>The ticked variables are drawn here when a log starts.</source>
        <translation>Die markierten Variablen werden hier gezeichnet, sobald eine Aufzeichnung startet.</translation>
    </message>
</context>
<context>
    <name>Probe</name>
    <message>
        <source>target busy (WAIT)</source>
        <translation>Ziel beschäftigt (WAIT)</translation>
    </message>
    <message>
        <source>access error (FAULT)</source>
        <translation>Zugriffsfehler (FAULT)</translation>
    </message>
    <message>
        <source>no response from the target (NO ACK)</source>
        <translation>keine Antwort vom Ziel (NO ACK)</translation>
    </message>
    <message>
        <source>SWD response %1</source>
        <translation>SWD-Antwort %1</translation>
    </message>
    <message>
        <source>Could not open the CMSIS-DAP: %1</source>
        <translation>Der CMSIS-DAP konnte nicht geöffnet werden: %1</translation>
    </message>
    <message>
        <source>CMSIS-DAP (HID) write error: %1</source>
        <translation>CMSIS-DAP (HID) Schreibfehler: %1</translation>
    </message>
    <message>
        <source>CMSIS-DAP (HID) read error: %1</source>
        <translation>CMSIS-DAP (HID) Lesefehler: %1</translation>
    </message>
    <message>
        <source>The probe does not respond (USB timeout).</source>
        <translation>Die Probe antwortet nicht (USB-Zeitüberschreitung).</translation>
    </message>
    <message>
        <source>The probe was disconnected (USB). %1</source>
        <translation>Die Probe wurde getrennt (USB). %1</translation>
    </message>
    <message>
        <source>Unexpected CMSIS-DAP response (command 0x%1).</source>
        <translation>Unerwartete CMSIS-DAP-Antwort (Befehl 0x%1).</translation>
    </message>
    <message>
        <source>Incomplete CMSIS-DAP response.</source>
        <translation>Unvollständige CMSIS-DAP-Antwort.</translation>
    </message>
    <message>
        <source>SWD protocol error.</source>
        <translation>SWD-Protokollfehler.</translation>
    </message>
    <message>
        <source>SWD access failed: %1.</source>
        <translation>SWD-Zugriff fehlgeschlagen: %1.</translation>
    </message>
    <message>
        <source>CMSIS-DAP probe not found (%1). Is it connected?</source>
        <translation>CMSIS-DAP-Probe nicht gefunden (%1). Ist sie angeschlossen?</translation>
    </message>
    <message>
        <source>The CMSIS-DAP could not switch to SWD mode.</source>
        <translation>Der CMSIS-DAP konnte nicht in den SWD-Modus wechseln.</translation>
    </message>
    <message>
        <source>Could not connect to the target MCU over SWD (%1). Check the cable, the target&apos;s power supply and the SWDIO/SWCLK/GND connections.</source>
        <translation>Keine SWD-Verbindung zur Ziel-MCU (%1). Prüfen Sie das Kabel, die Versorgung des Ziels und die Verbindungen SWDIO/SWCLK/GND.</translation>
    </message>
    <message>
        <source>Could not power up the target&apos;s debug unit.</source>
        <translation>Die Debug-Einheit des Ziels konnte nicht eingeschaltet werden.</translation>
    </message>
    <message>
        <source>JLink_x64.dll not found (SEGGER J-Link Software is not installed)</source>
        <translation>JLink_x64.dll nicht gefunden (SEGGER J-Link Software ist nicht installiert)</translation>
    </message>
    <message>
        <source>The J-Link DLL has no %1 (old version?)</source>
        <translation>Der J-Link-DLL fehlt %1 (alte Version?)</translation>
    </message>
    <message>
        <source>J-Link is not available: %1.</source>
        <translation>J-Link ist nicht verfügbar: %1.</translation>
    </message>
    <message>
        <source>J-Link not found (%1). Is it connected, or in use by another program?</source>
        <translation>J-Link nicht gefunden (%1). Ist er angeschlossen oder von einem anderen Programm belegt?</translation>
    </message>
    <message>
        <source>Could not open the J-Link: %1</source>
        <translation>Der J-Link konnte nicht geöffnet werden: %1</translation>
    </message>
    <message>
        <source>The J-Link did not accept the device name (%1): %2</source>
        <translation>Der J-Link hat den Gerätenamen nicht akzeptiert (%1): %2</translation>
    </message>
    <message>
        <source>The J-Link could not connect to the target MCU%1. Check the cable, the target&apos;s power supply and the device name in the &apos;Target&apos; field.</source>
        <translation>Der J-Link konnte keine Verbindung zur Ziel-MCU herstellen%1. Prüfen Sie das Kabel, die Versorgung des Ziels und den Gerätenamen im Feld &apos;Ziel&apos;.</translation>
    </message>
    <message>
        <source>The address is outside 32 bits.</source>
        <translation>Die Adresse liegt außerhalb von 32 Bit.</translation>
    </message>
    <message>
        <source>Could not read address 0x%1%2.</source>
        <translation>Adresse 0x%1 konnte nicht gelesen werden%2.</translation>
    </message>
    <message>
        <source>Simulation (ELF initial values)</source>
        <translation>Simulation (ELF-Startwerte)</translation>
    </message>
    <message>
        <source>Address 0x%1 is not in the ELF</source>
        <translation>Adresse 0x%1 ist nicht im ELF</translation>
    </message>
    <message>
        <source>Could not list the USB probes: %1</source>
        <translation>USB-Probes konnten nicht aufgelistet werden: %1</translation>
    </message>
    <message>
        <source>Could not list the J-Links: %1</source>
        <translation>J-Links konnten nicht aufgelistet werden: %1</translation>
    </message>
    <message>
        <source>Unknown probe: %1</source>
        <translation>Unbekannte Probe: %1</translation>
    </message>
    <message>
        <source>error</source>
        <translation>Fehler</translation>
    </message>
    <message>
        <source>could not read the target ID (IDCODE)</source>
        <translation>Ziel-ID (IDCODE) nicht lesbar</translation>
    </message>
    <message>
        <source>AP wait (WAIT)</source>
        <translation>AP wartet (WAIT)</translation>
    </message>
    <message>
        <source>AP access error (FAULT)</source>
        <translation>AP-Zugriffsfehler (FAULT)</translation>
    </message>
    <message>
        <source>AP error</source>
        <translation>AP-Fehler</translation>
    </message>
    <message>
        <source>AP parity error</source>
        <translation>AP-Paritätsfehler</translation>
    </message>
    <message>
        <source>DP wait (WAIT)</source>
        <translation>DP wartet (WAIT)</translation>
    </message>
    <message>
        <source>DP access error (FAULT)</source>
        <translation>DP-Zugriffsfehler (FAULT)</translation>
    </message>
    <message>
        <source>DP error</source>
        <translation>DP-Fehler</translation>
    </message>
    <message>
        <source>DP parity error</source>
        <translation>DP-Paritätsfehler</translation>
    </message>
    <message>
        <source>AP write data error</source>
        <translation>AP-Schreibdatenfehler</translation>
    </message>
    <message>
        <source>AP sticky error</source>
        <translation>AP-Sticky-Fehler</translation>
    </message>
    <message>
        <source>AP sticky overrun</source>
        <translation>AP-Sticky-Überlauf</translation>
    </message>
    <message>
        <source>invalid AP</source>
        <translation>ungültiger AP</translation>
    </message>
    <message>
        <source>status 0x%1</source>
        <translation>Status 0x%1</translation>
    </message>
    <message>
        <source>(no driver)</source>
        <translation>(kein Treiber)</translation>
    </message>
    <message>
        <source>No WinUSB driver found for %1. Install ST&apos;s ST-Link USB driver (STSW-LINK009).</source>
        <translation>Kein WinUSB-Treiber für %1 gefunden. Installieren Sie den ST-Link-USB-Treiber von ST (STSW-LINK009).</translation>
    </message>
    <message>
        <source>ST-Link %1 failed: %2.</source>
        <translation>ST-Link %1 fehlgeschlagen: %2.</translation>
    </message>
    <message>
        <source>This ST-Link firmware (%1) does not support SWD. Update the ST-Link firmware with STM32CubeProgrammer.</source>
        <translation>Diese ST-Link-Firmware (%1) unterstützt kein SWD. Aktualisieren Sie die ST-Link-Firmware mit STM32CubeProgrammer.</translation>
    </message>
    <message>
        <source>The ST-Link firmware is too old (%1, J24 or newer is needed). Update it with STM32CubeProgrammer.</source>
        <translation>Die ST-Link-Firmware ist zu alt (%1, J24 oder neuer erforderlich). Aktualisieren Sie sie mit STM32CubeProgrammer.</translation>
    </message>
    <message>
        <source>speed list</source>
        <translation>Geschwindigkeitsliste</translation>
    </message>
    <message>
        <source>speed setting</source>
        <translation>Geschwindigkeitseinstellung</translation>
    </message>
    <message>
        <source>ST-Link not found (%1). Is it connected?</source>
        <translation>ST-Link nicht gefunden (%1). Ist er angeschlossen?</translation>
    </message>
    <message>
        <source>No WinUSB driver found for the ST-Link. Install ST&apos;s ST-Link USB driver (STSW-LINK009).</source>
        <translation>Kein WinUSB-Treiber für den ST-Link gefunden. Installieren Sie den ST-Link-USB-Treiber von ST (STSW-LINK009).</translation>
    </message>
    <message>
        <source>Could not read address 0x%1: %2.</source>
        <translation>Adresse 0x%1 konnte nicht gelesen werden: %2.</translation>
    </message>
    <message>
        <source>%1 (code %2)</source>
        <translation>%1 (Code %2)</translation>
    </message>
    <message>
        <source>Windows error</source>
        <translation>Windows-Fehler</translation>
    </message>
    <message>
        <source>The probe is in use by another program. Close the CubeIDE debug session or other programs that use the probe.</source>
        <translation>Die Probe wird von einem anderen Programm verwendet. Beenden Sie die CubeIDE-Debug-Sitzung oder andere Programme, die die Probe nutzen.</translation>
    </message>
    <message>
        <source>Could not open the probe: %1</source>
        <translation>Die Probe konnte nicht geöffnet werden: %1</translation>
    </message>
    <message>
        <source>Could not start WinUSB: %1</source>
        <translation>WinUSB konnte nicht gestartet werden: %1</translation>
    </message>
    <message>
        <source>The probe&apos;s USB endpoints were not found.</source>
        <translation>Die USB-Endpunkte der Probe wurden nicht gefunden.</translation>
    </message>
    <message>
        <source>The probe is not open.</source>
        <translation>Die Probe ist nicht geöffnet.</translation>
    </message>
    <message>
        <source>USB write error: %1</source>
        <translation>USB-Schreibfehler: %1</translation>
    </message>
    <message>
        <source>Incomplete USB write (%1/%2 bytes).</source>
        <translation>Unvollständiger USB-Schreibvorgang (%1/%2 Byte).</translation>
    </message>
    <message>
        <source>USB read error: %1</source>
        <translation>USB-Lesefehler: %1</translation>
    </message>
    <message>
        <source>Incomplete response from the probe (%1/%2 bytes).</source>
        <translation>Unvollständige Antwort der Probe (%1/%2 Byte).</translation>
    </message>
</context>
<context>
    <name>Sampler</name>
    <message>
        <source>The probe returned incomplete data.</source>
        <translation>Die Probe hat unvollständige Daten geliefert.</translation>
    </message>
    <message>
        <source>Could not open the CSV file: %1
%2</source>
        <translation>Die CSV-Datei konnte nicht geöffnet werden: %1
%2</translation>
    </message>
    <message>
        <source>Could not write to the CSV file: %1</source>
        <translation>In die CSV-Datei konnte nicht geschrieben werden: %1</translation>
    </message>
    <message>
        <source>Reading failed %1 times in a row: %2</source>
        <translation>Lesen %1-mal in Folge fehlgeschlagen: %2</translation>
    </message>
</context>
<context>
    <name>VariableTree</name>
    <message>
        <source>&lt;b&gt;ELF variables&lt;/b&gt; — tick the ones to log</source>
        <translation>&lt;b&gt;ELF-Variablen&lt;/b&gt; — markieren Sie die aufzuzeichnenden</translation>
    </message>
    <message>
        <source>Search variables…</source>
        <translation>Variablen suchen…</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>Variable</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>Typ</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>Adresse</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>Größe</translation>
    </message>
    <message>
        <source>File</source>
        <translation>Datei</translation>
    </message>
    <message>
        <source>This type cannot be logged</source>
        <translation>Dieser Typ kann nicht aufgezeichnet werden</translation>
    </message>
    <message>
        <source>… showing the first %1 elements (%2 in total)</source>
        <translation>… die ersten %1 Elemente werden angezeigt (insgesamt %2)</translation>
    </message>
</context>
<context>
    <name>WatchTable</name>
    <message>
        <source>Plot</source>
        <translation>Diagramm</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>Variable</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>Typ</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>Adresse</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>Wert</translation>
    </message>
    <message>
        <source>Ticked variables are drawn on the plot below</source>
        <translation>Markierte Variablen werden im Diagramm unten gezeichnet</translation>
    </message>
    <message>
        <source>Remove Selected</source>
        <translation>Auswahl entfernen</translation>
    </message>
    <message>
        <source>Remove All</source>
        <translation>Alle entfernen</translation>
    </message>
    <message>
        <source>&lt;b&gt;Logged variables&lt;/b&gt; (%1)</source>
        <translation>&lt;b&gt;Aufgezeichnete Variablen&lt;/b&gt; (%1)</translation>
    </message>
    <message>
        <source>Show on plot</source>
        <translation>Im Diagramm zeigen</translation>
    </message>
</context>
<context>
    <name>main</name>
    <message>
        <source>ELF file to load at startup</source>
        <translation>beim Start zu ladende ELF-Datei</translation>
    </message>
    <message>
        <source>add a simulated probe for trying without hardware</source>
        <translation>eine simulierte Probe zum Testen ohne Hardware hinzufügen</translation>
    </message>
    <message>
        <source>write the probe/driver report to a file and exit</source>
        <translation>Probe-/Treiberbericht in eine Datei schreiben und beenden</translation>
    </message>
    <message>
        <source>FILE</source>
        <translation>DATEI</translation>
    </message>
</context>
</TS>
