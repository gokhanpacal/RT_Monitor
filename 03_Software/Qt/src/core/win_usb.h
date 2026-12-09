#pragma once

// Windows USB plumbing shared by the probe drivers: SetupAPI device enumeration and
// bulk transfers through WinUSB (the driver ST-Link and CMSIS-DAP v2 probes use).

#include <QString>

#include <vector>

namespace rtm {
namespace usb {

struct UsbDevice {
    QString instanceId; // e.g. USB\VID_0483&PID_374B&MI_00\6&2E9C8F64&0&0000
    QString serial; // last part of the (parent) instance ID: the USB serial number
    quint16 vid = 0;
    quint16 pid = 0;
    int interfaceNumber = -1; // MI_xx of a composite device's interface, -1 for the device itself
    QString description; // interface/product string reported by the device
    QString service; // driver service, e.g. WinUSB
    QString winusbPath; // device interface path for WinUSB, empty if the device has none
};

// Every present USB device node (devices and composite-device interfaces).
std::vector<UsbDevice> enumerateUsbDevices();

// Text of a Windows error code (in the language of the system).
QString windowsErrorText(unsigned long code);

// One WinUSB interface opened for bulk transfers. Methods throw ProbeError.
class WinUsbDevice {
public:
    WinUsbDevice() = default;
    WinUsbDevice(const WinUsbDevice &) = delete;
    WinUsbDevice &operator=(const WinUsbDevice &) = delete;
    ~WinUsbDevice() { close(); }

    void open(const QString &path, unsigned long timeoutMs = 1000);
    void close();
    bool isOpen() const { return m_usb != nullptr; }

    // Picks the bulk pipes: the first OUT pipe, and `preferredIn` if it exists, else the first IN pipe.
    void choosePipes(quint8 preferredIn = 0);
    int inPacketSize() const { return m_inPacketSize; }

    void write(const void *data, int size);
    // Returns the number of bytes received (a short packet ends the transfer).
    int read(void *data, int size);
    // Reads exactly `size` bytes.
    void readExact(void *data, int size);

private:
    struct Pipe {
        quint8 id;
        int type;
        int maxPacket;
    };
    [[noreturn]] void fail(const char *what, unsigned long code) const;

    void *m_file = nullptr; // HANDLE
    void *m_usb = nullptr; // WINUSB_INTERFACE_HANDLE
    std::vector<Pipe> m_pipes;
    quint8 m_out = 0;
    quint8 m_in = 0;
    int m_inPacketSize = 64;
};

} // namespace usb
} // namespace rtm
