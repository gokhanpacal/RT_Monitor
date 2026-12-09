<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="ru" sourcelanguage="en">
<context>
    <name>Diagnostics</name>
    <message>
        <source>%1 (kernel %2, %3)</source>
        <translation>%1 (ядро %2, %3)</translation>
    </message>
    <message>
        <source>USB debug devices:</source>
        <translation>USB-устройства отладки:</translation>
    </message>
    <message>
        <source>%1:%2%3  %4  [%5]  driver=%6  WinUSB=%7</source>
        <translation>%1:%2%3  %4  [%5]  драйвер=%6  WinUSB=%7</translation>
    </message>
    <message>
        <source>no</source>
        <comment>WinUSB=no</comment>
        <translation>нет</translation>
    </message>
    <message>
        <source>yes</source>
        <comment>WinUSB=yes</comment>
        <translation>да</translation>
    </message>
    <message>
        <source>Could not list the USB devices: %1</source>
        <translation>Не удалось получить список USB-устройств: %1</translation>
    </message>
    <message>
        <source>(none)</source>
        <translation>(нет)</translation>
    </message>
    <message>
        <source>Connected probes: %1</source>
        <translation>Подключённые отладчики: %1</translation>
    </message>
    <message>
        <source>Warning: %1</source>
        <translation>Предупреждение: %1</translation>
    </message>
    <message>
        <source>ELF: %1 -&gt; %2 variables</source>
        <translation>ELF: %1 -&gt; переменных: %2</translation>
    </message>
    <message>
        <source>Could not read the ELF: %1</source>
        <translation>Не удалось прочитать ELF: %1</translation>
    </message>
</context>
<context>
    <name>Elf</name>
    <message>
        <source>The DWARF data is corrupt (%1).</source>
        <translation>Данные DWARF повреждены (%1).</translation>
    </message>
    <message>
        <source>Unsupported DWARF form (0x%1).</source>
        <translation>Неподдерживаемая форма DWARF (0x%1).</translation>
    </message>
    <message>
        <source>The ELF file is corrupt or incomplete.</source>
        <translation>Файл ELF повреждён или неполон.</translation>
    </message>
    <message>
        <source>Could not open the file: %1
%2</source>
        <translation>Не удалось открыть файл: %1
%2</translation>
    </message>
    <message>
        <source>This is not an ELF file: %1</source>
        <translation>Это не файл ELF: %1</translation>
    </message>
    <message>
        <source>Unknown ELF class.</source>
        <translation>Неизвестный класс ELF.</translation>
    </message>
    <message>
        <source>Big-endian ELF files are not supported.</source>
        <translation>Файлы ELF с порядком big-endian не поддерживаются.</translation>
    </message>
    <message>
        <source>Unsupported compressed section: %1</source>
        <translation>Неподдерживаемая сжатая секция: %1</translation>
    </message>
    <message>
        <source>Could not decompress the section: %1</source>
        <translation>Не удалось распаковать секцию: %1</translation>
    </message>
    <message>
        <source>&lt;anonymous&gt;</source>
        <translation>&lt;анонимный&gt;</translation>
    </message>
    <message>
        <source>The ELF file has no debug (DWARF) information. Build the project with -g.</source>
        <translation>В файле ELF нет отладочной информации (DWARF). Соберите проект с -g.</translation>
    </message>
</context>
<context>
    <name>LogPanel</name>
    <message>
        <source>Connection and Log</source>
        <translation>Подключение и запись</translation>
    </message>
    <message>
        <source>Refresh</source>
        <translation>Обновить</translation>
    </message>
    <message>
        <source>Search for connected probes again</source>
        <translation>Снова найти подключённые отладчики</translation>
    </message>
    <message>
        <source>J-Link only: device name (e.g. STM32F407VG, STM32G474RE).
&apos;cortex_m&apos; connects as a generic Cortex-M.
ST-Link and CMSIS-DAP do not use this field.</source>
        <translation>Только для J-Link: имя устройства (напр. STM32F407VG, STM32G474RE).
&apos;cortex_m&apos; подключается как обычный Cortex-M.
ST-Link и CMSIS-DAP это поле не используют.</translation>
    </message>
    <message>
        <source>Probe:</source>
        <translation>Отладчик:</translation>
    </message>
    <message>
        <source>Target:</source>
        <translation>Цель:</translation>
    </message>
    <message>
        <source>Period:</source>
        <translation>Период:</translation>
    </message>
    <message>
        <source>Log folder:</source>
        <translation>Папка записей:</translation>
    </message>
    <message>
        <source>Standard  ( ,  and  . )</source>
        <translation>Стандарт  ( ,  и  . )</translation>
    </message>
    <message>
        <source>Excel TR  ( ;  and  , )</source>
        <translation>Excel TR  ( ;  и  , )</translation>
    </message>
    <message>
        <source>■  Stop Logging</source>
        <translation>■  Остановить запись</translation>
    </message>
    <message>
        <source>▶  Start Logging</source>
        <translation>▶  Начать запись</translation>
    </message>
    <message>
        <source>No probe found — is an ST-Link / J-Link / CMSIS-DAP plugged in?</source>
        <translation>Отладчик не найден — подключён ли ST-Link / J-Link / CMSIS-DAP?</translation>
    </message>
    <message>
        <source>Choose the log folder</source>
        <translation>Выбрать папку записей</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source>Ready</source>
        <translation>Готово</translation>
    </message>
    <message>
        <source>Open ELF…</source>
        <translation>Открыть ELF…</translation>
    </message>
    <message>
        <source>Reload</source>
        <translation>Перезагрузить</translation>
    </message>
    <message>
        <source>Reads the ELF again after the firmware was rebuilt, keeping the selected variables.</source>
        <translation>Повторно читает ELF после пересборки прошивки, сохраняя выбранные переменные.</translation>
    </message>
    <message>
        <source>Light theme</source>
        <translation>Светлая тема</translation>
    </message>
    <message>
        <source>Dark theme</source>
        <translation>Тёмная тема</translation>
    </message>
    <message>
        <source>Color theme</source>
        <translation>Цветовая тема</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>Язык</translation>
    </message>
    <message>
        <source>No ELF file selected</source>
        <translation>Файл ELF не выбран</translation>
    </message>
    <message>
        <source>built: %1</source>
        <translation>сборка: %1</translation>
    </message>
    <message>
        <source>A log is running. Stop it and quit?</source>
        <translation>Идёт запись. Остановить её и выйти?</translation>
    </message>
    <message>
        <source>Choose an ELF file</source>
        <translation>Выбрать файл ELF</translation>
    </message>
    <message>
        <source>ELF (*.elf *.axf *.out);;All files (*)</source>
        <translation>ELF (*.elf *.axf *.out);;Все файлы (*)</translation>
    </message>
    <message>
        <source>Reading ELF: %1 …</source>
        <translation>Чтение ELF: %1 …</translation>
    </message>
    <message>
        <source>Reading ELF… %1/%2 compilation units</source>
        <translation>Чтение ELF… %1/%2 единиц компиляции</translation>
    </message>
    <message>
        <source>Could not read the ELF</source>
        <translation>Не удалось прочитать ELF</translation>
    </message>
    <message>
        <source>Global/static variables found: %1</source>
        <translation>Найдено глобальных/статических переменных: %1</translation>
    </message>
    <message>
        <source>Some variables were not found</source>
        <translation>Некоторые переменные не найдены</translation>
    </message>
    <message>
        <source>Variables that are not in the new ELF were removed from the list:</source>
        <translation>Переменные, которых нет в новом ELF, удалены из списка:</translation>
    </message>
    <message>
        <source>The variable list cannot change while logging. Stop the log first.</source>
        <translation>Список переменных нельзя менять во время записи. Сначала остановите запись.</translation>
    </message>
    <message>
        <source>The plot shows at most %1 variables. Untick the &apos;Plot&apos; box of one first.</source>
        <translation>На графике можно показать не более %1 переменных. Сначала снимите флажок &apos;График&apos; у одной из них.</translation>
    </message>
    <message>
        <source>Stopping…</source>
        <translation>Остановка…</translation>
    </message>
    <message>
        <source>Open an ELF file first.</source>
        <translation>Сначала откройте файл ELF.</translation>
    </message>
    <message>
        <source>Tick at least one variable to log.</source>
        <translation>Отметьте хотя бы одну переменную для записи.</translation>
    </message>
    <message>
        <source>No probe is connected. Plug in the probe and press &apos;Refresh&apos;.</source>
        <translation>Отладчик не подключён. Подключите его и нажмите &apos;Обновить&apos;.</translation>
    </message>
    <message>
        <source>Log folder</source>
        <translation>Папка записей</translation>
    </message>
    <message>
        <source>Could not create the folder:
%1</source>
        <translation>Не удалось создать папку:
%1</translation>
    </message>
    <message>
        <source>Connecting…</source>
        <translation>Подключение…</translation>
    </message>
    <message>
        <source>● Recording  %1 samples  ·  %2 Hz  ·  %3 reads/sample  ·  %4 errors  ·  %5</source>
        <translation>● Запись  %1 отсчётов  ·  %2 Гц  ·  %3 чтений/отсчёт  ·  %4 ошибок  ·  %5</translation>
    </message>
    <message>
        <source>(last error: %1)</source>
        <translation>(последняя ошибка: %1)</translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>Ошибка: %1</translation>
    </message>
    <message>
        <source>Log stopped</source>
        <translation>Запись остановлена</translation>
    </message>
    <message>
        <source>Log finished: %1 samples, %2 s, avg. %3 Hz  →  %4</source>
        <translation>Запись завершена: %1 отсчётов, %2 с, в среднем %3 Гц  →  %4</translation>
    </message>
</context>
<context>
    <name>PlotPanel</name>
    <message>
        <source>All</source>
        <translation>Все</translation>
    </message>
    <message>
        <source>%1 min</source>
        <translation>%1 мин</translation>
    </message>
    <message>
        <source>Time span shown while following</source>
        <translation>Отрезок времени, показываемый при слежении</translation>
    </message>
    <message>
        <source>Follow</source>
        <translation>Следить</translation>
    </message>
    <message>
        <source>Show the newest samples: the plot scrolls while logging.
Turns off when you zoom or pan.</source>
        <translation>Показывать последние отсчёты: график прокручивается во время записи.
Отключается при масштабировании или сдвиге.</translation>
    </message>
    <message>
        <source>Auto Y</source>
        <translation>Авто Y</translation>
    </message>
    <message>
        <source>Scale the Y axis to the visible values</source>
        <translation>Масштабировать ось Y по видимым значениям</translation>
    </message>
    <message>
        <source>Reset View</source>
        <translation>Сбросить вид</translation>
    </message>
    <message>
        <source>Turns Follow and Auto Y back on</source>
        <translation>Снова включает &apos;Следить&apos; и &apos;Авто Y&apos;</translation>
    </message>
    <message>
        <source>Clear Cursors</source>
        <translation>Убрать курсоры</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>Переменная</translation>
    </message>
    <message>
        <source>Cursor 1</source>
        <translation>Курсор 1</translation>
    </message>
    <message>
        <source>Cursor 2</source>
        <translation>Курсор 2</translation>
    </message>
    <message>
        <source>Left click: Cursor 1  ·  Right click: Cursor 2  ·  drag a cursor to move it
Wheel: zoom time  ·  Ctrl+Wheel: zoom Y
Drag with the middle button or Ctrl+left button: pan</source>
        <translation>Левый щелчок: курсор 1  ·  правый щелчок: курсор 2  ·  перетащите курсор, чтобы переместить
Колесо: масштаб по времени  ·  Ctrl+колесо: масштаб по Y
Перетаскивание средней кнопкой или Ctrl+левой кнопкой: сдвиг</translation>
    </message>
    <message>
        <source>Plot</source>
        <translation>График</translation>
    </message>
    <message>
        <source>Window:</source>
        <translation>Окно:</translation>
    </message>
    <message>
        <source>Time (s)</source>
        <translation>Время (с)</translation>
    </message>
    <message>
        <source>This variable is not in the last log</source>
        <translation>Этой переменной нет в последней записи</translation>
    </message>
    <message>
        <source>Place both cursors to measure Δt.</source>
        <translation>Поставьте оба курсора, чтобы измерить Δt.</translation>
    </message>
</context>
<context>
    <name>PlotView</name>
    <message>
        <source>No variables to plot: tick the &apos;Plot&apos; box in the table.</source>
        <translation>Нет переменных для графика: отметьте флажок &apos;График&apos; в таблице.</translation>
    </message>
    <message>
        <source>The ticked variables are drawn here when a log starts.</source>
        <translation>Отмеченные переменные рисуются здесь после начала записи.</translation>
    </message>
</context>
<context>
    <name>Probe</name>
    <message>
        <source>target busy (WAIT)</source>
        <translation>цель занята (WAIT)</translation>
    </message>
    <message>
        <source>access error (FAULT)</source>
        <translation>ошибка доступа (FAULT)</translation>
    </message>
    <message>
        <source>no response from the target (NO ACK)</source>
        <translation>цель не отвечает (NO ACK)</translation>
    </message>
    <message>
        <source>SWD response %1</source>
        <translation>ответ SWD %1</translation>
    </message>
    <message>
        <source>Could not open the CMSIS-DAP: %1</source>
        <translation>Не удалось открыть CMSIS-DAP: %1</translation>
    </message>
    <message>
        <source>CMSIS-DAP (HID) write error: %1</source>
        <translation>Ошибка записи CMSIS-DAP (HID): %1</translation>
    </message>
    <message>
        <source>CMSIS-DAP (HID) read error: %1</source>
        <translation>Ошибка чтения CMSIS-DAP (HID): %1</translation>
    </message>
    <message>
        <source>The probe does not respond (USB timeout).</source>
        <translation>Отладчик не отвечает (тайм-аут USB).</translation>
    </message>
    <message>
        <source>The probe was disconnected (USB). %1</source>
        <translation>Отладчик отключён (USB). %1</translation>
    </message>
    <message>
        <source>Unexpected CMSIS-DAP response (command 0x%1).</source>
        <translation>Неожиданный ответ CMSIS-DAP (команда 0x%1).</translation>
    </message>
    <message>
        <source>Incomplete CMSIS-DAP response.</source>
        <translation>Неполный ответ CMSIS-DAP.</translation>
    </message>
    <message>
        <source>SWD protocol error.</source>
        <translation>Ошибка протокола SWD.</translation>
    </message>
    <message>
        <source>SWD access failed: %1.</source>
        <translation>Ошибка доступа SWD: %1.</translation>
    </message>
    <message>
        <source>CMSIS-DAP probe not found (%1). Is it connected?</source>
        <translation>Отладчик CMSIS-DAP не найден (%1). Он подключён?</translation>
    </message>
    <message>
        <source>The CMSIS-DAP could not switch to SWD mode.</source>
        <translation>CMSIS-DAP не смог перейти в режим SWD.</translation>
    </message>
    <message>
        <source>Could not connect to the target MCU over SWD (%1). Check the cable, the target&apos;s power supply and the SWDIO/SWCLK/GND connections.</source>
        <translation>Не удалось подключиться к целевому MCU по SWD (%1). Проверьте кабель, питание цели и подключение SWDIO/SWCLK/GND.</translation>
    </message>
    <message>
        <source>Could not power up the target&apos;s debug unit.</source>
        <translation>Не удалось включить отладочный блок цели.</translation>
    </message>
    <message>
        <source>JLink_x64.dll not found (SEGGER J-Link Software is not installed)</source>
        <translation>JLink_x64.dll не найдена (SEGGER J-Link Software не установлен)</translation>
    </message>
    <message>
        <source>The J-Link DLL has no %1 (old version?)</source>
        <translation>В DLL J-Link нет %1 (старая версия?)</translation>
    </message>
    <message>
        <source>J-Link is not available: %1.</source>
        <translation>J-Link недоступен: %1.</translation>
    </message>
    <message>
        <source>J-Link not found (%1). Is it connected, or in use by another program?</source>
        <translation>J-Link не найден (%1). Он подключён или занят другой программой?</translation>
    </message>
    <message>
        <source>Could not open the J-Link: %1</source>
        <translation>Не удалось открыть J-Link: %1</translation>
    </message>
    <message>
        <source>The J-Link did not accept the device name (%1): %2</source>
        <translation>J-Link не принял имя устройства (%1): %2</translation>
    </message>
    <message>
        <source>The J-Link could not connect to the target MCU%1. Check the cable, the target&apos;s power supply and the device name in the &apos;Target&apos; field.</source>
        <translation>J-Link не смог подключиться к целевому MCU%1. Проверьте кабель, питание цели и имя устройства в поле &apos;Цель&apos;.</translation>
    </message>
    <message>
        <source>The address is outside 32 bits.</source>
        <translation>Адрес выходит за пределы 32 бит.</translation>
    </message>
    <message>
        <source>Could not read address 0x%1%2.</source>
        <translation>Не удалось прочитать адрес 0x%1%2.</translation>
    </message>
    <message>
        <source>Simulation (ELF initial values)</source>
        <translation>Имитация (начальные значения из ELF)</translation>
    </message>
    <message>
        <source>Address 0x%1 is not in the ELF</source>
        <translation>Адреса 0x%1 нет в ELF</translation>
    </message>
    <message>
        <source>Could not list the USB probes: %1</source>
        <translation>Не удалось получить список USB-отладчиков: %1</translation>
    </message>
    <message>
        <source>Could not list the J-Links: %1</source>
        <translation>Не удалось получить список J-Link: %1</translation>
    </message>
    <message>
        <source>Unknown probe: %1</source>
        <translation>Неизвестный отладчик: %1</translation>
    </message>
    <message>
        <source>error</source>
        <translation>ошибка</translation>
    </message>
    <message>
        <source>could not read the target ID (IDCODE)</source>
        <translation>не удалось прочитать ID цели (IDCODE)</translation>
    </message>
    <message>
        <source>AP wait (WAIT)</source>
        <translation>AP ожидание (WAIT)</translation>
    </message>
    <message>
        <source>AP access error (FAULT)</source>
        <translation>ошибка доступа AP (FAULT)</translation>
    </message>
    <message>
        <source>AP error</source>
        <translation>ошибка AP</translation>
    </message>
    <message>
        <source>AP parity error</source>
        <translation>ошибка чётности AP</translation>
    </message>
    <message>
        <source>DP wait (WAIT)</source>
        <translation>DP ожидание (WAIT)</translation>
    </message>
    <message>
        <source>DP access error (FAULT)</source>
        <translation>ошибка доступа DP (FAULT)</translation>
    </message>
    <message>
        <source>DP error</source>
        <translation>ошибка DP</translation>
    </message>
    <message>
        <source>DP parity error</source>
        <translation>ошибка чётности DP</translation>
    </message>
    <message>
        <source>AP write data error</source>
        <translation>ошибка данных записи AP</translation>
    </message>
    <message>
        <source>AP sticky error</source>
        <translation>залипающая ошибка AP (sticky error)</translation>
    </message>
    <message>
        <source>AP sticky overrun</source>
        <translation>залипающее переполнение AP (sticky overrun)</translation>
    </message>
    <message>
        <source>invalid AP</source>
        <translation>недопустимый AP</translation>
    </message>
    <message>
        <source>status 0x%1</source>
        <translation>состояние 0x%1</translation>
    </message>
    <message>
        <source>(no driver)</source>
        <translation>(нет драйвера)</translation>
    </message>
    <message>
        <source>No WinUSB driver found for %1. Install ST&apos;s ST-Link USB driver (STSW-LINK009).</source>
        <translation>Драйвер WinUSB для %1 не найден. Установите USB-драйвер ST-Link от ST (STSW-LINK009).</translation>
    </message>
    <message>
        <source>ST-Link %1 failed: %2.</source>
        <translation>ST-Link: ошибка операции «%1»: %2.</translation>
    </message>
    <message>
        <source>This ST-Link firmware (%1) does not support SWD. Update the ST-Link firmware with STM32CubeProgrammer.</source>
        <translation>Эта прошивка ST-Link (%1) не поддерживает SWD. Обновите прошивку ST-Link с помощью STM32CubeProgrammer.</translation>
    </message>
    <message>
        <source>The ST-Link firmware is too old (%1, J24 or newer is needed). Update it with STM32CubeProgrammer.</source>
        <translation>Прошивка ST-Link слишком старая (%1, нужна J24 или новее). Обновите её с помощью STM32CubeProgrammer.</translation>
    </message>
    <message>
        <source>speed list</source>
        <translation>получение списка скоростей</translation>
    </message>
    <message>
        <source>speed setting</source>
        <translation>установка скорости</translation>
    </message>
    <message>
        <source>ST-Link not found (%1). Is it connected?</source>
        <translation>ST-Link не найден (%1). Он подключён?</translation>
    </message>
    <message>
        <source>No WinUSB driver found for the ST-Link. Install ST&apos;s ST-Link USB driver (STSW-LINK009).</source>
        <translation>Драйвер WinUSB для ST-Link не найден. Установите USB-драйвер ST-Link от ST (STSW-LINK009).</translation>
    </message>
    <message>
        <source>Could not read address 0x%1: %2.</source>
        <translation>Не удалось прочитать адрес 0x%1: %2.</translation>
    </message>
    <message>
        <source>%1 (code %2)</source>
        <translation>%1 (код %2)</translation>
    </message>
    <message>
        <source>Windows error</source>
        <translation>Ошибка Windows</translation>
    </message>
    <message>
        <source>The probe is in use by another program. Close the CubeIDE debug session or other programs that use the probe.</source>
        <translation>Отладчик занят другой программой. Закройте сеанс отладки CubeIDE или другие программы, использующие отладчик.</translation>
    </message>
    <message>
        <source>Could not open the probe: %1</source>
        <translation>Не удалось открыть отладчик: %1</translation>
    </message>
    <message>
        <source>Could not start WinUSB: %1</source>
        <translation>Не удалось запустить WinUSB: %1</translation>
    </message>
    <message>
        <source>The probe&apos;s USB endpoints were not found.</source>
        <translation>USB-конечные точки отладчика не найдены.</translation>
    </message>
    <message>
        <source>The probe is not open.</source>
        <translation>Отладчик не открыт.</translation>
    </message>
    <message>
        <source>USB write error: %1</source>
        <translation>Ошибка записи USB: %1</translation>
    </message>
    <message>
        <source>Incomplete USB write (%1/%2 bytes).</source>
        <translation>Неполная запись USB (%1/%2 байт).</translation>
    </message>
    <message>
        <source>USB read error: %1</source>
        <translation>Ошибка чтения USB: %1</translation>
    </message>
    <message>
        <source>Incomplete response from the probe (%1/%2 bytes).</source>
        <translation>Неполный ответ отладчика (%1/%2 байт).</translation>
    </message>
</context>
<context>
    <name>Sampler</name>
    <message>
        <source>The probe returned incomplete data.</source>
        <translation>Отладчик вернул неполные данные.</translation>
    </message>
    <message>
        <source>Could not open the CSV file: %1
%2</source>
        <translation>Не удалось открыть файл CSV: %1
%2</translation>
    </message>
    <message>
        <source>Could not write to the CSV file: %1</source>
        <translation>Не удалось записать в файл CSV: %1</translation>
    </message>
    <message>
        <source>Reading failed %1 times in a row: %2</source>
        <translation>Чтение не удалось %1 раз подряд: %2</translation>
    </message>
</context>
<context>
    <name>VariableTree</name>
    <message>
        <source>&lt;b&gt;ELF variables&lt;/b&gt; — tick the ones to log</source>
        <translation>&lt;b&gt;Переменные ELF&lt;/b&gt; — отметьте те, что нужно записывать</translation>
    </message>
    <message>
        <source>Search variables…</source>
        <translation>Поиск переменных…</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>Переменная</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>Тип</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>Адрес</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>Размер</translation>
    </message>
    <message>
        <source>File</source>
        <translation>Файл</translation>
    </message>
    <message>
        <source>This type cannot be logged</source>
        <translation>Этот тип нельзя записывать</translation>
    </message>
    <message>
        <source>… showing the first %1 elements (%2 in total)</source>
        <translation>… показаны первые %1 элементов (всего %2)</translation>
    </message>
</context>
<context>
    <name>WatchTable</name>
    <message>
        <source>Plot</source>
        <translation>График</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>Переменная</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>Тип</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>Адрес</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>Значение</translation>
    </message>
    <message>
        <source>Ticked variables are drawn on the plot below</source>
        <translation>Отмеченные переменные рисуются на графике ниже</translation>
    </message>
    <message>
        <source>Remove Selected</source>
        <translation>Удалить выбранные</translation>
    </message>
    <message>
        <source>Remove All</source>
        <translation>Удалить все</translation>
    </message>
    <message>
        <source>&lt;b&gt;Logged variables&lt;/b&gt; (%1)</source>
        <translation>&lt;b&gt;Записываемые переменные&lt;/b&gt; (%1)</translation>
    </message>
    <message>
        <source>Show on plot</source>
        <translation>Показать на графике</translation>
    </message>
</context>
<context>
    <name>main</name>
    <message>
        <source>ELF file to load at startup</source>
        <translation>файл ELF, загружаемый при запуске</translation>
    </message>
    <message>
        <source>add a simulated probe for trying without hardware</source>
        <translation>добавить имитацию отладчика для проверки без оборудования</translation>
    </message>
    <message>
        <source>write the probe/driver report to a file and exit</source>
        <translation>записать отчёт об отладчиках/драйверах в файл и выйти</translation>
    </message>
    <message>
        <source>FILE</source>
        <translation>ФАЙЛ</translation>
    </message>
</context>
</TS>
