#pragma once

// ST-Link V2 / V2-1 / V3 over WinUSB (ST's USB driver), SWD in attach mode.
// Memory is read with the probe's 32-bit memory read command while the core runs.

#include "core/probe.h"
#include "core/win_usb.h"

namespace rtm {

std::vector<ProbeInfo> listStLinkProbes(const std::vector<usb::UsbDevice> &devices, QStringList *warnings);

class StLinkProbe : public WordProbe {
public:
    StLinkProbe(QString serial, int frequencyHz);
    ~StLinkProbe() override;

    void open() override;
    void close() override;
    QString versionText() const { return m_versionText; }

protected:
    void readWords(quint32 address, quint32 byteCount, char *out) override;

private:
    QByteArray command(std::initializer_list<quint8> bytes, int responseSize);
    void transfer(const quint8 *cmd, char *response, int responseSize);
    void checkStatus(quint8 status, const char *what);
    void leaveCurrentMode();
    void readVersion();
    void setFrequency();

    QString m_serial;
    int m_frequencyHz;
    usb::WinUsbDevice m_usb;
    int m_hwVersion = 0;
    int m_jtagVersion = 0;
    QString m_versionText;
    bool m_inDebug = false;
};

} // namespace rtm
