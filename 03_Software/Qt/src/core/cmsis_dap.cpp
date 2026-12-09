#include "core/cmsis_dap.h"

#include "core/error.h"

#include <QCoreApplication>
#include <QtEndian>

#include <algorithm>

#include <windows.h>
#include <setupapi.h>
extern "C" {
#include <hidsdi.h>
}

namespace rtm {

namespace {

// DAP commands
constexpr quint8 DAP_INFO = 0x00;
constexpr quint8 DAP_CONNECT = 0x02;
constexpr quint8 DAP_DISCONNECT = 0x03;
constexpr quint8 DAP_TRANSFER_CONFIGURE = 0x04;
constexpr quint8 DAP_TRANSFER = 0x05;
constexpr quint8 DAP_SWJ_CLOCK = 0x11;
constexpr quint8 DAP_SWJ_SEQUENCE = 0x12;
constexpr quint8 DAP_SWD_CONFIGURE = 0x13;

constexpr quint8 INFO_PACKET_SIZE = 0xFF;

// Transfer requests: bit0 APnDP, bit1 RnW, bits 2-3 register address
constexpr quint8 DP_W_ABORT = 0x00;
constexpr quint8 DP_R_IDCODE = 0x02;
constexpr quint8 DP_W_CTRL_STAT = 0x04;
constexpr quint8 DP_R_CTRL_STAT = 0x06;
constexpr quint8 DP_W_SELECT = 0x08;
constexpr quint8 AP_W_CSW = 0x01;
constexpr quint8 AP_W_TAR = 0x05;
constexpr quint8 AP_R_DRW = 0x0F;

constexpr quint32 ABORT_CLEAR_ALL = 0x1E; // STKCMPCLR | STKERRCLR | WDERRCLR | ORUNERRCLR
constexpr quint32 POWER_UP_REQ = 0x50000000; // CSYSPWRUPREQ | CDBGPWRUPREQ
constexpr quint32 POWER_UP_ACK = 0xA0000000; // CSYSPWRUPACK | CDBGPWRUPACK
// 32-bit access, single address increment, debug master, HPROT data/privileged
constexpr quint32 CSW_VALUE = 0x23000052;

bool isCmsisDapName(const QString &s)
{
    return s.contains(QLatin1String("CMSIS-DAP"), Qt::CaseInsensitive);
}

struct HidDap {
    QString path;
    QString serial;
    QString product;
};

std::vector<HidDap> enumerateHidDaps()
{
    std::vector<HidDap> result;
    GUID hidGuid;
    HidD_GetHidGuid(&hidGuid);
    HDEVINFO set = SetupDiGetClassDevsW(&hidGuid, nullptr, nullptr, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (set == INVALID_HANDLE_VALUE)
        return result;
    SP_DEVICE_INTERFACE_DATA ifd{};
    ifd.cbSize = sizeof(ifd);
    for (DWORD i = 0; SetupDiEnumDeviceInterfaces(set, nullptr, &hidGuid, i, &ifd); ++i) {
        DWORD need = 0;
        SetupDiGetDeviceInterfaceDetailW(set, &ifd, nullptr, 0, &need, nullptr);
        if (need == 0)
            continue;
        std::vector<char> buf(need + sizeof(wchar_t), 0);
        auto *detail = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_W *>(buf.data());
        detail->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
        if (!SetupDiGetDeviceInterfaceDetailW(set, &ifd, detail, need, nullptr, nullptr))
            continue;
        // No read/write access needed for the strings; works even while another program uses it.
        HANDLE h = CreateFileW(detail->DevicePath, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0,
                               nullptr);
        if (h == INVALID_HANDLE_VALUE)
            continue;
        wchar_t text[256] = {};
        HidDap dap;
        if (HidD_GetProductString(h, text, sizeof(text) - sizeof(wchar_t)))
            dap.product = QString::fromWCharArray(text);
        if (isCmsisDapName(dap.product)) {
            std::fill(std::begin(text), std::end(text), 0);
            if (HidD_GetSerialNumberString(h, text, sizeof(text) - sizeof(wchar_t)))
                dap.serial = QString::fromWCharArray(text);
            dap.path = QString::fromWCharArray(detail->DevicePath);
            if (dap.serial.isEmpty())
                dap.serial = dap.path;
            result.push_back(dap);
        }
        CloseHandle(h);
    }
    SetupDiDestroyDeviceInfoList(set);
    return result;
}

QString ackText(int ack)
{
    switch (ack) {
    case 2: return QCoreApplication::translate("Probe", "target busy (WAIT)");
    case 4: return QCoreApplication::translate("Probe", "access error (FAULT)");
    case 7: return QCoreApplication::translate("Probe", "no response from the target (NO ACK)");
    default: return QCoreApplication::translate("Probe", "SWD response %1").arg(ack);
    }
}

} // namespace

// ----------------------------------------------------------------------- transports

class CmsisDapProbe::Transport {
public:
    virtual ~Transport() = default;
    virtual void write(const QByteArray &packet) = 0;
    virtual QByteArray read() = 0;
    virtual int maxPacketSize() const = 0;
    virtual void setPacketSize(int size) = 0;
};

namespace {

class WinUsbTransport : public CmsisDapProbe::Transport {
public:
    explicit WinUsbTransport(const QString &path)
    {
        m_dev.open(path);
        m_dev.choosePipes(0); // first IN endpoint: responses (the second one is SWO)
        m_packetSize = m_dev.inPacketSize();
    }
    void write(const QByteArray &packet) override { m_dev.write(packet.constData(), packet.size()); }
    QByteArray read() override
    {
        QByteArray buf(m_packetSize, 0);
        buf.resize(m_dev.read(buf.data(), buf.size()));
        return buf;
    }
    int maxPacketSize() const override { return 1 << 16; }
    void setPacketSize(int size) override { m_packetSize = size; }

private:
    usb::WinUsbDevice m_dev;
    int m_packetSize = 64;
};

class HidTransport : public CmsisDapProbe::Transport {
public:
    explicit HidTransport(const QString &path)
    {
        m_handle = CreateFileW(reinterpret_cast<const wchar_t *>(path.utf16()), GENERIC_READ | GENERIC_WRITE,
                               FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED,
                               nullptr);
        if (m_handle == INVALID_HANDLE_VALUE)
            throw ProbeError(QCoreApplication::translate("Probe", "Could not open the CMSIS-DAP: %1")
                                 .arg(usb::windowsErrorText(GetLastError())));
        PHIDP_PREPARSED_DATA preparsed = nullptr;
        HIDP_CAPS caps{};
        if (HidD_GetPreparsedData(m_handle, &preparsed)) {
            HidP_GetCaps(preparsed, &caps);
            HidD_FreePreparsedData(preparsed);
        }
        m_outLen = caps.OutputReportByteLength ? caps.OutputReportByteLength : 65;
        m_inLen = caps.InputReportByteLength ? caps.InputReportByteLength : 65;
        HidD_FlushQueue(m_handle);
        m_event = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    }
    ~HidTransport() override
    {
        if (m_event)
            CloseHandle(m_event);
        if (m_handle != INVALID_HANDLE_VALUE)
            CloseHandle(m_handle);
    }

    void write(const QByteArray &packet) override
    {
        QByteArray report(m_outLen, 0); // report ID 0, then the packet
        std::copy_n(packet.constData(), std::min<int>(packet.size(), m_outLen - 1), report.data() + 1);
        io(true, report.data(), m_outLen);
    }
    QByteArray read() override
    {
        QByteArray report(m_inLen, 0);
        const int n = io(false, report.data(), m_inLen);
        return n > 1 ? report.mid(1, n - 1) : QByteArray();
    }
    int maxPacketSize() const override { return int(m_outLen) - 1; }
    void setPacketSize(int) override {}

private:
    int io(bool writing, char *data, DWORD size)
    {
        OVERLAPPED ov{};
        ov.hEvent = m_event;
        ResetEvent(m_event);
        DWORD done = 0;
        const BOOL ok = writing ? WriteFile(m_handle, data, size, &done, &ov) : ReadFile(m_handle, data, size, &done, &ov);
        if (!ok) {
            const DWORD code = GetLastError();
            if (code != ERROR_IO_PENDING)
                throw ProbeError((writing ? QCoreApplication::translate("Probe", "CMSIS-DAP (HID) write error: %1")
                                          : QCoreApplication::translate("Probe", "CMSIS-DAP (HID) read error: %1"))
                                     .arg(usb::windowsErrorText(code)));
            if (WaitForSingleObject(m_event, 1000) != WAIT_OBJECT_0) {
                CancelIo(m_handle);
                GetOverlappedResult(m_handle, &ov, &done, TRUE);
                throw ProbeError(QCoreApplication::translate("Probe", "The probe does not respond (USB timeout)."));
            }
            if (!GetOverlappedResult(m_handle, &ov, &done, FALSE))
                throw ProbeError(QCoreApplication::translate("Probe", "The probe was disconnected (USB). %1")
                                     .arg(usb::windowsErrorText(GetLastError())));
        }
        return int(done);
    }

    HANDLE m_handle = INVALID_HANDLE_VALUE;
    HANDLE m_event = nullptr;
    DWORD m_outLen = 65;
    DWORD m_inLen = 65;
};

} // namespace

// --------------------------------------------------------------------------- probes

std::vector<ProbeInfo> listCmsisDapProbes(const std::vector<usb::UsbDevice> &devices)
{
    std::vector<ProbeInfo> result;
    QStringList serials;
    for (const usb::UsbDevice &d : devices) {
        if (d.winusbPath.isEmpty() || !isCmsisDapName(d.description) || serials.contains(d.serial))
            continue;
        serials << d.serial;
        result.push_back({QStringLiteral("cmsisdap:") + d.serial, QStringLiteral("%1 [%2]").arg(d.description, d.serial)});
    }
    for (const HidDap &h : enumerateHidDaps()) {
        if (serials.contains(h.serial))
            continue; // the same probe also offers CMSIS-DAP v2: faster
        serials << h.serial;
        result.push_back({QStringLiteral("cmsisdap:") + h.serial, QStringLiteral("%1 (HID) [%2]").arg(h.product, h.serial)});
    }
    return result;
}

CmsisDapProbe::CmsisDapProbe(QString serial, int frequencyHz)
    : m_serial(std::move(serial)), m_frequencyHz(frequencyHz)
{
}

CmsisDapProbe::~CmsisDapProbe()
{
    close();
}

QByteArray CmsisDapProbe::exchange(const QByteArray &request)
{
    m_transport->write(request);
    const QByteArray response = m_transport->read();
    if (response.isEmpty() || response[0] != request[0])
        throw ProbeError(QCoreApplication::translate("Probe", "Unexpected CMSIS-DAP response (command 0x%1).")
                             .arg(quint8(request[0]), 2, 16, QLatin1Char('0')));
    return response;
}

QByteArray CmsisDapProbe::info(quint8 id)
{
    QByteArray req(2, 0);
    req[0] = char(DAP_INFO);
    req[1] = char(id);
    const QByteArray r = exchange(req);
    const int len = r.size() > 1 ? quint8(r[1]) : 0;
    return r.mid(2, len);
}

std::vector<quint32> CmsisDapProbe::transfer(const std::vector<Op> &ops)
{
    QByteArray req;
    req.append(char(DAP_TRANSFER));
    req.append(char(0)); // DAP index
    req.append(char(ops.size()));
    int reads = 0;
    for (const Op &op : ops) {
        req.append(char(op.request));
        if (op.request & 0x02) {
            ++reads;
        } else {
            char v[4];
            qToLittleEndian<quint32>(op.value, v);
            req.append(v, 4);
        }
    }
    const QByteArray r = exchange(req);
    if (r.size() < 3)
        throw ProbeError(QCoreApplication::translate("Probe", "Incomplete CMSIS-DAP response."));
    const int count = quint8(r[1]);
    const int response = quint8(r[2]);
    const int ack = response & 0x07;
    if (count != int(ops.size()) || ack != 1 || (response & 0x08)) {
        if (ack == 4)
            clearErrors();
        throw ProbeError((response & 0x08)
                             ? QCoreApplication::translate("Probe", "SWD protocol error.")
                             : QCoreApplication::translate("Probe", "SWD access failed: %1.").arg(ackText(ack)));
    }
    if (r.size() < 3 + reads * 4)
        throw ProbeError(QCoreApplication::translate("Probe", "Incomplete CMSIS-DAP response."));
    std::vector<quint32> values(static_cast<size_t>(reads));
    for (int i = 0; i < reads; ++i)
        values[size_t(i)] = qFromLittleEndian<quint32>(r.constData() + 3 + 4 * i);
    return values;
}

void CmsisDapProbe::clearErrors()
{
    try {
        QByteArray req;
        req.append(char(DAP_TRANSFER)).append(char(0)).append(char(1)).append(char(DP_W_ABORT));
        char v[4];
        qToLittleEndian<quint32>(ABORT_CLEAR_ALL, v);
        req.append(v, 4);
        exchange(req);
    } catch (...) {
    }
}

void CmsisDapProbe::open()
{
    QString v2Path;
    for (const usb::UsbDevice &d : usb::enumerateUsbDevices()) {
        if (!d.winusbPath.isEmpty() && isCmsisDapName(d.description) && d.serial == m_serial) {
            v2Path = d.winusbPath;
            break;
        }
    }
    if (!v2Path.isEmpty()) {
        m_transport = std::make_unique<WinUsbTransport>(v2Path);
    } else {
        for (const HidDap &h : enumerateHidDaps()) {
            if (h.serial == m_serial) {
                m_transport = std::make_unique<HidTransport>(h.path);
                break;
            }
        }
    }
    if (!m_transport)
        throw ProbeError(QCoreApplication::translate("Probe", "CMSIS-DAP probe not found (%1). Is it connected?")
                             .arg(m_serial));

    try {
        const QByteArray size = info(INFO_PACKET_SIZE);
        if (size.size() >= 2)
            m_packetSize = qFromLittleEndian<quint16>(size.constData());
        m_packetSize = std::min(std::max(m_packetSize, 64), m_transport->maxPacketSize());
        m_transport->setPacketSize(m_packetSize);

        QByteArray r = exchange(QByteArray::fromRawData("\x02\x01", 2)); // DAP_Connect, SWD
        if (r.size() < 2 || r[1] != 1)
            throw ProbeError(QCoreApplication::translate("Probe", "The CMSIS-DAP could not switch to SWD mode."));
        m_connected = true;

        QByteArray clock(5, 0);
        clock[0] = char(DAP_SWJ_CLOCK);
        qToLittleEndian<quint32>(quint32(m_frequencyHz), clock.data() + 1);
        exchange(clock);
        // idle cycles 0, WAIT retries 100, match retries 0
        exchange(QByteArray::fromRawData("\x04\x00\x64\x00\x00\x00", 6));
        exchange(QByteArray::fromRawData("\x13\x00", 2)); // DAP_SWD_Configure: default
        // Line reset, JTAG-to-SWD switch (0xE79E), line reset, idle cycles.
        static const char swj[] = "\x12\x88"
                                   "\xFF\xFF\xFF\xFF\xFF\xFF\xFF"
                                   "\x9E\xE7"
                                   "\xFF\xFF\xFF\xFF\xFF\xFF\xFF"
                                   "\x00";
        exchange(QByteArray::fromRawData(swj, 19)); // 136 bits

        try {
            transfer({{DP_R_IDCODE, 0}});
        } catch (const ProbeError &e) {
            throw ProbeError(QCoreApplication::translate("Probe", "Could not connect to the target MCU over SWD (%1). "
                                                                  "Check the cable, the target's power supply and "
                                                                  "the SWDIO/SWCLK/GND connections.")
                                 .arg(e.message()));
        }
        transfer({{DP_W_ABORT, ABORT_CLEAR_ALL}, {DP_W_SELECT, 0}, {DP_W_CTRL_STAT, POWER_UP_REQ}});
        bool powered = false;
        for (int i = 0; i < 100 && !powered; ++i) {
            powered = (transfer({{DP_R_CTRL_STAT, 0}})[0] & POWER_UP_ACK) == POWER_UP_ACK;
            if (!powered)
                Sleep(1);
        }
        if (!powered)
            throw ProbeError(QCoreApplication::translate("Probe", "Could not power up the target's debug unit."));
        transfer({{AP_W_CSW, CSW_VALUE}});
    } catch (...) {
        close();
        throw;
    }
}

void CmsisDapProbe::readWords(quint32 address, quint32 byteCount, char *out)
{
    // One DAP_Transfer per packet: write TAR, then read DRW n times (TAR auto-increments).
    const int perPacket = std::max(1, std::min({(m_packetSize - 3) / 4, m_packetSize - 8, 254}));
    const quint32 words = byteCount / 4;
    quint32 done = 0;
    while (done < words) {
        const quint32 n = std::min<quint32>(words - done, quint32(perPacket));
        std::vector<Op> ops;
        ops.reserve(n + 1);
        ops.push_back({AP_W_TAR, address + done * 4});
        for (quint32 i = 0; i < n; ++i)
            ops.push_back({AP_R_DRW, 0});
        const std::vector<quint32> values = transfer(ops);
        for (quint32 i = 0; i < n; ++i)
            qToLittleEndian<quint32>(values[i], out + (done + i) * 4);
        done += n;
    }
}

void CmsisDapProbe::close()
{
    if (m_transport && m_connected) {
        try {
            exchange(QByteArray(1, char(DAP_DISCONNECT)));
        } catch (...) {
        }
    }
    m_connected = false;
    m_transport.reset();
}

} // namespace rtm
