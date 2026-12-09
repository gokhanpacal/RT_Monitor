#include "core/win_usb.h"

#include "core/error.h"

#include <QCoreApplication>
#include <QStringList>
#include <QUuid>

#include <windows.h>
#include <setupapi.h>
#include <cfgmgr32.h>
#include <devpropdef.h>
#include <winusb.h>

#ifndef ERROR_NO_SUCH_DEVICE
#define ERROR_NO_SUCH_DEVICE 433L
#endif

namespace rtm {
namespace usb {

namespace {

// DEVPKEY_Device_BusReportedDeviceDesc: the interface or product string the device reports.
const DEVPROPKEY kBusReportedDeviceDesc = {
    {0x540b947e, 0x8b40, 0x45bc, {0xa8, 0xa2, 0x6a, 0x0b, 0x89, 0x4c, 0xbd, 0xa2}}, 4};

// GUID_DEVINTERFACE_USB_DEVICE
const GUID kUsbDeviceInterface = {0xA5DCBF10, 0x6530, 0x11D2, {0x90, 0x1F, 0x00, 0xC0, 0x4F, 0xB9, 0x51, 0xED}};

QString registryProperty(HDEVINFO set, SP_DEVINFO_DATA *info, DWORD property)
{
    wchar_t buf[512];
    DWORD type = 0;
    if (!SetupDiGetDeviceRegistryPropertyW(set, info, property, &type, reinterpret_cast<BYTE *>(buf),
                                           sizeof(buf) - sizeof(wchar_t), nullptr))
        return QString();
    if (type != REG_SZ && type != REG_MULTI_SZ)
        return QString();
    buf[sizeof(buf) / sizeof(wchar_t) - 1] = 0;
    return QString::fromWCharArray(buf);
}

QString busReportedDescription(HDEVINFO set, SP_DEVINFO_DATA *info)
{
    wchar_t buf[512];
    DEVPROPTYPE type = 0;
    if (!SetupDiGetDevicePropertyW(set, info, &kBusReportedDeviceDesc, &type, reinterpret_cast<BYTE *>(buf),
                                   sizeof(buf) - sizeof(wchar_t), nullptr, 0)
        || type != DEVPROP_TYPE_STRING)
        return QString();
    buf[sizeof(buf) / sizeof(wchar_t) - 1] = 0;
    return QString::fromWCharArray(buf);
}

// Device interface GUIDs WinUSB registered for the device ("Device Parameters" key).
QStringList interfaceGuids(HDEVINFO set, SP_DEVINFO_DATA *info)
{
    QStringList result;
    HKEY key = SetupDiOpenDevRegKey(set, info, DICS_FLAG_GLOBAL, 0, DIREG_DEV, KEY_READ);
    if (key == INVALID_HANDLE_VALUE || key == nullptr)
        return result;
    for (const wchar_t *name : {L"DeviceInterfaceGUIDs", L"DeviceInterfaceGUID"}) {
        DWORD type = 0;
        DWORD size = 0;
        if (RegQueryValueExW(key, name, nullptr, &type, nullptr, &size) != ERROR_SUCCESS || size == 0)
            continue;
        std::vector<wchar_t> buf(size / sizeof(wchar_t) + 2, 0);
        if (RegQueryValueExW(key, name, nullptr, &type, reinterpret_cast<BYTE *>(buf.data()), &size) != ERROR_SUCCESS)
            continue;
        // REG_SZ or REG_MULTI_SZ: strings separated by NULs
        const wchar_t *p = buf.data();
        while (*p) {
            const QString s = QString::fromWCharArray(p);
            result << s;
            p += s.size() + 1;
        }
    }
    RegCloseKey(key);
    return result;
}

QString interfacePath(const GUID &guid, const wchar_t *instanceId)
{
    HDEVINFO set = SetupDiGetClassDevsW(&guid, instanceId, nullptr, DIGCF_DEVICEINTERFACE | DIGCF_PRESENT);
    if (set == INVALID_HANDLE_VALUE)
        return QString();
    QString path;
    SP_DEVICE_INTERFACE_DATA ifd{};
    ifd.cbSize = sizeof(ifd);
    if (SetupDiEnumDeviceInterfaces(set, nullptr, &guid, 0, &ifd)) {
        DWORD need = 0;
        SetupDiGetDeviceInterfaceDetailW(set, &ifd, nullptr, 0, &need, nullptr);
        if (need > 0) {
            std::vector<char> buf(need + sizeof(wchar_t), 0);
            auto *detail = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_W *>(buf.data());
            detail->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
            if (SetupDiGetDeviceInterfaceDetailW(set, &ifd, detail, need, nullptr, nullptr))
                path = QString::fromWCharArray(detail->DevicePath);
        }
    }
    SetupDiDestroyDeviceInfoList(set);
    return path;
}

int hexField(const QString &upperId, const char *tag, int digits)
{
    const int at = upperId.indexOf(QLatin1String(tag));
    if (at < 0)
        return -1;
    bool ok = false;
    const int v = upperId.mid(at + int(qstrlen(tag)), digits).toInt(&ok, 16);
    return ok ? v : -1;
}

} // namespace

QString windowsErrorText(unsigned long code)
{
    wchar_t *buf = nullptr;
    const DWORD n = FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM
                                       | FORMAT_MESSAGE_IGNORE_INSERTS,
                                   nullptr, code, 0, reinterpret_cast<wchar_t *>(&buf), 0, nullptr);
    QString text = n && buf ? QString::fromWCharArray(buf, int(n)).trimmed() : QString();
    if (buf)
        LocalFree(buf);
    return QCoreApplication::translate("Probe", "%1 (code %2)")
        .arg(text.isEmpty() ? QCoreApplication::translate("Probe", "Windows error") : text)
        .arg(code);
}

std::vector<UsbDevice> enumerateUsbDevices()
{
    std::vector<UsbDevice> out;
    HDEVINFO set = SetupDiGetClassDevsW(nullptr, L"USB", nullptr, DIGCF_ALLCLASSES | DIGCF_PRESENT);
    if (set == INVALID_HANDLE_VALUE)
        return out;
    SP_DEVINFO_DATA info{};
    info.cbSize = sizeof(info);
    for (DWORD i = 0; SetupDiEnumDeviceInfo(set, i, &info); ++i) {
        wchar_t idBuf[MAX_DEVICE_ID_LEN + 1] = {};
        if (!SetupDiGetDeviceInstanceIdW(set, &info, idBuf, MAX_DEVICE_ID_LEN, nullptr))
            continue;
        UsbDevice dev;
        dev.instanceId = QString::fromWCharArray(idBuf);
        const QString upper = dev.instanceId.toUpper();
        const int vid = hexField(upper, "VID_", 4);
        const int pid = hexField(upper, "PID_", 4);
        if (vid < 0 || pid < 0)
            continue; // root hubs and the like
        dev.vid = quint16(vid);
        dev.pid = quint16(pid);
        dev.interfaceNumber = hexField(upper, "&MI_", 2);
        dev.service = registryProperty(set, &info, SPDRP_SERVICE);
        dev.description = busReportedDescription(set, &info);
        if (dev.description.isEmpty())
            dev.description = registryProperty(set, &info, SPDRP_FRIENDLYNAME);
        if (dev.description.isEmpty())
            dev.description = registryProperty(set, &info, SPDRP_DEVICEDESC);

        QString serialSource = dev.instanceId;
        if (dev.interfaceNumber >= 0) {
            DEVINST parent = 0;
            wchar_t parentId[MAX_DEVICE_ID_LEN + 1] = {};
            if (CM_Get_Parent(&parent, info.DevInst, 0) == CR_SUCCESS
                && CM_Get_Device_IDW(parent, parentId, MAX_DEVICE_ID_LEN, 0) == CR_SUCCESS)
                serialSource = QString::fromWCharArray(parentId);
        }
        dev.serial = serialSource.section(QLatin1Char('\\'), -1);

        for (const QString &g : interfaceGuids(set, &info)) {
            const QUuid uuid(g);
            if (uuid.isNull())
                continue;
            dev.winusbPath = interfacePath(static_cast<GUID>(uuid), idBuf);
            if (!dev.winusbPath.isEmpty())
                break;
        }
        if (dev.winusbPath.isEmpty() && dev.interfaceNumber < 0
            && dev.service.compare(QLatin1String("WinUSB"), Qt::CaseInsensitive) == 0)
            dev.winusbPath = interfacePath(kUsbDeviceInterface, idBuf);
        out.push_back(dev);
    }
    SetupDiDestroyDeviceInfoList(set);
    return out;
}

// ------------------------------------------------------------------------ WinUsbDevice

void WinUsbDevice::fail(const char *what, unsigned long code) const
{
    if (code == ERROR_SEM_TIMEOUT)
        throw ProbeError(QCoreApplication::translate("Probe", "The probe does not respond (USB timeout)."));
    if (code == ERROR_DEVICE_NOT_CONNECTED || code == ERROR_BAD_COMMAND || code == ERROR_GEN_FAILURE
        || code == ERROR_FILE_NOT_FOUND || code == ERROR_NO_SUCH_DEVICE)
        throw ProbeError(QCoreApplication::translate("Probe", "The probe was disconnected (USB). %1").arg(windowsErrorText(code)));
    throw ProbeError(QCoreApplication::translate("Probe", what).arg(windowsErrorText(code)));
}

void WinUsbDevice::open(const QString &path, unsigned long timeoutMs)
{
    close();
    HANDLE file = CreateFileW(reinterpret_cast<const wchar_t *>(path.utf16()), GENERIC_READ | GENERIC_WRITE,
                              FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
                              FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        const DWORD code = GetLastError();
        if (code == ERROR_ACCESS_DENIED || code == ERROR_SHARING_VIOLATION)
            throw ProbeError(QCoreApplication::translate("Probe", "The probe is in use by another program. Close the "
                                                                  "CubeIDE debug session or other programs that use "
                                                                  "the probe."));
        throw ProbeError(QCoreApplication::translate("Probe", "Could not open the probe: %1").arg(windowsErrorText(code)));
    }
    WINUSB_INTERFACE_HANDLE usb = nullptr;
    if (!WinUsb_Initialize(file, &usb)) {
        const DWORD code = GetLastError();
        CloseHandle(file);
        throw ProbeError(QCoreApplication::translate("Probe", "Could not start WinUSB: %1").arg(windowsErrorText(code)));
    }
    m_file = file;
    m_usb = usb;

    m_pipes.clear();
    USB_INTERFACE_DESCRIPTOR ifd{};
    if (WinUsb_QueryInterfaceSettings(usb, 0, &ifd)) {
        for (UCHAR i = 0; i < ifd.bNumEndpoints; ++i) {
            WINUSB_PIPE_INFORMATION pipe{};
            if (!WinUsb_QueryPipe(usb, 0, i, &pipe))
                continue;
            m_pipes.push_back({pipe.PipeId, int(pipe.PipeType), int(pipe.MaximumPacketSize)});
            ULONG timeout = timeoutMs;
            WinUsb_SetPipePolicy(usb, pipe.PipeId, PIPE_TRANSFER_TIMEOUT, sizeof(timeout), &timeout);
        }
    }
    choosePipes();
}

void WinUsbDevice::choosePipes(quint8 preferredIn)
{
    m_out = 0;
    m_in = 0;
    for (const Pipe &p : m_pipes) {
        if (p.type != UsbdPipeTypeBulk)
            continue;
        if (!(p.id & 0x80) && m_out == 0)
            m_out = p.id;
        if ((p.id & 0x80) && (m_in == 0 || p.id == preferredIn)) {
            m_in = p.id;
            m_inPacketSize = p.maxPacket > 0 ? p.maxPacket : 64;
        }
    }
    if (m_out == 0 || m_in == 0) {
        close();
        throw ProbeError(QCoreApplication::translate("Probe", "The probe's USB endpoints were not found."));
    }
}

void WinUsbDevice::close()
{
    if (m_usb) {
        WinUsb_Free(m_usb);
        m_usb = nullptr;
    }
    if (m_file) {
        CloseHandle(m_file);
        m_file = nullptr;
    }
}

void WinUsbDevice::write(const void *data, int size)
{
    if (!m_usb)
        throw ProbeError(QCoreApplication::translate("Probe", "The probe is not open."));
    ULONG done = 0;
    if (!WinUsb_WritePipe(m_usb, m_out, static_cast<PUCHAR>(const_cast<void *>(data)), ULONG(size), &done, nullptr))
        fail(QT_TRANSLATE_NOOP("Probe", "USB write error: %1"), GetLastError());
    if (int(done) != size)
        throw ProbeError(QCoreApplication::translate("Probe", "Incomplete USB write (%1/%2 bytes).").arg(done).arg(size));
}

int WinUsbDevice::read(void *data, int size)
{
    if (!m_usb)
        throw ProbeError(QCoreApplication::translate("Probe", "The probe is not open."));
    ULONG done = 0;
    if (!WinUsb_ReadPipe(m_usb, m_in, static_cast<PUCHAR>(data), ULONG(size), &done, nullptr))
        fail(QT_TRANSLATE_NOOP("Probe", "USB read error: %1"), GetLastError());
    return int(done);
}

void WinUsbDevice::readExact(void *data, int size)
{
    auto *p = static_cast<char *>(data);
    int got = 0;
    while (got < size) {
        const int n = read(p + got, size - got);
        if (n <= 0)
            throw ProbeError(QCoreApplication::translate("Probe", "Incomplete response from the probe (%1/%2 bytes).")
                                 .arg(got)
                                 .arg(size));
        got += n;
    }
}

} // namespace usb
} // namespace rtm
