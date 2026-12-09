#pragma once

// Debug probe access: reads target memory while the MCU keeps running.
//
// ST-Link (WinUSB), CMSIS-DAP (v2 WinUSB / v1 HID) and J-Link (SEGGER's JLink_x64.dll)
// attach over SWD without halting or resetting the target. SimProbe serves the initial
// values stored in an ELF file, for trying the app without hardware (start with --sim).

#include <QByteArray>
#include <QString>
#include <QStringList>

#include <memory>
#include <utility>
#include <vector>

namespace rtm {

extern const QString SIM_ID;
// Name of the simulated probe in the probe list, in the current UI language.
QString simProbeDescription();

struct ProbeInfo {
    QString uniqueId; // "stlink:<serial>", "cmsisdap:<serial>", "jlink:<serial>" or SIM_ID
    QString description;
};

class Probe {
public:
    virtual ~Probe() = default;
    // Connects (attach: no halt, no reset). Throws ProbeError.
    virtual void open() = 0;
    // Reads `size` bytes at `address`. Throws ProbeError.
    virtual QByteArray read(quint64 address, quint32 size) = 0;
    virtual void close() = 0;
};

// Base for probes that read target memory through the MEM-AP in 32-bit words.
// Splits reads at 1 KB boundaries (TAR auto-increment limit) and handles unaligned requests.
class WordProbe : public Probe {
public:
    QByteArray read(quint64 address, quint32 size) override;

protected:
    // `address` and `byteCount` are multiples of 4 and do not cross a 1 KB boundary.
    virtual void readWords(quint32 address, quint32 byteCount, char *out) = 0;
};

class SimProbe : public Probe {
public:
    explicit SimProbe(QString elfPath) : m_elfPath(std::move(elfPath)) {}
    void open() override;
    QByteArray read(quint64 address, quint32 size) override;
    void close() override;

private:
    QString m_elfPath;
    std::vector<std::pair<quint64, QByteArray>> m_regions;
};

// Connected probes of every kind. `warnings` receives problems worth showing (missing driver...).
std::vector<ProbeInfo> listProbes(bool includeSim, QStringList *warnings = nullptr);

// target: J-Link device name ("cortex_m" = generic Cortex-M); ignored by ST-Link and CMSIS-DAP.
std::unique_ptr<Probe> createProbe(const QString &uniqueId, const QString &target, int frequencyHz,
                                   const QString &elfPath);

} // namespace rtm
