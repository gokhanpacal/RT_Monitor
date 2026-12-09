#include "core/probe.h"

#include "core/cmsis_dap.h"
#include "core/elf_file.h"
#include "core/error.h"
#include "core/jlink.h"
#include "core/stlink.h"
#include "core/win_usb.h"

#include <QCoreApplication>

#include <algorithm>

namespace rtm {

const QString SIM_ID = QStringLiteral("__sim__");

QString simProbeDescription()
{
    return QCoreApplication::translate("Probe", "Simulation (ELF initial values)");
}

// ------------------------------------------------------------------------- WordProbe

QByteArray WordProbe::read(quint64 address, quint32 size)
{
    if (size == 0)
        return QByteArray();
    const quint64 end = address + size;
    if (end > 0x100000000ull)
        throw ProbeError(QCoreApplication::translate("Probe", "The address is outside 32 bits."));
    const quint32 start = quint32(address & ~quint64(3));
    const quint32 alignedEnd = quint32((end + 3) & ~quint64(3));
    QByteArray words(int(alignedEnd - start), 0);
    quint32 pos = start;
    while (pos < alignedEnd) {
        const quint32 pageEnd = (pos & ~quint32(0x3FF)) + 0x400; // TAR auto-increment limit
        const quint32 chunkEnd = std::min(alignedEnd, pageEnd);
        readWords(pos, chunkEnd - pos, words.data() + (pos - start));
        pos = chunkEnd;
    }
    return words.mid(int(address - start), int(size));
}

// -------------------------------------------------------------------------- SimProbe

void SimProbe::open()
{
    ElfFile elf;
    try {
        elf.load(m_elfPath);
    } catch (const ElfError &e) {
        throw ProbeError(e.message());
    }
    m_regions.clear();
    for (const ElfSection &s : elf.sections()) {
        if (!s.isAlloc() || s.size == 0)
            continue;
        // .data and other loaded sections give their initial values, .bss reads as zeros
        QByteArray data = s.isNoBits() ? QByteArray(int(s.size), 0) : elf.sectionData(s);
        m_regions.emplace_back(s.addr, data);
    }
}

QByteArray SimProbe::read(quint64 address, quint32 size)
{
    for (const auto &[start, data] : m_regions) {
        if (start <= address && address + size <= start + quint64(data.size()))
            return data.mid(int(address - start), int(size));
    }
    throw ProbeError(QCoreApplication::translate("Probe", "Address 0x%1 is not in the ELF")
                         .arg(QString::number(address, 16).toUpper().rightJustified(8, QLatin1Char('0'))));
}

void SimProbe::close()
{
    m_regions.clear();
}

// ------------------------------------------------------------------------- factories

std::vector<ProbeInfo> listProbes(bool includeSim, QStringList *warnings)
{
    std::vector<ProbeInfo> probes;
    try {
        const std::vector<usb::UsbDevice> devices = usb::enumerateUsbDevices();
        for (auto &p : listStLinkProbes(devices, warnings))
            probes.push_back(p);
        for (auto &p : listCmsisDapProbes(devices))
            probes.push_back(p);
    } catch (const std::exception &e) {
        if (warnings)
            *warnings << QCoreApplication::translate("Probe", "Could not list the USB probes: %1").arg(errorText(e));
    }
    try {
        for (auto &p : listJLinkProbes())
            probes.push_back(p);
    } catch (const std::exception &e) {
        if (warnings)
            *warnings << QCoreApplication::translate("Probe", "Could not list the J-Links: %1").arg(errorText(e));
    }
    if (includeSim)
        probes.push_back({SIM_ID, simProbeDescription()});
    return probes;
}

std::unique_ptr<Probe> createProbe(const QString &uniqueId, const QString &target, int frequencyHz,
                                   const QString &elfPath)
{
    if (uniqueId == SIM_ID)
        return std::make_unique<SimProbe>(elfPath);
    const QString kind = uniqueId.section(QLatin1Char(':'), 0, 0);
    const QString serial = uniqueId.section(QLatin1Char(':'), 1);
    if (kind == QLatin1String("stlink"))
        return std::make_unique<StLinkProbe>(serial, frequencyHz);
    if (kind == QLatin1String("cmsisdap"))
        return std::make_unique<CmsisDapProbe>(serial, frequencyHz);
    if (kind == QLatin1String("jlink"))
        return std::make_unique<JLinkProbe>(serial.toUInt(), target, frequencyHz);
    throw ProbeError(QCoreApplication::translate("Probe", "Unknown probe: %1").arg(uniqueId));
}

} // namespace rtm
