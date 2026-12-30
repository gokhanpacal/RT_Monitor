<div align="center">

[🇬🇧 English](README.md) &nbsp;|&nbsp; **🇹🇷 Türkçe**

<img src="01_Documents/images/banner.tr.svg" alt="RT Monitor: çalışan MCU'nun değişkenlerini canlı izleyin" width="100%">

<br>

![Sürüm](https://img.shields.io/badge/s%C3%BCr%C3%BCm-v0.3.0-8B5CF6?style=for-the-badge)
![Windows](https://img.shields.io/badge/Windows-10%2B-0078D6?style=for-the-badge&logo=windows&logoColor=white)
![Qt](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)
![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
<br>
![Probe](https://img.shields.io/badge/probe-ST--Link%20%C2%B7%20J--Link%20%C2%B7%20CMSIS--DAP-F59E0B?style=for-the-badge)
![Diller](https://img.shields.io/badge/dil-11-0EA5E9?style=for-the-badge)
![Kurulum](https://img.shields.io/badge/kurulum-setup%20ya%20da%20zip-22C55E?style=for-the-badge)

### Breakpoint yok. `printf` yok. Reset yok.

**`.elf` dosyasını aç → değişkenleri işaretle → ▶ Logu Başlat.**<br>
Firmware'iniz tam hızda koşarken RAM'deki değerler SWD üzerinden akar: tabloya, grafiğe ve CSV'ye.

[**⬇️ İndir**](https://github.com/gokhanpacal/RT_Monitor/releases/latest) &nbsp;·&nbsp;
[**🚀 Hızlı başlangıç**](#-30-saniyede-ilk-grafik) &nbsp;·&nbsp;
[**✨ Özellikler**](#-özellikler) &nbsp;·&nbsp;
[**🧠 Nasıl çalışır?**](#-nasıl-çalışır)

</div>

<br>

<p align="center">
  <img src="01_Documents/images/rt_monitor_demo.gif" alt="RT Monitor, NUCLEO-G431KB üzerindeki potansiyometrenin gerilimini canlı çiziyor" width="100%">
  <br>
  <sub>🎥 <b>Gerçek kayıt, simülasyon değil.</b> NUCLEO-G431KB'deki potansiyometre elle çevriliyor, <code>pot_mv</code> STLINK-V3E üzerinden 100 Hz'de okunuyor.
  Eğrideki basamaklar firmware'in değeri 100 ms'de bir güncellemesinden geliyor.</sub>
</p>

---

## 🤔 Neden RT Monitor?

Bir PID'yi ayarlıyorsunuz, bir ADC'nin gürültüsüne bakıyorsunuz ya da bir durum makinesinin nerede takıldığını
arıyorsunuz. Breakpoint koyunca sistem duruyor, `printf` eklemek ise firmware'i değiştirmek ve zamanlamayı
bozmak demek.

**RT Monitor bu işi tek pencerede yapar:** ELF'teki debug bilgisinden değişkenlerinizi bulur, probe'a
*attach* modunda bağlanır ve MCU'ya hiç dokunmadan RAM'i arka planda okur. Firmware'e tek satır eklemeniz gerekmez.

## ✨ Özellikler

<table>
<tr>
<td width="50%" valign="top">

### ⏯ MCU hiç durmaz
Probe *attach* modunda bağlanır: **halt yok, reset yok.** RAM, SWD üzerinden arka planda okunur.
Kesmeler, zamanlayıcılar ve kontrol döngüleriniz olduğu gibi koşmaya devam eder.

</td>
<td width="50%" valign="top">

### 🔍 ELF'i verin, gerisi hazır
Dahili **ELF / DWARF 2–5** okuyucu global, file-static ve fonksiyon içi `static` değişkenleri
adres ve tipleriyle listeler. Struct, union, dizi ve bitfield'lar açılır, alt elemanlar tek tek seçilir.
GCC (CubeIDE) ve Keil ARMCC ELF'leri okunur.

</td>
</tr>
<tr>
<td valign="top">

### 📈 Canlı grafik + iki ölçüm imleci
Aynı anda **8 değişkene kadar** sabit renkli çizim, takip modu, Oto Y, tekerlekle yakınlaştırma.
İki imleçle her değişkenin iki noktadaki değeri, farkı (**Δ**), **Δt** ve **1/Δt (Hz)** anında görünür.

</td>
<td valign="top">

### 💾 Her örnek CSV'de
Her başlatmada yeni bir `rtlog_YYYYMMDD_HHMMSS.csv` dosyası açılır. Python ve MATLAB için **Standart**
(`,` / `.`) ya da Türkçe Excel'de çift tıklayınca doğru açılan **Excel TR** (`;` / `,`) biçimi seçilebilir.

</td>
</tr>
<tr>
<td valign="top">

### 🔌 Üç probe ailesi, ek kurulum yok
**ST-Link** V2 / V2-1 / V3, **CMSIS-DAP** v1 (HID) ve v2 (WinUSB), **J-Link**.
Sürücüler exe'nin içindedir: Python, pyOCD ya da libusb gerekmez.

</td>
<td valign="top">

### 🚄 Akıllı okuma
Bellekte birbirine yakın değişkenler **tek USB okumasında** birleştirilir. Gerçek örnekleme hızı,
örnek başına okuma sayısı ve hata sayısı durum çubuğunda canlı görünür.

</td>
</tr>
<tr>
<td valign="top">

### 🔁 Yeniden derleyin, kaldığınız yerden devam edin
**Yeniden Yükle** yeni ELF'teki adresleri günceller, seçimleriniz korunur. Son ELF, seçili değişkenler,
tema ve ayarlar bir sonraki açılışta geri gelir.

</td>
<td valign="top">

### 🧰 Küçük ama değerli şeyler
🌍 11 arayüz dili &nbsp;·&nbsp; 🌗 Beyaz / siyah tema &nbsp;·&nbsp; 🧪 `--sim` ile donanımsız deneme &nbsp;·&nbsp;
🩺 `--diag` ile tek komutta probe ve sürücü raporu &nbsp;·&nbsp; 🖱️ `.elf` dosyasını exe'nin üzerine sürükleyip bırakma

</td>
</tr>
</table>

## 🚀 30 saniyede ilk grafik

1. **⬇️ İndirin:** [son sürümden](https://github.com/gokhanpacal/RT_Monitor/releases/latest) birini seçin:
   - `RT_Monitor_v0.3.0_setup.exe` RT Monitor'ü Başlat menüsü kısayolları ve kaldırıcısıyla kurar; tüm kullanıcılar için ya da yalnızca sizin için.
   - `RT_Monitor_v0.3.0_win64.zip` kurulumsuz sürümdür: açın ve `RT_Monitor.exe` dosyasını çalıştırın. Exe, yanındaki Qt DLL'lerine ve alt klasörlere ihtiyaç duyar.

   Dosyalar imzalı olmadığı için Windows ilk açılışta SmartScreen uyarısı verebilir: **Ek bilgi → Yine de çalıştır**'a tıklayın.
2. **🔨 Firmware'i `-g` ile derleyin.** CubeIDE'nin Debug yapılandırması zaten böyle derler.
3. **📂 ELF Aç…** ile `Debug/<proje>.elf` dosyasını seçin.
4. **☑️ Değişkenleri işaretleyin.** Arama kutusuna yazın, kutuyu işaretleyin ya da çift tıklayın.
5. **🔌 Probe'u seçin**, periyodu ayarlayın (varsayılan 10 ms, yani yaklaşık 100 Hz).
6. **▶ Logu Başlat.** Hepsi bu kadar. 🎉

> [!NOTE]
> Arayüz ilk açılışta İngilizcedir. Sağ üstteki dil kutusundan **Türkçe**'yi ya da başka bir dili seçin; dil hemen değişir,
> yeniden başlatmak gerekmez. Bu sayfadaki düğme adları Türkçe arayüzdeki adlardır.

> [!TIP]
> Elinizde kart yok mu? `RT_Monitor.exe --sim` listeye bir simülasyon probe'u ekler. Bu probe ELF'teki
> başlangıç değerlerini döndürür, böylece arayüzü donanım olmadan deneyebilirsiniz.

> [!IMPORTANT]
> Probe aynı anda tek bir programa bağlanabilir. Loglamaya başlamadan önce CubeIDE'deki debug oturumunu kapatın.

### Desteklenen probe'lar

| Probe | Bilgisayarda gereken |
|---|---|
| **ST-Link** V2 / V2-1 / V3 | ST-Link USB sürücüsü (STSW-LINK009, CubeIDE ile birlikte de kurulur) |
| **CMSIS-DAP v2** (DAPLink, Pico debugprobe…) | Hiçbir şey, WinUSB kendiliğinden yüklenir |
| **CMSIS-DAP v1** (HID) | Hiçbir şey |
| **J-Link** | SEGGER J-Link yazılımı (`JLink_x64.dll` kullanılır) |

## 📈 Grafik ve imleçler

Sağdaki tablonun **Grafik** sütunu hangi değişkenlerin çizileceğini seçer, log sürerken de değiştirilebilir.
Grafik, CSV'ye yazılan örneklerin tamamını CSV ile aynı zaman ekseninde gösterir.

| Fare | Ne yapar |
|---|---|
| **Sol tık** / sürükle | 🟡 İmleç 1'i koyar ya da taşır |
| **Sağ tık** / sürükle | 🟢 İmleç 2'yi koyar ya da taşır |
| **Tekerlek** | ⏱ Zamanı farenin olduğu yerde yakınlaştırır |
| **Ctrl + Tekerlek** | ↕ Y eksenini yakınlaştırır |
| **Orta tuş** ya da **Ctrl + sol tuş** ile sürükleme | ✋ Grafiği kaydırır |
| Grafiğin üzerinde gezinme | 🔎 En yakın örneğin zamanını ve değerlerini gösterir |

İmleçler en yakın örneğe oturur. İmleç tablosu enum'ları adıyla, pointer'ları onaltılık gösterir; altında
**Δt** ve **1/Δt** yazar. **Pencere** (1 s … 5 dk ya da Tümü), **Takip** ve **Oto Y** ile görünümü ayarlarsınız.
Grafik bellekte yaklaşık 10 milyon değer tutar. Daha uzun loglarda en eski örnekler grafikten düşer, **CSV ise her zaman eksiksizdir.**

## 🧪 Demo: NUCLEO-G431KB + potansiyometre

GIF'teki kurulum depoda hazır duruyor: [`03_Software/stm32_workspace/ADC_G431KBT6`](03_Software/stm32_workspace/ADC_G431KBT6).

- **Kart:** NUCLEO-G431KB (STM32G431KB, dahili STLINK-V3E)
- **Bağlantı:** Potansiyometrenin uçları 3V3 ve GND'ye, orta ucu **PA0**'a (ADC1_IN1)
- **Firmware:** 100 ms'de bir 8 örneğin ortalamasını alır, sonucu üç global değişkene yazar,
  aynı değerleri 115200 baud ile VCP'ye basar ve yeşil LED'i yakıp söndürür.

```c
volatile uint16_t pot_raw     = 0;  /* Ham ADC değeri, 0..4095 */
volatile uint32_t pot_mv      = 0;  /* Pot gerilimi, mV (0..3300) */
volatile uint8_t  pot_percent = 0;  /* Pot konumu, % (0..100) */
```

Projeyi STM32CubeIDE ile derleyip karta yükleyin, `Debug/ADC_G431KBT6.elf` dosyasını RT Monitor'de açın,
üç değişkeni işaretleyin ve potu çevirin.

> [!NOTE]
> Değişkenin global ya da `static` olması yeterli, firmware'e loglama kodu eklemeniz gerekmez.
> `volatile`, optimizasyon açıkken değerin RAM'de güncel kalmasını garanti eder.

## 🧠 Nasıl çalışır?

```mermaid
flowchart TD
    ELF["📦 firmware.elf<br/>DWARF debug bilgisi"] --> PARSER["🔍 ELF / DWARF okuyucu"]
    PARSER --> TREE["🌳 Değişken ağacı<br/>ad · tip · adres"]
    TREE -->|"seçilenler"| SAMPLER["⏱ Örnekleyici<br/>yakın adresleri birleştirir"]
    SAMPLER <-->|"bellek okuma"| PROBE["🔌 ST-Link · J-Link · CMSIS-DAP"]
    PROBE <-->|"SWD · attach, halt yok"| MCU["⚙️ Cortex-M RAM"]
    SAMPLER --> CSV["💾 rtlog_*.csv"]
    SAMPLER --> UI["📈 Tablo · grafik · imleçler"]
```

1. **ELF / DWARF okuyucu** her değişkenin adını, tipini, adresini ve boyutunu çıkarır.
2. Siz değişkenleri işaretlediğinizde **örnekleyici** bir okuma planı kurar: bellekte yan yana duran değişkenler tek okumada alınır.
3. Her periyotta plan **probe sürücüsü** üzerinden SWD ile yürütülür. Çekirdek durdurulmaz.
4. Ham baytlar tiplerine göre çözülür (tamsayı, float, enum, bitfield…) ve aynı anda **CSV'ye**, **tabloya** ve **grafiğe** gider.

### CSV çıktısı

```csv
time_s,pot_raw,pot_mv,pot_percent
0.000000,2482,2000,61
0.010879,2482,2000,61
0.020862,2605,2099,64
0.030914,2731,2200,67
```

İlk sütun logun başından itibaren geçen süredir (saniye). Diğer sütunların adı değişkenin tam yoludur:
`g_motor.pid.kp`, `buf[3]`, `fonksiyon::sayac` gibi.

<details>
<summary><b>📋 Desteklenen tipler</b></summary>

<br>

8 / 16 / 32 / 64 bit tamsayılar, `float`, `double`, `bool`, `enum`, pointer ve bitfield.
Bunlar struct, union ve dizilerin içinde de olabilir. Global, file-static ve fonksiyon içi `static`
değişkenler (`fonksiyon::değişken` olarak) listelenir.

</details>

<details>
<summary><b>🩺 Sorun giderme</b></summary>

<br>

- **Probe listede yok:** Tanı raporu alın. Rapor USB aygıtlarını, sürücüleri, J-Link DLL'ini ve bağlı probe'ları listeler.
  ```powershell
  .\RT_Monitor.exe --diag rapor.txt
  ```
- **Probe listede var ama bağlanamıyor:** CubeIDE'nin debug oturumu ya da STM32CubeProgrammer gibi probe'u tutan programları kapatın.
- **MCU uykuya girince okuma kesiliyor (WFI / STOP):** Firmware'de `HAL_DBGMCU_EnableDBGSleepMode()` ve benzerlerini açın.
- **J-Link bağlanmıyor:** **Hedef** alanına çip adını yazın (ör. `STM32F407VG`). Bu alan yalnızca J-Link için kullanılır.
- **Log kendiliğinden durdu:** Üst üste 20 okuma hatası olursa log durur. Kabloyu ve kartın beslemesini kontrol edin.
- **Hız beklenenden düşük:** Ulaşılabilen hız probe'a ve seçilen değişkenlerin bellekteki dağılımına bağlıdır. Gerçek hız durum çubuğundadır.

</details>

## 📁 Depo yapısı

```text
RT_Monitor/
├── 01_Documents/
│   └── images/                README görselleri
├── 03_Software/
│   ├── Qt/                    ⭐ C++ / Qt 6 sürümü (önerilen)
│   ├── PyQt/                  Python / PySide6 + pyOCD sürümü
│   └── stm32_workspace/
│       └── ADC_G431KBT6/      Demo firmware (NUCLEO-G431KB + pot)
└── 04_Release/
    ├── Qt/RT_Monitor_v0.3.0/  ⬅️ Hazır exe, buradan başlayın
    └── PyQt/RT_Monitor_v0.1.0/
```

### İki sürüm, aynı CSV

| | **Qt / C++** ⭐ | PyQt / Python |
|---|:---:|:---:|
| Son sürüm | **v0.3.0** | v0.1.0 |
| Canlı grafik ve imleçler | ✅ | ➖ |
| Probe erişimi | Dahili sürücüler (WinUSB, HID, J-Link DLL) | pyOCD |
| Sürüm klasörü boyutu | **≈ 28 MB** | ≈ 111 MB |
| CSV biçimi | aynı | aynı |
| Ayrıntılar | [03_Software/Qt](03_Software/Qt/README.md) | [03_Software/PyQt](03_Software/PyQt/README.md) |

## 🔧 Kaynaktan derleme

Gerekenler: Qt 6.2 MinGW 64-bit, CMake ve Ninja (hepsi Qt kurulumuyla gelir).

```powershell
cd 03_Software\Qt
.\build_release.ps1
```

Betik Release derlemesi yapar, testleri (`test_core`, `test_ui`) çalıştırır, `windeployqt` ile Qt DLL'lerini
toplar ve `04_Release\Qt\RT_Monitor_v<sürüm>` klasörünü üretir. Yanına GitHub Release için
`RT_Monitor_v<sürüm>_win64.zip` dosyasını ve [Inno Setup 6](https://jrsoftware.org/isinfo.php) kuruluysa
`RT_Monitor_v<sürüm>_setup.exe` kurulum dosyasını koyar. Yollar, parametreler ve testler için
[03_Software/Qt/README.md](03_Software/Qt/README.md) dosyasına bakın.

## 📜 Sürümler

Kurulum dosyaları ve çalışmaya hazır zip'ler [Releases sayfasında](https://github.com/gokhanpacal/RT_Monitor/releases/latest).

| Sürüm | Öne çıkanlar |
|---|---|
| **Qt v0.3.0** | 🌍 11 arayüz dili, anında değişir · 📦 Windows kurulum dosyası · 🎨 uygulama ikonu ve sürüm bilgisi |
| **Qt v0.2.0** | 📈 Canlı grafik (8 değişkene kadar), takip / Oto Y / zoom, iki ölçüm imleci (Δ, Δt, 1/Δt), fareyle en yakın örneği okuma |
| **Qt v0.1.0** | ⚙️ C++ / Qt 6'ya geçiş: dahili ELF / DWARF okuyucu, ST-Link, CMSIS-DAP ve J-Link sürücüleri |
| **PyQt v0.1.0** | 🐣 İlk sürüm: PySide6 arayüzü, pyOCD ile probe erişimi, CSV loglama |

## ⚖️ Lisans

RT Monitor [MIT lisansı](LICENSE) altındadır. Üçüncü taraf parçalar kendi lisanslarına tabidir: sürüm paketlerindeki
Qt ve diğer kütüphaneler ile demo firmware'deki ST HAL ve CMSIS dosyaları.

<div align="center">

<br>

**🔬 Firmware'inizin içine bakın, onu durdurmadan.**

<sub>Gömülü geliştiriciler için, gömülü geliştiricilerin elinden.</sub>

</div>
