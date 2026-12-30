# RT_Monitor (Qt / C++)

[🇬🇧 English](README.md) | **🇹🇷 Türkçe**

RT_Monitor'ün C++ ve Qt 6 ile yazılmış sürümü. İşlevi `03_Software/PyQt` sürümüyle aynıdır:
**.elf seç → değişkenleri işaretle → MCU çalışırken değerleri CSV'ye logla.**

MCU durdurulmaz ve resetlenmez: probe "attach" modunda bağlanır ve RAM'i SWD üzerinden arka planda okur.
Python, pyOCD ya da libusb gerekmez. ELF/DWARF okuyucu ve probe sürücüleri programın içindedir.

## Exe

Hazır sürüm [GitHub Releases](https://github.com/gokhanpacal/RT_Monitor/releases/latest) sayfasında iki biçimde durur:

- `RT_Monitor_v<sürüm>_setup.exe`: kurulum dosyası. Programı `Program Files\RT Monitor` altına kurar
  (yönetici yetkisi yoksa yalnızca o kullanıcı için `%LOCALAPPDATA%\Programs` altına), Başlat menüsüne
  **RT Monitor** ve **RT Monitor (simulator)** kısayollarını, isteğe bağlı olarak masaüstü kısayolunu ekler.
  Program, Windows'un Uygulamalar listesinden kaldırılabilir. Yeni sürümün kurulum dosyası eskisinin üzerine kurar.
- `RT_Monitor_v<sürüm>_win64.zip`: kurulumsuz sürüm. Zip'i açın ve içindeki `RT_Monitor.exe` dosyasını çalıştırın.

Zip'teki klasör repoda da vardır: `04_Release\Qt\RT_Monitor_v<sürüm>\RT_Monitor.exe`.
Başka bir bilgisayara **`RT_Monitor_v<sürüm>` klasörünün tamamını** kopyalayın. Exe, yanındaki Qt
DLL'lerine ve `platforms`, `styles`, `translations` gibi alt klasörlere ihtiyaç duyar.

Probe sürücüleri o bilgisayarda kurulu olmalıdır:

| Probe | Gereken |
|---|---|
| ST-Link V2 / V2-1 / V3 | ST-Link USB sürücüsü (STSW-LINK009, CubeIDE ile de kurulur) |
| CMSIS-DAP v2 (DAPLink, Pico debugprobe vb.) | Ek sürücü gerekmez (WinUSB kendiliğinden yüklenir) |
| CMSIS-DAP v1 (HID) | Ek sürücü gerekmez |
| J-Link | SEGGER J-Link yazılımı (program `JLink_x64.dll` dosyasını kullanır) |

Probe görünmüyorsa şu komut bir tanı raporu yazar (USB aygıtları, sürücüler, J-Link DLL'i, bağlı probe'lar):

```powershell
..\..\04_Release\Qt\RT_Monitor_v0.3.0\RT_Monitor.exe --diag rapor.txt
```

## Derleme

Gerekenler: Qt 6.2 MinGW 64-bit, Qt'nin MinGW 8.1 derleyicisi, CMake ve Ninja (hepsi Qt kurulumundan gelir).
Varsayılan yollar `C:\Qt\6.2.0\mingw81_64` ve `C:\Qt\Tools\...` şeklindedir. Farklıysa betiğe parametre
olarak verin (`-QtDir`, `-MinGWDir`, `-CMakeDir`, `-NinjaDir`, kurulum dosyası için `-InnoDir`).

Sürüm paketini üretmek için (bu klasörde):

```powershell
.\build_release.ps1
```

Betik Release derlemesi yapar, testleri çalıştırır, `windeployqt` ile Qt DLL'lerini toplar, her arayüz dili için
Qt'nin `qtbase_<dil>.qm` çevirisini `translations` klasörüne koyar ve `04_Release\Qt\RT_Monitor_v<sürüm>`
klasörünü oluşturur. Yanına, GitHub Release'e yüklenecek iki dosyayı da koyar (ikisi de git'e eklenmez):

- `RT_Monitor_v<sürüm>_win64.zip`: o klasörün zip'i.
- `RT_Monitor_v<sürüm>_setup.exe`: `installer\rt_monitor.iss` betiğinden üretilen kurulum dosyası. Bunun için
  [Inno Setup 6](https://jrsoftware.org/isinfo.php) gerekir (`winget install JRSoftware.InnoSetup`). Betik
  `ISCC.exe`'yi kendisi bulur; başka bir yerdeyse klasörü `-InnoDir` ile verin. Inno Setup yoksa bu adım bir
  uyarıyla atlanır.

Sürüm numarası `CMakeLists.txt` içindeki `project(RT_Monitor VERSION ...)` değeridir; exe'nin Özellikler >
Ayrıntılar sekmesindeki sürüm ve kurulum dosyasının sürümü de buradan gelir. Bu değeri artırırsanız eski sürümler
yerinde kalır, artırmazsanız aynı klasör silinip yeniden oluşturulur.

Uygulama ikonu `resources\rt_monitor.svg` dosyasından çizilmiştir: exe'ye `rt_monitor.ico` (16–256 px) gömülür,
pencere ve görev çubuğu ikonu `icon_*.png` dosyalarından gelir. İkon değişirse bu dosyaları SVG'den yeniden üretin.

Qt Creator ile geliştirmek için `CMakeLists.txt` dosyasını açmanız yeterlidir.

## Çalıştırma

```powershell
RT_Monitor.exe [dosya.elf] [--sim] [--diag rapor.txt]
```

- `dosya.elf`: açılışta bu ELF'i yükler (`.elf` dosyasını exe'nin üzerine sürüklemek de olur).
- `--sim`: donanım olmadan denemek için listeye bir simülasyon probe'u ekler. Bu probe ELF içindeki
  başlangıç değerlerini döndürür.
- `--diag rapor.txt`: pencere açmadan tanı raporu yazar.

## Kullanım

Bu belgedeki düğme ve alan adları Türkçe arayüzdeki adlardır. Arayüz ilk açılışta İngilizcedir
(**Open ELF…**, **Start Logging**, **Plot** ...); dili değiştirmek için [Dil](#dil) bölümüne bakın.

1. **ELF Aç…** ile firmware'in `.elf` dosyasını seçin (CubeIDE'de genelde `Debug/<proje>.elf`).
   Proje `-g` (debug bilgisi) ile derlenmiş olmalı.
2. Soldaki ağaçta loglamak istediğiniz değişkenleri işaretleyin. Struct, dizi ve bitfield'ları açıp
   alt elemanlarını tek tek seçebilirsiniz. Çift tıklama da işaretler.
3. Alttan probe'u seçin (ST-Link, J-Link veya CMSIS-DAP), SWD hızını, periyodu ve log klasörünü ayarlayın.
4. **Logu Başlat**. Sağdaki tabloda anlık değerler görünür. Her başlatmada yeni bir
   `rtlog_YYYYMMDD_HHMMSS.csv` dosyası oluşur.
5. Firmware'i yeniden derlediyseniz **Yeniden Yükle**'ye basın. Seçimleriniz korunur, adresler güncellenir.

## Grafik ve imleçler

Sağdaki tablonun **Grafik** sütunundaki kutusu işaretli değişkenler alttaki grafikte çizilir. Yeni eklenen
değişkenler kendiliğinden işaretlenir. Aynı anda en fazla 8 değişken çizilir; her biri tabloda ve imleç
tablosunda gösterilen sabit bir renk alır. Bu kutular log sırasında da değiştirilebilir (log içeriği değişmez,
yalnızca çizim değişir). Grafik, CSV'ye yazılan örneklerin tamamını gösterir; zaman ekseni CSV'deki `time_s`
ile aynıdır. Log durduktan sonra veriler grafikte kalır, bir sonraki **Logu Başlat** grafiği temizler.

- **Pencere**: Takip açıkken gösterilen zaman aralığı (1 s … 5 dk ya da Tümü).
- **Takip**: son örnekleri gösterir, grafik log sırasında kayar. Yakınlaştırınca ya da kaydırınca kapanır.
- **Oto Y**: Y eksenini görünen değerlere göre ölçekler. Ctrl+Tekerlek ile Y yakınlaştırılınca kapanır.
- **Görünümü Sıfırla**: Takip ve Oto Y'yi yeniden açar.

Fare ile:

| İşlem | Sonuç |
|---|---|
| Sol tık / sürükle | İmleç 1'i yerleştirir ya da taşır |
| Sağ tık / sürükle | İmleç 2'yi yerleştirir ya da taşır |
| Bir imlecin yakınına tıklayıp sürükleme | O imleci taşır |
| Tekerlek | Zamanı farenin olduğu yerde yakınlaştırır / uzaklaştırır |
| Ctrl+Tekerlek | Y eksenini yakınlaştırır / uzaklaştırır |
| Orta tuş ya da Ctrl+sol tuş ile sürükleme | Grafiği kaydırır |
| Grafiğin üzerinde gezinme | En yakın örneğin zamanını ve değerlerini gösterir |

İmleçler en yakın örneğe oturur. Sağdaki imleç tablosu her çizilen değişkenin İmleç 1 ve İmleç 2'deki
değerini ve farkını (Δ = 2 − 1) gösterir; enum'lar adıyla, pointer'lar onaltılık yazılır. Tablonun altında
Δt ve 1/Δt (Hz) yazar. **İmleçleri Kaldır** iki imleci de siler.

Grafik, bellekte yaklaşık 10 milyon değer tutar (değişken sayısına bölünür, örn. 10 değişkenle 1 milyon
örnek). Daha uzun loglarda grafikten en eski örnekler düşer; CSV dosyası her zaman eksiksizdir.

Sağ üstten **Beyaz tema** ya da **Siyah tema** seçilebilir.

Son açılan ELF, seçili değişkenler, tema, dil ve ayarlar bir sonraki açılışta geri yüklenir. Bu ayarlar
PyQt sürümünün ayarlarından ayrı tutulur (`HKCU\Software\RT_Monitor\RT_Monitor_Qt`).

## Dil

Arayüz dili sağ üstteki, tema kutusunun yanındaki dil kutusundan seçilir: English, Deutsch, Español,
Français, Italiano, Português (Brasil), Türkçe, Русский, 简体中文, 日本語 ve 한국어. Her dil kendi adıyla
listelenir, böylece hangi dil seçili olursa olsun bulunabilir.

- İlk açılışta arayüz İngilizcedir; Windows'un dili dikkate alınmaz.
- Seçim hemen uygulanır, programı yeniden başlatmak gerekmez. Seçilen dil ayarlarda (`language`) saklanır
  ve bir sonraki açılışta geri yüklenir.
- Qt'nin kendi metinleri de (onay pencerelerindeki Evet/Hayır/İptal düğmeleri, `--help`) seçilen dili izler.
  Bunlar exe'nin yanındaki `translations` klasöründeki `qtbase_<dil>.qm` dosyalarından gelir.
  `--diag` raporu da kayıtlı dilde yazılır.
- Dil yalnızca ekrandaki metinleri değiştirir. CSV dosyası her dilde aynıdır: sütun adları, `time_s` sütunu,
  `rtlog_YYYYMMDD_HHMMSS.csv` dosya adı, ayraçlar ve ondalık işaretleri değişmez. Yalnızca iki biçim
  seçeneğinin adı çevrilir.
- Probe'dan gelen hata mesajları, oluştukları andaki dilde kalır.

Koddaki metinler İngilizcedir. Çeviriler `translations/rt_monitor_<dil>.ts` dosyalarındadır (Qt Linguist ile
düzenlenir) ve derlemede `.qm` olarak exe'nin içine gömülür. Koddaki bir metni değiştirdikten ya da yeni bir
metin ekledikten sonra `.ts` dosyalarını şu komutla güncelleyin, ardından eksik çevirileri Qt Linguist'te
tamamlayın:

```powershell
cmake --build build --target update_translations
```

Yeni bir dil eklemek için `CMakeLists.txt` içindeki `RTM_TS_FILES` listesine `translations/rt_monitor_<kod>.ts`
dosyasını, `src/ui/language.cpp` içindeki listeye de dil kodunu ve dilin kendi adını ekleyin, sonra yukarıdaki
komutu çalıştırın.

## CSV biçimi

İlk sütun `time_s` (logun başından itibaren geçen saniye). Diğer sütunlar değişken adlarıdır,
örneğin `g_motor.pid.kp` veya `buf[3]`. Dosyalar PyQt sürümünün yazdığıyla aynı biçimdedir.

- **Standart**: `,` ayraç, `.` ondalık (Python, MATLAB ve diğer araçlar için)
- **Excel TR**: `;` ayraç, `,` ondalık (Türkçe Excel'de çift tıklayınca doğru açılır)

## Notlar

- Probe aynı anda tek bir programa bağlanabilir. Loglamadan önce CubeIDE debug oturumunu kapatın.
- **Hedef** alanı yalnızca J-Link için kullanılır: çip adını yazın (ör. `STM32F407VG`). `cortex_m`
  genel bir Cortex-M olarak bağlanır. ST-Link ve CMSIS-DAP bu alanı kullanmaz.
- MCU uyku moduna giriyorsa (WFI/STOP), debug erişimi için firmware'de `HAL_DBGMCU_EnableDBGSleepMode()`
  ve benzerleri açık olmalıdır.
- Ulaşılabilecek örnekleme hızı probe'a ve seçilen değişkenlere bağlıdır. Birbirine yakın değişkenler
  tek USB okumasında alınır. Gerçek hız durum çubuğunda gösterilir. Üst üste 20 okuma hatasında log durur.
- Desteklenen tipler: 8/16/32/64-bit tamsayılar, float, double, bool, enum, pointer, bitfield
  (struct, union ve dizilerin içindekiler dahil). Global, file-static ve fonksiyon içi `static`
  değişkenler (`fonksiyon::değişken` olarak) listelenir. GCC (CubeIDE) ve Keil ARMCC ELF'leri okunur.

## Test

`build_release.ps1` testleri kendisi de çalıştırır. Elle çalıştırmak için (bu klasörde, derlemeden sonra):

```powershell
$env:QT_QPA_PLATFORM = "offscreen"; ctest --test-dir build --output-on-failure
```

- `test_core`: ELF/DWARF okuyucu (PyQt sürümünün çıktısıyla birebir karşılaştırma), okuma planı,
  CSV sayı biçimleri, örnekleyici, grafik geçmişi ve probe hata durumları.
- `test_ui`: pencereyi ekransız açar, değişken seçer, simülasyon probe'u ile log alır, grafik seçimini
  ve imleç okumalarını, yakınlaştırmayı ve fareyle imleç taşımayı dener, temayı değiştirir ve ayarların
  geri yüklendiğini denetler. Ayrıca varsayılan dilin İngilizce olduğunu, her dile geçilebildiğini,
  Türkçe ve Almanca etiketleri, Qt'nin kendi düğmelerini ve seçilen dilin yeniden açılışta geri geldiğini
  denetler. `RTM_SCREENSHOT_LANG=<klasör>` verilirse pencerenin her dildeki görüntüsünü kaydeder.

Testler `tests/fixtures/sample.c` dosyasından derlenmiş iki ELF kullanır (GCC 7 / DWARF 4 ve GCC 14 / DWARF 5).
`*.expected.txt` dosyaları PyQt sürümünün bu ELF'lerden çıkardığı değişken listesidir.
`elfdump` aracı bir ELF'in değişken listesini aynı biçimde yazar (`elfdump dosya.elf`).

## Dosyalar

| Dosya | Görev |
|---|---|
| `src/core/` | **Arayüzsüz çekirdek** (yalnızca QtCore) |
| `core/elf_file.*`, `core/dwarf.*` | ELF bölümleri ve DWARF 2–5 okuyucu |
| `core/symbols.*` | Değişkenleri, tipleri ve adresleri çıkarır, değerleri çözer |
| `core/probe.*` | Probe arayüzü, probe listesi, simülasyon probe'u |
| `core/stlink.*`, `core/cmsis_dap.*`, `core/jlink.*` | Probe sürücüleri |
| `core/win_usb.*` | USB aygıt arama ve WinUSB / HID erişimi |
| `core/sampler.*` | Periyodik okuma, okumaları birleştirme ve CSV'ye yazma |
| `core/history.*` | Grafik için bellekte tutulan örnekler |
| `core/diagnostics.*` | `--diag` tanı raporu |
| `src/ui/` | **Qt Widgets arayüzü** |
| `ui/main_window.*` | Ana pencere, çekirdek ile paneller arasındaki bağlantı |
| `ui/variable_tree.*` | Sol panel: aranabilir değişken ağacı |
| `ui/watch_table.*` | Sağ panel: loglanan değişkenler, anlık değerleri ve grafik seçimi |
| `ui/plot_view.*` | Grafik çizimi, yakınlaştırma, imleçler (QPainter) |
| `ui/plot_panel.*` | Alt panel: grafik, görünüm düğmeleri ve imleç tablosu |
| `ui/log_panel.*` | Alt panel: probe, periyot, log klasörü, başlat/durdur |
| `ui/theme.*` | Beyaz / siyah tema |
| `ui/language.*` | Arayüz dilleri ve çevirilerin yüklenmesi |
| `src/main.cpp` | Giriş noktası |
| `translations/` | Çeviri dosyaları (`rt_monitor_<dil>.ts`) |
| `resources/` | Uygulama ikonu (SVG kaynağı, `.ico`, PNG'ler) ve exe'nin Windows kaynakları (ikon, sürüm bilgisi) |
| `installer/` | Inno Setup kurulum betiği (`rt_monitor.iss`) |
| `tests/` | Testler, `elfdump` ve test ELF'leri |
| `build_release.ps1` | Sürüm paketi üretimi (klasör, zip, kurulum dosyası) |
