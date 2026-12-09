<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="tr" sourcelanguage="en">
<context>
    <name>Diagnostics</name>
    <message>
        <source>%1 (kernel %2, %3)</source>
        <translation>%1 (çekirdek %2, %3)</translation>
    </message>
    <message>
        <source>USB debug devices:</source>
        <translation>USB hata ayıklayıcı cihazları:</translation>
    </message>
    <message>
        <source>%1:%2%3  %4  [%5]  driver=%6  WinUSB=%7</source>
        <translation>%1:%2%3  %4  [%5]  sürücü=%6  WinUSB=%7</translation>
    </message>
    <message>
        <source>no</source>
        <comment>WinUSB=no</comment>
        <translation>yok</translation>
    </message>
    <message>
        <source>yes</source>
        <comment>WinUSB=yes</comment>
        <translation>var</translation>
    </message>
    <message>
        <source>Could not list the USB devices: %1</source>
        <translation>USB listesi alınamadı: %1</translation>
    </message>
    <message>
        <source>(none)</source>
        <translation>(yok)</translation>
    </message>
    <message>
        <source>Connected probes: %1</source>
        <translation>Bağlı probe: %1</translation>
    </message>
    <message>
        <source>Warning: %1</source>
        <translation>Uyarı: %1</translation>
    </message>
    <message>
        <source>ELF: %1 -&gt; %2 variables</source>
        <translation>ELF: %1 -&gt; %2 değişken</translation>
    </message>
    <message>
        <source>Could not read the ELF: %1</source>
        <translation>ELF okunamadı: %1</translation>
    </message>
</context>
<context>
    <name>Elf</name>
    <message>
        <source>The DWARF data is corrupt (%1).</source>
        <translation>DWARF verisi bozuk (%1).</translation>
    </message>
    <message>
        <source>Unsupported DWARF form (0x%1).</source>
        <translation>Desteklenmeyen DWARF biçimi (form 0x%1).</translation>
    </message>
    <message>
        <source>The ELF file is corrupt or incomplete.</source>
        <translation>ELF dosyası bozuk ya da eksik.</translation>
    </message>
    <message>
        <source>Could not open the file: %1
%2</source>
        <translation>Dosya açılamadı: %1
%2</translation>
    </message>
    <message>
        <source>This is not an ELF file: %1</source>
        <translation>Bu bir ELF dosyası değil: %1</translation>
    </message>
    <message>
        <source>Unknown ELF class.</source>
        <translation>Tanınmayan ELF sınıfı.</translation>
    </message>
    <message>
        <source>Big-endian ELF files are not supported.</source>
        <translation>Big-endian ELF dosyaları desteklenmiyor.</translation>
    </message>
    <message>
        <source>Unsupported compressed section: %1</source>
        <translation>Desteklenmeyen sıkıştırılmış bölüm: %1</translation>
    </message>
    <message>
        <source>Could not decompress the section: %1</source>
        <translation>Sıkıştırılmış bölüm açılamadı: %1</translation>
    </message>
    <message>
        <source>&lt;anonymous&gt;</source>
        <translation>&lt;anonim&gt;</translation>
    </message>
    <message>
        <source>The ELF file has no debug (DWARF) information. Build the project with -g.</source>
        <translation>ELF dosyasında debug (DWARF) bilgisi yok. Projeyi -g ile derleyin.</translation>
    </message>
</context>
<context>
    <name>LogPanel</name>
    <message>
        <source>Connection and Log</source>
        <translation>Bağlantı ve Log</translation>
    </message>
    <message>
        <source>Refresh</source>
        <translation>Yenile</translation>
    </message>
    <message>
        <source>Search for connected probes again</source>
        <translation>Bağlı probe&apos;ları tekrar ara</translation>
    </message>
    <message>
        <source>J-Link only: device name (e.g. STM32F407VG, STM32G474RE).
&apos;cortex_m&apos; connects as a generic Cortex-M.
ST-Link and CMSIS-DAP do not use this field.</source>
        <translation>Yalnızca J-Link için: cihaz adı (ör. STM32F407VG, STM32G474RE).
&apos;cortex_m&apos; genel bir Cortex-M olarak bağlanır.
ST-Link ve CMSIS-DAP bu alanı kullanmaz.</translation>
    </message>
    <message>
        <source>Probe:</source>
        <translation>Probe:</translation>
    </message>
    <message>
        <source>Target:</source>
        <translation>Hedef:</translation>
    </message>
    <message>
        <source>Period:</source>
        <translation>Periyot:</translation>
    </message>
    <message>
        <source>Log folder:</source>
        <translation>Log klasörü:</translation>
    </message>
    <message>
        <source>Standard  ( ,  and  . )</source>
        <translation>Standart  ( ,  ve  . )</translation>
    </message>
    <message>
        <source>Excel TR  ( ;  and  , )</source>
        <translation>Excel TR  ( ;  ve  , )</translation>
    </message>
    <message>
        <source>■  Stop Logging</source>
        <translation>■  Logu Durdur</translation>
    </message>
    <message>
        <source>▶  Start Logging</source>
        <translation>▶  Logu Başlat</translation>
    </message>
    <message>
        <source>No probe found — is an ST-Link / J-Link / CMSIS-DAP plugged in?</source>
        <translation>Probe bulunamadı — ST-Link / J-Link / CMSIS-DAP takılı mı?</translation>
    </message>
    <message>
        <source>Choose the log folder</source>
        <translation>Log klasörü seç</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source>Ready</source>
        <translation>Hazır</translation>
    </message>
    <message>
        <source>Open ELF…</source>
        <translation>ELF Aç…</translation>
    </message>
    <message>
        <source>Reload</source>
        <translation>Yeniden Yükle</translation>
    </message>
    <message>
        <source>Reads the ELF again after the firmware was rebuilt, keeping the selected variables.</source>
        <translation>Firmware yeniden derlendiyse ELF&apos;i tekrar okur, seçili değişkenleri korur.</translation>
    </message>
    <message>
        <source>Light theme</source>
        <translation>Beyaz tema</translation>
    </message>
    <message>
        <source>Dark theme</source>
        <translation>Siyah tema</translation>
    </message>
    <message>
        <source>Color theme</source>
        <translation>Renk teması</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>Dil</translation>
    </message>
    <message>
        <source>No ELF file selected</source>
        <translation>ELF dosyası seçilmedi</translation>
    </message>
    <message>
        <source>built: %1</source>
        <translation>derleme: %1</translation>
    </message>
    <message>
        <source>A log is running. Stop it and quit?</source>
        <translation>Log devam ediyor. Durdurup çıkılsın mı?</translation>
    </message>
    <message>
        <source>Choose an ELF file</source>
        <translation>ELF dosyası seç</translation>
    </message>
    <message>
        <source>ELF (*.elf *.axf *.out);;All files (*)</source>
        <translation>ELF (*.elf *.axf *.out);;Tüm dosyalar (*)</translation>
    </message>
    <message>
        <source>Reading ELF: %1 …</source>
        <translation>ELF okunuyor: %1 …</translation>
    </message>
    <message>
        <source>Reading ELF… %1/%2 compilation units</source>
        <translation>ELF okunuyor… %1/%2 derleme birimi</translation>
    </message>
    <message>
        <source>Could not read the ELF</source>
        <translation>ELF okunamadı</translation>
    </message>
    <message>
        <source>Global/static variables found: %1</source>
        <translation>%1 global/static değişken bulundu</translation>
    </message>
    <message>
        <source>Some variables were not found</source>
        <translation>Bazı değişkenler bulunamadı</translation>
    </message>
    <message>
        <source>Variables that are not in the new ELF were removed from the list:</source>
        <translation>Yeni ELF içinde olmayan değişkenler listeden çıkarıldı:</translation>
    </message>
    <message>
        <source>The variable list cannot change while logging. Stop the log first.</source>
        <translation>Log sırasında değişken listesi değiştirilemez. Önce logu durdurun.</translation>
    </message>
    <message>
        <source>The plot shows at most %1 variables. Untick the &apos;Plot&apos; box of one first.</source>
        <translation>Grafikte en fazla %1 değişken gösterilebilir. Önce birinin &apos;Grafik&apos; kutusunu kaldırın.</translation>
    </message>
    <message>
        <source>Stopping…</source>
        <translation>Durduruluyor…</translation>
    </message>
    <message>
        <source>Open an ELF file first.</source>
        <translation>Önce bir ELF dosyası açın.</translation>
    </message>
    <message>
        <source>Tick at least one variable to log.</source>
        <translation>Loglamak için en az bir değişken işaretleyin.</translation>
    </message>
    <message>
        <source>No probe is connected. Plug in the probe and press &apos;Refresh&apos;.</source>
        <translation>Bağlı bir probe yok. Probe&apos;u takıp &apos;Yenile&apos;ye basın.</translation>
    </message>
    <message>
        <source>Log folder</source>
        <translation>Log klasörü</translation>
    </message>
    <message>
        <source>Could not create the folder:
%1</source>
        <translation>Klasör oluşturulamadı:
%1</translation>
    </message>
    <message>
        <source>Connecting…</source>
        <translation>Bağlanıyor…</translation>
    </message>
    <message>
        <source>● Recording  %1 samples  ·  %2 Hz  ·  %3 reads/sample  ·  %4 errors  ·  %5</source>
        <translation>● Kaydediliyor  %1 örnek  ·  %2 Hz  ·  %3 okuma/örnek  ·  %4 hata  ·  %5</translation>
    </message>
    <message>
        <source>(last error: %1)</source>
        <translation>(son hata: %1)</translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>Hata: %1</translation>
    </message>
    <message>
        <source>Log stopped</source>
        <translation>Log durdu</translation>
    </message>
    <message>
        <source>Log finished: %1 samples, %2 s, avg. %3 Hz  →  %4</source>
        <translation>Log tamamlandı: %1 örnek, %2 s, ort. %3 Hz  →  %4</translation>
    </message>
</context>
<context>
    <name>PlotPanel</name>
    <message>
        <source>All</source>
        <translation>Tümü</translation>
    </message>
    <message>
        <source>%1 min</source>
        <translation>%1 dk</translation>
    </message>
    <message>
        <source>Time span shown while following</source>
        <translation>Takip açıkken gösterilen zaman aralığı</translation>
    </message>
    <message>
        <source>Follow</source>
        <translation>Takip</translation>
    </message>
    <message>
        <source>Show the newest samples: the plot scrolls while logging.
Turns off when you zoom or pan.</source>
        <translation>Son örnekleri göster: log sırasında grafik kayar.
Yakınlaştırınca ya da kaydırınca kapanır.</translation>
    </message>
    <message>
        <source>Auto Y</source>
        <translation>Oto Y</translation>
    </message>
    <message>
        <source>Scale the Y axis to the visible values</source>
        <translation>Y eksenini görünen değerlere göre ölçekle</translation>
    </message>
    <message>
        <source>Reset View</source>
        <translation>Görünümü Sıfırla</translation>
    </message>
    <message>
        <source>Turns Follow and Auto Y back on</source>
        <translation>Takip ve Oto Y&apos;yi yeniden açar</translation>
    </message>
    <message>
        <source>Clear Cursors</source>
        <translation>İmleçleri Kaldır</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>Değişken</translation>
    </message>
    <message>
        <source>Cursor 1</source>
        <translation>İmleç 1</translation>
    </message>
    <message>
        <source>Cursor 2</source>
        <translation>İmleç 2</translation>
    </message>
    <message>
        <source>Left click: Cursor 1  ·  Right click: Cursor 2  ·  drag a cursor to move it
Wheel: zoom time  ·  Ctrl+Wheel: zoom Y
Drag with the middle button or Ctrl+left button: pan</source>
        <translation>Sol tık: İmleç 1  ·  Sağ tık: İmleç 2  ·  imleci sürükleyerek taşıyın
Tekerlek: zamanı yakınlaştır  ·  Ctrl+Tekerlek: Y&apos;yi yakınlaştır
Orta tuş ya da Ctrl+sol tuş ile sürükle: kaydır</translation>
    </message>
    <message>
        <source>Plot</source>
        <translation>Grafik</translation>
    </message>
    <message>
        <source>Window:</source>
        <translation>Pencere:</translation>
    </message>
    <message>
        <source>Time (s)</source>
        <translation>Zaman (s)</translation>
    </message>
    <message>
        <source>This variable is not in the last log</source>
        <translation>Bu değişken son logda yok</translation>
    </message>
    <message>
        <source>Place both cursors to measure Δt.</source>
        <translation>Δt için iki imleci de yerleştirin.</translation>
    </message>
</context>
<context>
    <name>PlotView</name>
    <message>
        <source>No variables to plot: tick the &apos;Plot&apos; box in the table.</source>
        <translation>Grafikte gösterilecek değişken yok: tablodaki &apos;Grafik&apos; kutusunu işaretleyin.</translation>
    </message>
    <message>
        <source>The ticked variables are drawn here when a log starts.</source>
        <translation>Log başlatıldığında işaretli değişkenler burada çizilir.</translation>
    </message>
</context>
<context>
    <name>Probe</name>
    <message>
        <source>target busy (WAIT)</source>
        <translation>hedef meşgul (WAIT)</translation>
    </message>
    <message>
        <source>access error (FAULT)</source>
        <translation>erişim hatası (FAULT)</translation>
    </message>
    <message>
        <source>no response from the target (NO ACK)</source>
        <translation>hedef yanıt vermiyor (NO ACK)</translation>
    </message>
    <message>
        <source>SWD response %1</source>
        <translation>SWD yanıtı %1</translation>
    </message>
    <message>
        <source>Could not open the CMSIS-DAP: %1</source>
        <translation>CMSIS-DAP açılamadı: %1</translation>
    </message>
    <message>
        <source>CMSIS-DAP (HID) write error: %1</source>
        <translation>CMSIS-DAP (HID) yazma hatası: %1</translation>
    </message>
    <message>
        <source>CMSIS-DAP (HID) read error: %1</source>
        <translation>CMSIS-DAP (HID) okuma hatası: %1</translation>
    </message>
    <message>
        <source>The probe does not respond (USB timeout).</source>
        <translation>Probe yanıt vermiyor (USB zaman aşımı).</translation>
    </message>
    <message>
        <source>The probe was disconnected (USB). %1</source>
        <translation>Probe bağlantısı koptu (USB). %1</translation>
    </message>
    <message>
        <source>Unexpected CMSIS-DAP response (command 0x%1).</source>
        <translation>CMSIS-DAP beklenmeyen yanıt verdi (komut 0x%1).</translation>
    </message>
    <message>
        <source>Incomplete CMSIS-DAP response.</source>
        <translation>CMSIS-DAP yanıtı eksik.</translation>
    </message>
    <message>
        <source>SWD protocol error.</source>
        <translation>SWD protokol hatası.</translation>
    </message>
    <message>
        <source>SWD access failed: %1.</source>
        <translation>SWD erişimi başarısız: %1.</translation>
    </message>
    <message>
        <source>CMSIS-DAP probe not found (%1). Is it connected?</source>
        <translation>CMSIS-DAP probe bulunamadı (%1). Bağlı mı?</translation>
    </message>
    <message>
        <source>The CMSIS-DAP could not switch to SWD mode.</source>
        <translation>CMSIS-DAP SWD moduna geçemedi.</translation>
    </message>
    <message>
        <source>Could not connect to the target MCU over SWD (%1). Check the cable, the target&apos;s power supply and the SWDIO/SWCLK/GND connections.</source>
        <translation>Hedef MCU&apos;ya SWD ile bağlanılamadı (%1). Kabloyu, hedefin beslemesini ve SWDIO/SWCLK/GND bağlantılarını kontrol edin.</translation>
    </message>
    <message>
        <source>Could not power up the target&apos;s debug unit.</source>
        <translation>Hedefin debug birimi açılamadı (power-up).</translation>
    </message>
    <message>
        <source>JLink_x64.dll not found (SEGGER J-Link Software is not installed)</source>
        <translation>JLink_x64.dll bulunamadı (SEGGER J-Link Software kurulu değil)</translation>
    </message>
    <message>
        <source>The J-Link DLL has no %1 (old version?)</source>
        <translation>J-Link DLL&apos;inde %1 yok (eski sürüm?)</translation>
    </message>
    <message>
        <source>J-Link is not available: %1.</source>
        <translation>J-Link kullanılamıyor: %1.</translation>
    </message>
    <message>
        <source>J-Link not found (%1). Is it connected, or in use by another program?</source>
        <translation>J-Link bulunamadı (%1). Bağlı mı, başka bir program kullanıyor mu?</translation>
    </message>
    <message>
        <source>Could not open the J-Link: %1</source>
        <translation>J-Link açılamadı: %1</translation>
    </message>
    <message>
        <source>The J-Link did not accept the device name (%1): %2</source>
        <translation>J-Link cihaz adı kabul edilmedi (%1): %2</translation>
    </message>
    <message>
        <source>The J-Link could not connect to the target MCU%1. Check the cable, the target&apos;s power supply and the device name in the &apos;Target&apos; field.</source>
        <translation>J-Link hedef MCU&apos;ya bağlanamadı%1. Kabloyu, hedefin beslemesini ve &apos;Hedef&apos; alanındaki cihaz adını kontrol edin.</translation>
    </message>
    <message>
        <source>The address is outside 32 bits.</source>
        <translation>Adres 32 bit dışında.</translation>
    </message>
    <message>
        <source>Could not read address 0x%1%2.</source>
        <translation>0x%1 adresi okunamadı%2.</translation>
    </message>
    <message>
        <source>Simulation (ELF initial values)</source>
        <translation>Simülasyon (ELF başlangıç değerleri)</translation>
    </message>
    <message>
        <source>Address 0x%1 is not in the ELF</source>
        <translation>0x%1 adresi ELF içinde yok</translation>
    </message>
    <message>
        <source>Could not list the USB probes: %1</source>
        <translation>USB probe listesi alınamadı: %1</translation>
    </message>
    <message>
        <source>Could not list the J-Links: %1</source>
        <translation>J-Link listesi alınamadı: %1</translation>
    </message>
    <message>
        <source>Unknown probe: %1</source>
        <translation>Bilinmeyen probe: %1</translation>
    </message>
    <message>
        <source>error</source>
        <translation>hata</translation>
    </message>
    <message>
        <source>could not read the target ID (IDCODE)</source>
        <translation>hedef kimliği (IDCODE) okunamadı</translation>
    </message>
    <message>
        <source>AP wait (WAIT)</source>
        <translation>AP bekleme (WAIT)</translation>
    </message>
    <message>
        <source>AP access error (FAULT)</source>
        <translation>AP erişim hatası (FAULT)</translation>
    </message>
    <message>
        <source>AP error</source>
        <translation>AP hatası</translation>
    </message>
    <message>
        <source>AP parity error</source>
        <translation>AP parite hatası</translation>
    </message>
    <message>
        <source>DP wait (WAIT)</source>
        <translation>DP bekleme (WAIT)</translation>
    </message>
    <message>
        <source>DP access error (FAULT)</source>
        <translation>DP erişim hatası (FAULT)</translation>
    </message>
    <message>
        <source>DP error</source>
        <translation>DP hatası</translation>
    </message>
    <message>
        <source>DP parity error</source>
        <translation>DP parite hatası</translation>
    </message>
    <message>
        <source>AP write data error</source>
        <translation>AP yazma verisi hatası</translation>
    </message>
    <message>
        <source>AP sticky error</source>
        <translation>AP yapışkan hata (sticky error)</translation>
    </message>
    <message>
        <source>AP sticky overrun</source>
        <translation>AP taşma hatası (sticky overrun)</translation>
    </message>
    <message>
        <source>invalid AP</source>
        <translation>geçersiz AP</translation>
    </message>
    <message>
        <source>status 0x%1</source>
        <translation>durum 0x%1</translation>
    </message>
    <message>
        <source>(no driver)</source>
        <translation>(sürücü yok)</translation>
    </message>
    <message>
        <source>No WinUSB driver found for %1. Install ST&apos;s ST-Link USB driver (STSW-LINK009).</source>
        <translation>%1 için WinUSB sürücüsü bulunamadı. ST&apos;nin ST-Link USB sürücüsünü (STSW-LINK009) kurun.</translation>
    </message>
    <message>
        <source>ST-Link %1 failed: %2.</source>
        <translation>ST-Link %1 başarısız: %2.</translation>
    </message>
    <message>
        <source>This ST-Link firmware (%1) does not support SWD. Update the ST-Link firmware with STM32CubeProgrammer.</source>
        <translation>Bu ST-Link yazılımı (%1) SWD desteklemiyor. ST-Link firmware&apos;ini STM32CubeProgrammer ile güncelleyin.</translation>
    </message>
    <message>
        <source>The ST-Link firmware is too old (%1, J24 or newer is needed). Update it with STM32CubeProgrammer.</source>
        <translation>ST-Link firmware&apos;i çok eski (%1, en az J24 gerekli). STM32CubeProgrammer ile güncelleyin.</translation>
    </message>
    <message>
        <source>speed list</source>
        <translation>hız listesi</translation>
    </message>
    <message>
        <source>speed setting</source>
        <translation>hız ayarı</translation>
    </message>
    <message>
        <source>ST-Link not found (%1). Is it connected?</source>
        <translation>ST-Link bulunamadı (%1). Bağlı mı?</translation>
    </message>
    <message>
        <source>No WinUSB driver found for the ST-Link. Install ST&apos;s ST-Link USB driver (STSW-LINK009).</source>
        <translation>ST-Link için WinUSB sürücüsü bulunamadı. ST&apos;nin ST-Link USB sürücüsünü (STSW-LINK009) kurun.</translation>
    </message>
    <message>
        <source>Could not read address 0x%1: %2.</source>
        <translation>0x%1 adresi okunamadı: %2.</translation>
    </message>
    <message>
        <source>%1 (code %2)</source>
        <translation>%1 (kod %2)</translation>
    </message>
    <message>
        <source>Windows error</source>
        <translation>Windows hatası</translation>
    </message>
    <message>
        <source>The probe is in use by another program. Close the CubeIDE debug session or other programs that use the probe.</source>
        <translation>Probe başka bir program tarafından kullanılıyor. CubeIDE debug oturumunu ya da probe kullanan diğer programları kapatın.</translation>
    </message>
    <message>
        <source>Could not open the probe: %1</source>
        <translation>Probe açılamadı: %1</translation>
    </message>
    <message>
        <source>Could not start WinUSB: %1</source>
        <translation>WinUSB başlatılamadı: %1</translation>
    </message>
    <message>
        <source>The probe&apos;s USB endpoints were not found.</source>
        <translation>Probe&apos;un USB uç noktaları bulunamadı.</translation>
    </message>
    <message>
        <source>The probe is not open.</source>
        <translation>Probe açık değil.</translation>
    </message>
    <message>
        <source>USB write error: %1</source>
        <translation>USB yazma hatası: %1</translation>
    </message>
    <message>
        <source>Incomplete USB write (%1/%2 bytes).</source>
        <translation>USB yazma eksik kaldı (%1/%2 bayt).</translation>
    </message>
    <message>
        <source>USB read error: %1</source>
        <translation>USB okuma hatası: %1</translation>
    </message>
    <message>
        <source>Incomplete response from the probe (%1/%2 bytes).</source>
        <translation>Probe&apos;dan eksik yanıt geldi (%1/%2 bayt).</translation>
    </message>
</context>
<context>
    <name>Sampler</name>
    <message>
        <source>The probe returned incomplete data.</source>
        <translation>Probe eksik veri döndürdü.</translation>
    </message>
    <message>
        <source>Could not open the CSV file: %1
%2</source>
        <translation>CSV dosyası açılamadı: %1
%2</translation>
    </message>
    <message>
        <source>Could not write to the CSV file: %1</source>
        <translation>CSV dosyasına yazılamadı: %1</translation>
    </message>
    <message>
        <source>Reading failed %1 times in a row: %2</source>
        <translation>Okuma art arda %1 kez başarısız: %2</translation>
    </message>
</context>
<context>
    <name>VariableTree</name>
    <message>
        <source>&lt;b&gt;ELF variables&lt;/b&gt; — tick the ones to log</source>
        <translation>&lt;b&gt;ELF değişkenleri&lt;/b&gt; — loglamak istediklerinizi işaretleyin</translation>
    </message>
    <message>
        <source>Search variables…</source>
        <translation>Değişken ara…</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>Değişken</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>Tip</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>Adres</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>Boyut</translation>
    </message>
    <message>
        <source>File</source>
        <translation>Dosya</translation>
    </message>
    <message>
        <source>This type cannot be logged</source>
        <translation>Bu tip loglanamaz</translation>
    </message>
    <message>
        <source>… showing the first %1 elements (%2 in total)</source>
        <translation>… ilk %1 eleman gösteriliyor (toplam %2)</translation>
    </message>
</context>
<context>
    <name>WatchTable</name>
    <message>
        <source>Plot</source>
        <translation>Grafik</translation>
    </message>
    <message>
        <source>Variable</source>
        <translation>Değişken</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>Tip</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>Adres</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>Değer</translation>
    </message>
    <message>
        <source>Ticked variables are drawn on the plot below</source>
        <translation>İşaretli değişkenler aşağıdaki grafikte çizilir</translation>
    </message>
    <message>
        <source>Remove Selected</source>
        <translation>Seçileni Kaldır</translation>
    </message>
    <message>
        <source>Remove All</source>
        <translation>Tümünü Kaldır</translation>
    </message>
    <message>
        <source>&lt;b&gt;Logged variables&lt;/b&gt; (%1)</source>
        <translation>&lt;b&gt;Loglanacak değişkenler&lt;/b&gt; (%1)</translation>
    </message>
    <message>
        <source>Show on plot</source>
        <translation>Grafikte göster</translation>
    </message>
</context>
<context>
    <name>main</name>
    <message>
        <source>ELF file to load at startup</source>
        <translation>açılışta yüklenecek ELF dosyası</translation>
    </message>
    <message>
        <source>add a simulated probe for trying without hardware</source>
        <translation>donanımsız deneme için simülasyon probe&apos;u ekle</translation>
    </message>
    <message>
        <source>write the probe/driver report to a file and exit</source>
        <translation>probe/sürücü raporunu dosyaya yaz ve çık</translation>
    </message>
    <message>
        <source>FILE</source>
        <translation>DOSYA</translation>
    </message>
</context>
</TS>
