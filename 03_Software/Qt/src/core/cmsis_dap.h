#pragma once

// CMSIS-DAP probes (DAPLink, Keil ULINK, many low-cost probes): v2 over WinUSB bulk
// endpoints, v1 over HID. SWD in attach mode; memory is read through MEM-AP 0.

#include "core/probe.h"
#include "core/win_usb.h"

#include <memory>

namespace rtm {

std::vector<ProbeInfo> listCmsisDapProbes(const std::vector<usb::UsbDevice> &devices);

class CmsisDapProbe : public WordProbe {
public:
    class Transport;

    CmsisDapProbe(QString serial, int frequencyHz);
    ~CmsisDapProbe() override;

    void open() override;
    void close() override;

protected:
    void readWords(quint32 address, quint32 byteCount, char *out) override;

private:
    struct Op {
        quint8 request; // DAP transfer request: APnDP | RnW | A[3:2]
        quint32 value; // for writes
    };
    QByteArray exchange(const QByteArray &request);
    std::vector<quint32> transfer(const std::vector<Op> &ops);
    QByteArray info(quint8 id);
    void clearErrors();

    QString m_serial;
    int m_frequencyHz;
    std::unique_ptr<Transport> m_transport;
    int m_packetSize = 64;
    bool m_connected = false;
};

} // namespace rtm
