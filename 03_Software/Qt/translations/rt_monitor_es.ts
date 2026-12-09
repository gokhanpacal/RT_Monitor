<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="es" sourcelanguage="en">
<context>
    <name>Diagnostics</name>
    <message>
        <source>%1 (kernel %2, %3)</source>
        <translation>%1 (kernel %2, %3)</translation>
    </message>
    <message>
        <source>USB debug devices:</source>
        <translation>Dispositivos de depuración USB:</translation>
    </message>
    <message>
        <source>%1:%2%3  %4  [%5]  driver=%6  WinUSB=%7</source>
        <translation>%1:%2%3  %4  [%5]  controlador=%6  WinUSB=%7</translation>
    </message>
    <message>
        <source>no</source>
        <comment>WinUSB=no</comment>
        <translation>no</translation>
    </message>
    <message>
        <source>yes</source>
        <comment>WinUSB=yes</comment>
        <translation>sí</translation>
    </message>
    <message>
        <source>Could not list the USB devices: %1</source>
        <translation>No se pudieron listar los dispositivos USB: %1</translation>
    </message>
    <message>
        <source>(none)</source>
        <translation>(ninguno)</translation>
    </message>
    <message>
        <source>Connected probes: %1</source>
        <translation>Sondas conectadas: %1</translation>
    </message>
    <message>
        <source>Warning: %1</source>
        <translation>Aviso: %1</translation>
    </message>
    <message>
        <source>ELF: %1 -&gt; %2 variables</source>
        <translation>ELF: %1 -&gt; %2 variables</translation>
    </message>
    <message>
        <source>Could not read the ELF: %1</source>
        <translation>No se pudo leer el ELF: %1</translation>
    </message>
</context>
<context>
    <name>Elf</name>
    <message>
        <source>The DWARF data is corrupt (%1).</source>
        <translation>Los datos DWARF están dañados (%1).</translation>
    </message>
    <message>
        <source>Unsupported DWARF form (0x%1).</source>
        <translation>Forma DWARF no admitida (0x%1).</translation>
    </message>
    <message>
        <source>The ELF file is corrupt or incomplete.</source>
        <translation>El archivo ELF está dañado o incompleto.</translation>
    </message>
    <message>
        <source>Could not open the file: %1
%2</source>
        <translation>No se pudo abrir el archivo: %1
%2</translation>
    </message>
    <message>
        <source>This is not an ELF file: %1</source>
        <translation>No es un archivo ELF: %1</translation>
    </message>
    <message>
        <source>Unknown ELF class.</source>
        <translation>Clase ELF desconocida.</translation>
    </message>
    <message>
        <source>Big-endian ELF files are not supported.</source>
        <translation>No se admiten archivos ELF big-endian.</translation>
    </message>
    <message>
        <source>Unsupported compressed section: %1</source>
        <translation>Sección comprimida no admitida: %1</translation>
    </message>
    <message>
        <source>Could not decompress the section: %1</source>
        <translation>No se pudo descomprimir la sección: %1</translation>
    </message>
    <message>
        <source>&lt;anonymous&gt;</source>
        <translation>&lt;anónimo&gt;</translation>
    </message>
    <message>
        <source>The ELF file has no debug (DWARF) information. Build the project with -g.</source>
        <translation>El archivo ELF no tiene información de depuración (DWARF). Compile el proyecto con -g.</translation>
    </message>
</context>
<context>
    <name>LogPanel</name>
    <message>
        <source>Connection and Log</source>
        <translation>Conexión y registro</translation>
    </message>
    <message>
        <source>Refresh</source>
        <translation>Actualizar</translation>
    </message>
    <message>
        <source>Search for connected probes again</source>
        <translation>Volver a buscar sondas conectadas</translation>
    </message>
    <message>
        <source>J-Link only: device name (e.g. STM32F407VG, STM32G474RE).
&apos;cortex_m&apos; connects as a generic Cortex-M.
ST-Link and CMSIS-DAP do not use this field.</source>
        <translation>Solo para J-Link: nombre del dispositivo (p. ej. STM32F407VG, STM32G474RE).
&apos;cortex_m&apos; conecta como un Cortex-M genérico.
ST-Link y CMSIS-DAP no usan este campo.</translation>
    </message>
    <message>
        <source>Probe:</source>
        <translation>Sonda:</translation>
    </message>
    <message>
        <source>Target:</source>
        <translation>Destino:</translation>
    </message>
    <message>
        <source>Period:</source>
        <translation>Periodo:</translation>
    </message>
    <message>
        <source>Log folder:</source>
        <translation>Carpeta de registros:</translation>
    </message>
    <message>
        <source>Standard  ( ,  and  . )</source>
        <translation>Estándar  ( ,  y  . )</translation>
    </message>
    <message>
        <source>Excel TR  ( ;  and  , )</source>
        <translation>Excel TR  ( ;  y  , )</translation>
    </message>
    <message>
        <source>■  Stop Logging</source>
        <translation>■  Detener registro</translation>
    </message>
    <message>
        <source>▶  Start Logging</source>
        <translation>▶  Iniciar registro</translation>
    </message>
    <message>
        <source>No probe found — is an ST-Link / J-Link / CMSIS-DAP plugged in?</source>
        <translation>No se encontró ninguna sonda — ¿hay un ST-Link / J-Link / CMSIS-DAP conectado?</translation>
    </message>
    <message>
        <source>Choose the log folder</source>
        <translation>Elegir la carpeta de registros</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source>Ready</source>
        <translation>Listo</translation>
    </message>
    <message>
        <source>Open ELF…</source>
        <translation>Abrir ELF…</translation>
    </message>
    <message>
        <source>Reload</source>
        <translation>Recargar</translation>
    </message>
    <message>
        <source>Reads the ELF again after the firmware was rebuilt, keeping the selected variables.</source>
        <translation>Vuelve a leer el ELF tras recompilar el firmware y conserva las variables seleccionadas.</translation>
    </message>
    <message>
        <source>Light theme</source>
        <translation>Tema claro</translation>
    </message>
    <message>
        <source>Dark theme</source>
        <translation>Tema oscuro</translation>
    </message>
    <message>
        <source>Color theme</source>
        <translation>Tema de color</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>Idioma</translation>
    </message>
    <message>
        <source>No ELF file selected</source>
        <translation>No se ha seleccionado ningún archivo ELF</translation>
    </message>
    <message>
        <source>built: %1</source>
        <translation>compilado: %1</translation>
    </message>
    <message>
        <source>A log is running. Stop it and quit?</source>
        <translation>Hay un registro en curso. ¿Detenerlo y salir?</translation>
    </message>
    <message>
        <source>Choose an ELF file</source>
        <translation>Elegir un archivo ELF</translation>
    </message>
    <message>
        <source>ELF (*.elf *.axf *.out);;All files (*)</source>
        <translation>ELF (*.elf *.axf *.out);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>Reading ELF: %1 …</source>
        <translation>Leyendo ELF: %1 …</translation>
    </message>
    <message>
        <source>Reading ELF… %1/%2 compilation units</source>
        <translation>Leyendo ELF… %1/%2 unidades de compilación</translation>
    </message>
    <message>
        <source>Could not read the ELF</source>
        <translation>No se pudo leer el ELF</translation>
    </message>
    <message>
        <source>Global/static variables found: %1</source>
        <translation>Variables globales/estáticas encontradas: %1</translation>
    </message>
    <message>
        <source>Some variables were not found</source>
        <translation>No se encontraron algunas variables</translation>
    </message>
    <message>
        <source>Variables that are not in the new ELF were removed from the list:</source>
        <translation>Se quitaron de la lista las variables que no están en el nuevo ELF:</translation>
    </message>
    <message>
        <source>The variable list cannot change while logging. Stop the log first.</source>
        <translation>La lista de variables no puede cambiar durante el registro. Detenga primero el registro.</translation>
    </message>
    <message>
        <source>The plot shows at most %1 variables. Untick the &apos;Plot&apos; box of one first.</source>
        <translation>La gráfica muestra como máximo %1 variables. Desmarque primero la casilla &apos;Gráfica&apos; de una de ellas.</translation>
    </message>
    <message>
        <source>Stopping…</source>
        <translation>Deteniendo…</translation>
    </message>
    <message>
        <source>Open an ELF file first.</source>
        <translation>Abra primero un archivo ELF.</translation>
    </message>
    <message>
        <source>Tick at least one variable to log.</source>
        <translation>Marque al menos una variable para registrar.</translation>
    </message>
    <message>
        <source>No probe is connected. Plug in the probe and press &apos;Refresh&apos;.</source>
        <translation>No hay ninguna sonda conectada. Conecte la sonda y pulse &apos;Actualizar&apos;.</translation>
    </message>
    <message>
        <source>Log folder</source>
        <translation>Carpeta de registros</translation>
    </message>
    <message>
        <source>Could not create the folder:
%1</source>
        <translation>No se pudo crear la carpeta:
%1</translation>
    </message>
    <message>
        <source>Connecting…</source>
        <translation>Conectando…</translation>
    </message>
    <message>
        <source>● Recording  %1 samples  ·  %2 Hz  ·  %3 reads/sample  ·  %4 errors  ·  %5</source>
        <translation>● Registrando  %1 muestras  ·  %2 Hz  ·  %3 lecturas/muestra  ·  %4 errores  ·  %5</translation>
    </message>
    <message>
        <source>(last error: %1)</source>
        <translation>(último error: %1)</translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>Error: %1</translation>
    </message>
    <message>
        <source>Log stopped</source>
        <translation>Registro detenido</translation>
    </message>
    <message>
        <source>Log finished: %1 samples, %2 s, avg. %3 Hz  →  %4</source>
        <translation>Registro terminado: %1 muestras, %2 s, prom. %3 Hz  →  %4</translation>
    </message>
</context>
<context>
    <name>PlotPanel</name>
    <message>
        <source>All</source>
        <translation>Todo</translation>
    </message>
    <message>
        <source>%1 min</source>
        <translation>%1 min</translation>
    </message>
    <message>
        <source>Time span shown while following</source>
        <translation>Intervalo de tiempo mostrado al seguir</translation>
    </message>
    <message>
        <source>Follow</source>
        <translation>Seguir</translation>
    </message>
    <message>
        <source>Show the newest samples: the plot scrolls while logging.
Turns off when you zoom or pan.</source>
        <translation>Mostrar las muestras más recientes: la gráfica se desplaza durante el registro.
Se desactiva al hacer zoom o desplazar.</translation>
    </message>
    <message>
        <source>Auto Y</source>
        <translation>Y auto</translation>
    </message>
    <message>
        <source>Scale the Y axis to the visible values</source>
        <translation>Ajustar el eje Y a los valores visibles</translation>
    </message>
    <message>
        <source>Reset View</source>
        <translation>Restablecer vista</translation>
    </message>
    <message>
        <source>Turns Follow and Auto Y back on</source>
        <translation>Vuelve a activar Seguir y Y auto</translation>
    </message>
    <message>
        <source>Clear Cursors</source>
        <translation>Quitar cursores</translation>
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
        <translation>Clic izquierdo: cursor 1  ·  clic derecho: cursor 2  ·  arrastre un cursor para moverlo
Rueda: zoom en el tiempo  ·  Ctrl+rueda: zoom en Y
Arrastrar con el botón central o Ctrl+botón izquierdo: desplazar</translation>
    </message>
    <message>
        <source>Plot</source>
        <translation>Gráfica</translation>
    </message>
    <message>
        <source>Window:</source>
        <translation>Ventana:</translation>
    </message>
    <message>
        <source>Time (s)</source>
        <translation>Tiempo (s)</translation>
    </message>
    <message>
        <source>This variable is not in the last log</source>
        <translation>Esta variable no está en el último registro</translation>
    </message>
    <message>
        <source>Place both cursors to measure Δt.</source>
        <translation>Coloque los dos cursores para medir Δt.</translation>
    </message>
</context>
<context>
    <name>PlotView</name>
    <message>
        <source>No variables to plot: tick the &apos;Plot&apos; box in the table.</source>
        <translation>No hay variables para graficar: marque la casilla &apos;Gráfica&apos; en la tabla.</translation>
    </message>
    <message>
        <source>The ticked variables are drawn here when a log starts.</source>
        <translation>Las variables marcadas se dibujan aquí cuando se inicia un registro.</translation>
    </message>
</context>
<context>
    <name>Probe</name>
    <message>
        <source>target busy (WAIT)</source>
        <translation>destino ocupado (WAIT)</translation>
    </message>
    <message>
        <source>access error (FAULT)</source>
        <translation>error de acceso (FAULT)</translation>
    </message>
    <message>
        <source>no response from the target (NO ACK)</source>
        <translation>el destino no responde (NO ACK)</translation>
    </message>
    <message>
        <source>SWD response %1</source>
        <translation>respuesta SWD %1</translation>
    </message>
    <message>
        <source>Could not open the CMSIS-DAP: %1</source>
        <translation>No se pudo abrir el CMSIS-DAP: %1</translation>
    </message>
    <message>
        <source>CMSIS-DAP (HID) write error: %1</source>
        <translation>Error de escritura CMSIS-DAP (HID): %1</translation>
    </message>
    <message>
        <source>CMSIS-DAP (HID) read error: %1</source>
        <translation>Error de lectura CMSIS-DAP (HID): %1</translation>
    </message>
    <message>
        <source>The probe does not respond (USB timeout).</source>
        <translation>La sonda no responde (tiempo de espera USB agotado).</translation>
    </message>
    <message>
        <source>The probe was disconnected (USB). %1</source>
        <translation>La sonda se desconectó (USB). %1</translation>
    </message>
    <message>
        <source>Unexpected CMSIS-DAP response (command 0x%1).</source>
        <translation>Respuesta CMSIS-DAP inesperada (comando 0x%1).</translation>
    </message>
    <message>
        <source>Incomplete CMSIS-DAP response.</source>
        <translation>Respuesta CMSIS-DAP incompleta.</translation>
    </message>
    <message>
        <source>SWD protocol error.</source>
        <translation>Error de protocolo SWD.</translation>
    </message>
    <message>
        <source>SWD access failed: %1.</source>
        <translation>Falló el acceso SWD: %1.</translation>
    </message>
    <message>
        <source>CMSIS-DAP probe not found (%1). Is it connected?</source>
        <translation>No se encontró la sonda CMSIS-DAP (%1). ¿Está conectada?</translation>
    </message>
    <message>
        <source>The CMSIS-DAP could not switch to SWD mode.</source>
        <translation>El CMSIS-DAP no pudo pasar al modo SWD.</translation>
    </message>
    <message>
        <source>Could not connect to the target MCU over SWD (%1). Check the cable, the target&apos;s power supply and the SWDIO/SWCLK/GND connections.</source>
        <translation>No se pudo conectar al MCU de destino por SWD (%1). Revise el cable, la alimentación del destino y las conexiones SWDIO/SWCLK/GND.</translation>
    </message>
    <message>
        <source>Could not power up the target&apos;s debug unit.</source>
        <translation>No se pudo encender la unidad de depuración del destino.</translation>
    </message>
    <message>
        <source>JLink_x64.dll not found (SEGGER J-Link Software is not installed)</source>
        <translation>No se encontró JLink_x64.dll (SEGGER J-Link Software no está instalado)</translation>
    </message>
    <message>
        <source>The J-Link DLL has no %1 (old version?)</source>
        <translation>La DLL de J-Link no tiene %1 (¿versión antigua?)</translation>
    </message>
    <message>
        <source>J-Link is not available: %1.</source>
        <translation>J-Link no está disponible: %1.</translation>
    </message>
    <message>
        <source>J-Link not found (%1). Is it connected, or in use by another program?</source>
        <translation>No se encontró el J-Link (%1). ¿Está conectado o lo usa otro programa?</translation>
    </message>
    <message>
        <source>Could not open the J-Link: %1</source>
        <translation>No se pudo abrir el J-Link: %1</translation>
    </message>
    <message>
        <source>The J-Link did not accept the device name (%1): %2</source>
        <translation>El J-Link no aceptó el nombre del dispositivo (%1): %2</translation>
    </message>
    <message>
        <source>The J-Link could not connect to the target MCU%1. Check the cable, the target&apos;s power supply and the device name in the &apos;Target&apos; field.</source>
        <translation>El J-Link no pudo conectar con el MCU de destino%1. Revise el cable, la alimentación del destino y el nombre del dispositivo en el campo &apos;Destino&apos;.</translation>
    </message>
    <message>
        <source>The address is outside 32 bits.</source>
        <translation>La dirección está fuera de 32 bits.</translation>
    </message>
    <message>
        <source>Could not read address 0x%1%2.</source>
        <translation>No se pudo leer la dirección 0x%1%2.</translation>
    </message>
    <message>
        <source>Simulation (ELF initial values)</source>
        <translation>Simulación (valores iniciales del ELF)</translation>
    </message>
    <message>
        <source>Address 0x%1 is not in the ELF</source>
        <translation>La dirección 0x%1 no está en el ELF</translation>
    </message>
    <message>
        <source>Could not list the USB probes: %1</source>
        <translation>No se pudieron listar las sondas USB: %1</translation>
    </message>
    <message>
        <source>Could not list the J-Links: %1</source>
        <translation>No se pudieron listar los J-Link: %1</translation>
    </message>
    <message>
        <source>Unknown probe: %1</source>
        <translation>Sonda desconocida: %1</translation>
    </message>
    <message>
        <source>error</source>
        <translation>error</translation>
    </message>
    <message>
        <source>could not read the target ID (IDCODE)</source>
        <translation>no se pudo leer el ID del destino (IDCODE)</translation>
    </message>
    <message>
        <source>AP wait (WAIT)</source>
        <translation>AP en espera (WAIT)</translation>
    </message>
    <message>
        <source>AP access error (FAULT)</source>
        <translation>error de acceso AP (FAULT)</translation>
    </message>
    <message>
        <source>AP error</source>
        <translation>error AP</translation>
    </message>
    <message>
        <source>AP parity error</source>
        <translation>error de paridad AP</translation>
    </message>
    <message>
        <source>DP wait (WAIT)</source>
        <translation>DP en espera (WAIT)</translation>
    </message>
    <message>
        <source>DP access error (FAULT)</source>
        <translation>error de acceso DP (FAULT)</translation>
    </message>
    <message>
        <source>DP error</source>
        <translation>error DP</translation>
    </message>
    <message>
        <source>DP parity error</source>
        <translation>error de paridad DP</translation>
    </message>
    <message>
        <source>AP write data error</source>
        <translation>error de datos de escritura AP</translation>
    </message>
    <message>
        <source>AP sticky error</source>
        <translation>error persistente AP (sticky error)</translation>
    </message>
    <message>
        <source>AP sticky overrun</source>
        <translation>desbordamiento persistente AP (sticky overrun)</translation>
    </message>
    <message>
        <source>invalid AP</source>
        <translation>AP no válido</translation>
    </message>
    <message>
        <source>status 0x%1</source>
        <translation>estado 0x%1</translation>
    </message>
    <message>
        <source>(no driver)</source>
        <translation>(sin controlador)</translation>
    </message>
    <message>
        <source>No WinUSB driver found for %1. Install ST&apos;s ST-Link USB driver (STSW-LINK009).</source>
        <translation>No se encontró un controlador WinUSB para %1. Instale el controlador USB ST-Link de ST (STSW-LINK009).</translation>
    </message>
    <message>
        <source>ST-Link %1 failed: %2.</source>
        <translation>ST-Link: falló %1: %2.</translation>
    </message>
    <message>
        <source>This ST-Link firmware (%1) does not support SWD. Update the ST-Link firmware with STM32CubeProgrammer.</source>
        <translation>Este firmware de ST-Link (%1) no admite SWD. Actualice el firmware del ST-Link con STM32CubeProgrammer.</translation>
    </message>
    <message>
        <source>The ST-Link firmware is too old (%1, J24 or newer is needed). Update it with STM32CubeProgrammer.</source>
        <translation>El firmware del ST-Link es demasiado antiguo (%1, se necesita J24 o posterior). Actualícelo con STM32CubeProgrammer.</translation>
    </message>
    <message>
        <source>speed list</source>
        <translation>la lista de velocidades</translation>
    </message>
    <message>
        <source>speed setting</source>
        <translation>el ajuste de velocidad</translation>
    </message>
    <message>
        <source>ST-Link not found (%1). Is it connected?</source>
        <translation>No se encontró el ST-Link (%1). ¿Está conectado?</translation>
    </message>
    <message>
        <source>No WinUSB driver found for the ST-Link. Install ST&apos;s ST-Link USB driver (STSW-LINK009).</source>
        <translation>No se encontró un controlador WinUSB para el ST-Link. Instale el controlador USB ST-Link de ST (STSW-LINK009).</translation>
    </message>
    <message>
        <source>Could not read address 0x%1: %2.</source>
        <translation>No se pudo leer la dirección 0x%1: %2.</translation>
    </message>
    <message>
        <source>%1 (code %2)</source>
        <translation>%1 (código %2)</translation>
    </message>
    <message>
        <source>Windows error</source>
        <translation>Error de Windows</translation>
    </message>
    <message>
        <source>The probe is in use by another program. Close the CubeIDE debug session or other programs that use the probe.</source>
        <translation>Otro programa está usando la sonda. Cierre la sesión de depuración de CubeIDE u otros programas que usen la sonda.</translation>
    </message>
    <message>
        <source>Could not open the probe: %1</source>
        <translation>No se pudo abrir la sonda: %1</translation>
    </message>
    <message>
        <source>Could not start WinUSB: %1</source>
        <translation>No se pudo iniciar WinUSB: %1</translation>
    </message>
    <message>
        <source>The probe&apos;s USB endpoints were not found.</source>
        <translation>No se encontraron los endpoints USB de la sonda.</translation>
    </message>
    <message>
        <source>The probe is not open.</source>
        <translation>La sonda no está abierta.</translation>
    </message>
    <message>
        <source>USB write error: %1</source>
        <translation>Error de escritura USB: %1</translation>
    </message>
    <message>
        <source>Incomplete USB write (%1/%2 bytes).</source>
        <translation>Escritura USB incompleta (%1/%2 bytes).</translation>
    </message>
    <message>
        <source>USB read error: %1</source>
        <translation>Error de lectura USB: %1</translation>
    </message>
    <message>
        <source>Incomplete response from the probe (%1/%2 bytes).</source>
        <translation>Respuesta incompleta de la sonda (%1/%2 bytes).</translation>
    </message>
</context>
<context>
    <name>Sampler</name>
    <message>
        <source>The probe returned incomplete data.</source>
        <translation>La sonda devolvió datos incompletos.</translation>
    </message>
    <message>
        <source>Could not open the CSV file: %1
%2</source>
        <translation>No se pudo abrir el archivo CSV: %1
%2</translation>
    </message>
    <message>
        <source>Could not write to the CSV file: %1</source>
        <translation>No se pudo escribir en el archivo CSV: %1</translation>
    </message>
    <message>
        <source>Reading failed %1 times in a row: %2</source>
        <translation>La lectura falló %1 veces seguidas: %2</translation>
    </message>
</context>
<context>
    <name>VariableTree</name>
    <message>
        <source>&lt;b&gt;ELF variables&lt;/b&gt; — tick the ones to log</source>
        <translation>&lt;b&gt;Variables del ELF&lt;/b&gt; — marque las que quiera registrar</translation>
    </message>
    <message>
        <source>Search variables…</source>
        <translation>Buscar variables…</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>Variable</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>Tipo</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>Dirección</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>Tamaño</translation>
    </message>
    <message>
        <source>File</source>
        <translation>Archivo</translation>
    </message>
    <message>
        <source>This type cannot be logged</source>
        <translation>Este tipo no se puede registrar</translation>
    </message>
    <message>
        <source>… showing the first %1 elements (%2 in total)</source>
        <translation>… se muestran los primeros %1 elementos (%2 en total)</translation>
    </message>
</context>
<context>
    <name>WatchTable</name>
    <message>
        <source>Plot</source>
        <translation>Gráfica</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>Variable</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>Tipo</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>Dirección</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>Valor</translation>
    </message>
    <message>
        <source>Ticked variables are drawn on the plot below</source>
        <translation>Las variables marcadas se dibujan en la gráfica de abajo</translation>
    </message>
    <message>
        <source>Remove Selected</source>
        <translation>Quitar seleccionadas</translation>
    </message>
    <message>
        <source>Remove All</source>
        <translation>Quitar todas</translation>
    </message>
    <message>
        <source>&lt;b&gt;Logged variables&lt;/b&gt; (%1)</source>
        <translation>&lt;b&gt;Variables registradas&lt;/b&gt; (%1)</translation>
    </message>
    <message>
        <source>Show on plot</source>
        <translation>Mostrar en la gráfica</translation>
    </message>
</context>
<context>
    <name>main</name>
    <message>
        <source>ELF file to load at startup</source>
        <translation>archivo ELF que se carga al iniciar</translation>
    </message>
    <message>
        <source>add a simulated probe for trying without hardware</source>
        <translation>añadir una sonda simulada para probar sin hardware</translation>
    </message>
    <message>
        <source>write the probe/driver report to a file and exit</source>
        <translation>escribir el informe de sondas/controladores en un archivo y salir</translation>
    </message>
    <message>
        <source>FILE</source>
        <translation>ARCHIVO</translation>
    </message>
</context>
</TS>
