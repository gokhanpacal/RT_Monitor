# RT_Monitor

STM32CubeMonitor benzeri, sade bir canlı değişken loglayıcı:
**.elf seç → değişkenleri işaretle → MCU çalışırken değerleri CSV'ye logla.**

MCU durdurulmaz ve resetlenmez: probe "attach" modunda bağlanır ve RAM'i SWD üzerinden arka planda okur.

## Exe

Hazır exe, reponun sürüm klasöründedir: `04_Release\PyQt\RT_Monitor_v<sürüm>\RT_Monitor.exe`.
Python kurulumu gerektirmez. Başka bir bilgisayara **`RT_Monitor_v<sürüm>` klasörünün tamamını**
kopyalayın, çünkü exe yanındaki `_internal` klasörüne ihtiyaç duyar.
Probe sürücüleri (ST-Link USB sürücüsü, J-Link için SEGGER J-Link yazılımı) o bilgisayarda kurulu olmalıdır.

Exe'yi yeniden üretmek için (bu klasörde):

```powershell
.\build_exe.ps1
```

Betik paketleri kurar, testleri çalıştırır ve PyInstaller ile `04_Release\PyQt\RT_Monitor_v<sürüm>`
klasörünü oluşturur (tarif `RT_Monitor.spec` dosyasında). Sürüm numarası `rt_monitor\__init__.py`
içindeki `__version__` değeridir. Yeni sürüm çıkarmadan önce bu değeri artırırsanız eski sürümler
yerinde kalır, artırmazsanız aynı klasörün üzerine yazılır.

Probe görünmüyorsa şu komut bir tanı raporu yazar (sürücüler, libusb, bağlı probe'lar):

```powershell
..\..\04_Release\PyQt\RT_Monitor_v0.1.0\RT_Monitor.exe --diag rapor.txt
```

## Kaynaktan kurulum

Python 3.11 ile:

```powershell
py -3.11 -m pip install -r requirements.txt
```

## Çalıştırma

```powershell
py -3.11 main.py
```

ya da `RT_Monitor.bat` dosyasına çift tıklayın. Donanım olmadan denemek için `--sim` ekleyin.
Bu mod listeye bir simülasyon probe'u ekler; bu probe ELF içindeki başlangıç değerlerini döndürür.

## Kullanım

1. **ELF Aç…** ile firmware'in `.elf` dosyasını seçin (CubeIDE'de genelde `Debug/<proje>.elf`).
   Proje `-g` (debug bilgisi) ile derlenmiş olmalı.
2. Soldaki ağaçta loglamak istediğiniz değişkenleri işaretleyin. Struct, dizi ve bitfield'ları açıp
   alt elemanlarını tek tek seçebilirsiniz. Çift tıklama da işaretler.
3. Alttan probe'u seçin (ST-Link, J-Link veya CMSIS-DAP), periyodu ve log klasörünü ayarlayın.
4. **Logu Başlat**. Sağdaki tabloda anlık değerler görünür. Her başlatmada yeni bir
   `rtlog_YYYYMMDD_HHMMSS.csv` dosyası oluşur.
5. Firmware'i yeniden derlediyseniz **Yeniden Yükle**'ye basın. Seçimleriniz korunur, adresler güncellenir.

Son açılan ELF, seçili değişkenler ve ayarlar bir sonraki açılışta geri yüklenir.

## CSV biçimi

İlk sütun `time_s` (logun başından itibaren geçen saniye). Diğer sütunlar değişken adlarıdır,
örneğin `g_motor.pid.kp` veya `buf[3]`.

- **Standart**: `,` ayraç, `.` ondalık (Python, MATLAB ve diğer araçlar için)
- **Excel TR**: `;` ayraç, `,` ondalık (Türkçe Excel'de çift tıklayınca doğru açılır)

## Notlar

- Probe aynı anda tek bir programa bağlanabilir. Loglamadan önce CubeIDE debug oturumunu kapatın.
- **Hedef** alanında `cortex_m` çoğu STM32 için yeterlidir. Bağlanma sorunu olursa çip adını yazın
  (ör. `stm32f407vg`). Liste için: `py -3.11 -m pyocd list --targets`
- MCU uyku moduna giriyorsa (WFI/STOP), debug erişimi için firmware'de `HAL_DBGMCU_EnableDBGSleepMode()`
  ve benzerleri açık olmalıdır.
- Ulaşılabilecek örnekleme hızı probe'a ve seçilen değişkenlere bağlıdır. Birbirine yakın değişkenler
  tek USB okumasında alınır. Gerçek hız durum çubuğunda gösterilir.
- Desteklenen tipler: 8/16/32/64-bit tamsayılar, float, double, bool, enum, pointer, bitfield
  (struct, union ve dizilerin içindekiler dahil). Global, file-static ve fonksiyon içi `static`
  değişkenler (`fonksiyon::değişken` olarak) listelenir.

## Test

```powershell
py -3.11 -m unittest discover -s tests -v
```

Testler `tests/fixtures/sample.c` dosyasından derlenmiş iki ELF kullanır (GCC 7 / DWARF 4 ve GCC 14 / DWARF 5).
Bu ELF'leri yeniden üretmek için `tests/fixtures/build.ps1` dosyasını çalıştırın.

## Dosyalar

| Dosya | Görev |
|---|---|
| `rt_monitor/core/` | **Qt'siz çekirdek** |
| `core/elf_parser.py` | ELF/DWARF'tan değişkenleri, tipleri ve adresleri çıkarır |
| `core/probe.py` | pyOCD ile hedef belleğini okur (+ simülasyon probe'u) |
| `core/sampler.py` | Periyodik okuma, okumaları birleştirme ve CSV'ye yazma |
| `core/diagnostics.py` | `--diag` tanı raporu |
| `rt_monitor/ui/` | **PySide6 (Qt) arayüzü**, Qt yalnızca bu klasörde kullanılır |
| `ui/main_window.py` | Ana pencere, çekirdek ile paneller arasındaki bağlantı |
| `ui/variable_tree.py` | Sol panel: aranabilir değişken ağacı |
| `ui/watch_table.py` | Sağ panel: loglanan değişkenler ve anlık değerleri |
| `ui/log_panel.py` | Alt panel: probe, periyot, log klasörü, başlat/durdur |
| `main.py` | Giriş noktası |
| `RT_Monitor.spec`, `build_exe.ps1` | Exe üretimi |
