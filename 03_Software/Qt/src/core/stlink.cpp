#include "core/stlink.h"

#include "core/error.h"

#include <QtEndian>

#include <algorithm>
#include <cstring>
#include <iterator>

namespace rtm {

namespace {

constexpr quint16 ST_VID = 0x0483;

struct Model {
    quint16 pid;
    const char *name;
};
const Model kModels[] = {
    {0x3748, "ST-Link V2"},  {0x374B, "ST-Link V2-1"}, {0x3752, "ST-Link V2-1"},
    {0x374E, "STLINK-V3E"},  {0x374F, "STLINK-V3"},    {0x3753, "STLINK-V3"},
    {0x3754, "STLINK-V3"},   {0x3755, "STLINK-V3"},    {0x3757, "STLINK-V3PWR"},
};

const Model *findModel(quint16 pid)
{
    for (const Model &m : kModels)
        if (m.pid == pid)
            return &m;
    return nullptr;
}

// The debug interface of an ST-Link: the device itself, or interface 0 of a composite device.
bool isDebugInterface(const usb::UsbDevice &d)
{
    if (d.vid != ST_VID || !findModel(d.pid))
        return false;
    if (d.interfaceNumber == 0)
        return true;
    return d.interfaceNumber < 0 && d.service.compare(QLatin1String("usbccgp"), Qt::CaseInsensitive) != 0;
}

// Commands (first byte) and sub-commands
constexpr quint8 GET_VERSION = 0xF1;
constexpr quint8 DEBUG_COMMAND = 0xF2;
constexpr quint8 DFU_COMMAND = 0xF3;
constexpr quint8 SWIM_COMMAND = 0xF4;
constexpr quint8 GET_CURRENT_MODE = 0xF5;
constexpr quint8 GET_VERSION_EXT = 0xFB;

constexpr quint8 DFU_EXIT = 0x07;
constexpr quint8 SWIM_EXIT = 0x01;
constexpr quint8 DEBUG_EXIT = 0x21;
constexpr quint8 DEBUG_READMEM_32BIT = 0x07;
constexpr quint8 DEBUG_APIV2_ENTER = 0x30;
constexpr quint8 DEBUG_ENTER_SWD_NO_RESET = 0xA3;
constexpr quint8 DEBUG_APIV2_GETLASTRWSTATUS2 = 0x3E;
constexpr quint8 DEBUG_APIV2_SWD_SET_FREQ = 0x43;
constexpr quint8 DEBUG_APIV2_INIT_AP = 0x4B;
constexpr quint8 DEBUG_APIV3_SET_COM_FREQ = 0x61;
constexpr quint8 DEBUG_APIV3_GET_COM_FREQ = 0x62;

constexpr quint8 MODE_DFU = 0x00;
constexpr quint8 MODE_DEBUG = 0x02;
constexpr quint8 MODE_SWIM = 0x03;

constexpr quint8 STATUS_OK = 0x80;

QString statusText(quint8 status)
{
    switch (status) {
    case 0x81: return QStringLiteral("hata");
    case 0x09: return QStringLiteral("hedef kimliği (IDCODE) okunamadı");
    case 0x10: return QStringLiteral("AP bekleme (WAIT)");
    case 0x11: return QStringLiteral("AP erişim hatası (FAULT)");
    case 0x12: return QStringLiteral("AP hatası");
    case 0x13: return QStringLiteral("AP parite hatası");
    case 0x14: return QStringLiteral("DP bekleme (WAIT)");
    case 0x15: return QStringLiteral("DP erişim hatası (FAULT)");
    case 0x16: return QStringLiteral("DP hatası");
    case 0x17: return QStringLiteral("DP parite hatası");
    case 0x18: return QStringLiteral("AP yazma verisi hatası");
    case 0x19: return QStringLiteral("AP yapışkan hata (sticky error)");
    case 0x1A: return QStringLiteral("AP taşma hatası (sticky overrun)");
    case 0x1D: return QStringLiteral("geçersiz AP");
    default: return QStringLiteral("durum 0x%1").arg(status, 2, 16, QLatin1Char('0'));
    }
}

// SWD clock divisors of ST-Link V2 (kHz -> divisor), fastest first.
const std::pair<int, int> kV2Speeds[] = {
    {4000, 0}, {1800, 1}, {1200, 2}, {950, 3}, {480, 7}, {240, 15},
    {125, 31}, {100, 40}, {50, 79},  {25, 158}, {15, 265}, {5, 798},
};

} // namespace

std::vector<ProbeInfo> listStLinkProbes(const std::vector<usb::UsbDevice> &devices, QStringList *warnings)
{
    std::vector<ProbeInfo> result;
    for (const usb::UsbDevice &d : devices) {
        if (!isDebugInterface(d))
            continue;
        const QString id = QStringLiteral("stlink:") + d.serial;
        if (std::any_of(result.begin(), result.end(), [&](const ProbeInfo &p) { return p.uniqueId == id; }))
            continue;
        QString description = QStringLiteral("%1 [%2]").arg(QLatin1String(findModel(d.pid)->name), d.serial);
        if (d.winusbPath.isEmpty()) {
            description += QStringLiteral("  (sürücü yok)");
            if (warnings)
                *warnings << QStringLiteral("%1 için WinUSB sürücüsü bulunamadı. ST'nin ST-Link USB sürücüsünü "
                                            "(STSW-LINK009) kurun.")
                                 .arg(QLatin1String(findModel(d.pid)->name));
        }
        result.push_back({id, description});
    }
    return result;
}

StLinkProbe::StLinkProbe(QString serial, int frequencyHz) : m_serial(std::move(serial)), m_frequencyHz(frequencyHz) {}

StLinkProbe::~StLinkProbe()
{
    close();
}

void StLinkProbe::transfer(const quint8 *cmd, char *response, int responseSize)
{
    m_usb.write(cmd, 16);
    if (responseSize > 0)
        m_usb.readExact(response, responseSize);
}

QByteArray StLinkProbe::command(std::initializer_list<quint8> bytes, int responseSize)
{
    quint8 cmd[16] = {};
    std::copy(bytes.begin(), bytes.end(), cmd);
    QByteArray response(responseSize, 0);
    transfer(cmd, response.data(), responseSize);
    return response;
}

void StLinkProbe::checkStatus(quint8 status, const char *what)
{
    if (status != STATUS_OK)
        throw ProbeError(QStringLiteral("ST-Link %1 başarısız: %2.").arg(QLatin1String(what), statusText(status)));
}

void StLinkProbe::readVersion()
{
    QByteArray r = command({GET_VERSION}, 6);
    const int ver = (quint8(r[0]) << 8) | quint8(r[1]);
    m_hwVersion = (ver >> 12) & 0x0F;
    m_jtagVersion = (ver >> 6) & 0x3F;
    int msc = ver & 0x3F;
    if (m_hwVersion >= 3) {
        r = command({GET_VERSION_EXT}, 12);
        m_hwVersion = quint8(r[0]);
        m_jtagVersion = quint8(r[2]);
        msc = quint8(r[3]);
    }
    m_versionText = QStringLiteral("V%1J%2M%3").arg(m_hwVersion).arg(m_jtagVersion).arg(msc);
    if (m_jtagVersion == 0)
        throw ProbeError(QStringLiteral("Bu ST-Link yazılımı (%1) SWD desteklemiyor. ST-Link firmware'ini "
                                        "STM32CubeProgrammer ile güncelleyin.").arg(m_versionText));
    if (m_hwVersion < 3 && m_jtagVersion < 24)
        throw ProbeError(QStringLiteral("ST-Link firmware'i çok eski (%1, en az J24 gerekli). "
                                        "STM32CubeProgrammer ile güncelleyin.").arg(m_versionText));
}

void StLinkProbe::leaveCurrentMode()
{
    const QByteArray r = command({GET_CURRENT_MODE}, 2);
    switch (quint8(r[0])) {
    case MODE_DFU: command({DFU_COMMAND, DFU_EXIT}, 0); break;
    case MODE_DEBUG: command({DEBUG_COMMAND, DEBUG_EXIT}, 0); break;
    case MODE_SWIM: command({SWIM_COMMAND, SWIM_EXIT}, 0); break;
    default: break;
    }
}

void StLinkProbe::setFrequency()
{
    const int khz = std::max(m_frequencyHz / 1000, 1);
    if (m_hwVersion >= 3) {
        const QByteArray r = command({DEBUG_COMMAND, DEBUG_APIV3_GET_COM_FREQ, 0 /* SWD */}, 52);
        checkStatus(quint8(r[0]), "hız listesi");
        const int count = std::min<int>(quint8(r[8]), 10);
        quint32 chosen = 0;
        quint32 slowest = 0;
        for (int i = 0; i < count; ++i) {
            const quint32 f = qFromLittleEndian<quint32>(r.constData() + 12 + 4 * i);
            if (f == 0)
                continue;
            if (f <= quint32(khz) && f > chosen)
                chosen = f;
            if (slowest == 0 || f < slowest)
                slowest = f;
        }
        if (chosen == 0)
            chosen = slowest;
        if (chosen == 0)
            return;
        quint8 cmd[16] = {DEBUG_COMMAND, DEBUG_APIV3_SET_COM_FREQ, 0 /* SWD */, 0};
        qToLittleEndian<quint32>(chosen, cmd + 4);
        char response[8] = {};
        transfer(cmd, response, 8);
        checkStatus(quint8(response[0]), "hız ayarı");
    } else if (m_jtagVersion >= 22) {
        int divisor = kV2Speeds[std::size(kV2Speeds) - 1].second;
        for (const auto &[speed, div] : kV2Speeds) {
            if (speed <= khz) {
                divisor = div;
                break;
            }
        }
        const QByteArray r = command({DEBUG_COMMAND, DEBUG_APIV2_SWD_SET_FREQ, quint8(divisor & 0xFF),
                                      quint8(divisor >> 8)},
                                     2);
        checkStatus(quint8(r[0]), "hız ayarı");
    }
}

void StLinkProbe::open()
{
    const usb::UsbDevice *found = nullptr;
    const std::vector<usb::UsbDevice> devices = usb::enumerateUsbDevices();
    for (const usb::UsbDevice &d : devices) {
        if (isDebugInterface(d) && d.serial == m_serial) {
            found = &d;
            break;
        }
    }
    if (!found)
        throw ProbeError(QStringLiteral("ST-Link bulunamadı (%1). Bağlı mı?").arg(m_serial));
    if (found->winusbPath.isEmpty())
        throw ProbeError(QStringLiteral("ST-Link için WinUSB sürücüsü bulunamadı. ST'nin ST-Link USB sürücüsünü "
                                        "(STSW-LINK009) kurun."));

    m_usb.open(found->winusbPath);
    try {
        m_usb.choosePipes(0x81);
        readVersion();
        leaveCurrentMode();
        setFrequency();
        const QByteArray r = command({DEBUG_COMMAND, DEBUG_APIV2_ENTER, DEBUG_ENTER_SWD_NO_RESET}, 2);
        if (quint8(r[0]) != STATUS_OK)
            throw ProbeError(QStringLiteral("Hedef MCU'ya SWD ile bağlanılamadı (%1). Kabloyu, hedefin beslemesini "
                                            "ve SWDIO/SWCLK/GND bağlantılarını kontrol edin.")
                                 .arg(statusText(quint8(r[0]))));
        m_inDebug = true;
        if (m_hwVersion >= 3 || m_jtagVersion >= 28)
            command({DEBUG_COMMAND, DEBUG_APIV2_INIT_AP, 0 /* AP 0 */}, 2); // older firmware may refuse: ignored
    } catch (...) {
        close();
        throw;
    }
}

void StLinkProbe::readWords(quint32 address, quint32 byteCount, char *out)
{
    quint8 cmd[16] = {DEBUG_COMMAND, DEBUG_READMEM_32BIT};
    qToLittleEndian<quint32>(address, cmd + 2);
    qToLittleEndian<quint16>(quint16(byteCount), cmd + 6);
    cmd[8] = 0; // AP 0
    transfer(cmd, out, int(byteCount));

    const QByteArray status = command({DEBUG_COMMAND, DEBUG_APIV2_GETLASTRWSTATUS2}, 12);
    if (quint8(status[0]) != STATUS_OK) {
        const quint32 fault = qFromLittleEndian<quint32>(status.constData() + 4);
        throw ProbeError(QStringLiteral("0x%1 adresi okunamadı: %2.")
                             .arg(QString::number(fault ? fault : address, 16).toUpper().rightJustified(8, QLatin1Char('0')),
                                  statusText(quint8(status[0]))));
    }
}

void StLinkProbe::close()
{
    if (!m_usb.isOpen())
        return;
    if (m_inDebug) {
        try {
            command({DEBUG_COMMAND, DEBUG_EXIT}, 0); // releases SWD, the target keeps running
        } catch (...) {
        }
        m_inDebug = false;
    }
    m_usb.close();
}

} // namespace rtm
