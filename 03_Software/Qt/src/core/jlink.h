#pragma once

// SEGGER J-Link through SEGGER's own DLL (JLink_x64.dll from the J-Link Software pack),
// loaded at run time. Connects over SWD without halting the core; memory reads run in
// the background while the CPU executes.

#include "core/probe.h"

namespace rtm {

// Path and version of the J-Link DLL, or an explanation why it could not be loaded.
QString jlinkDllStatus();

std::vector<ProbeInfo> listJLinkProbes();

class JLinkProbe : public Probe {
public:
    // device: J-Link device name, e.g. "STM32F407VG"; "cortex_m" or empty = generic Cortex-M.
    JLinkProbe(quint32 serial, QString device, int frequencyHz);
    ~JLinkProbe() override;

    void open() override;
    QByteArray read(quint64 address, quint32 size) override;
    void close() override;

private:
    quint32 m_serial;
    QString m_device;
    int m_frequencyHz;
    bool m_open = false;
};

} // namespace rtm
