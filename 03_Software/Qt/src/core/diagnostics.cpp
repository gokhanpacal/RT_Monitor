#include "core/diagnostics.h"

#include "core/error.h"
#include "core/jlink.h"
#include "core/probe.h"
#include "core/symbols.h"
#include "core/win_usb.h"

#include <QStringList>
#include <QSysInfo>

namespace rtm {

namespace {

// Vendors of common debug probes: ST, SEGGER, ARM (DAPLink), Keil, NXP (LPC-Link2), Cypress/Infineon (KitProg)
bool isProbeVendor(quint16 vid)
{
    return vid == 0x0483 || vid == 0x1366 || vid == 0x0D28 || vid == 0xC251 || vid == 0x1FC9 || vid == 0x04B4;
}

} // namespace

QString diagnosticsReport(const QString &elfPath)
{
    QStringList lines;
    lines << QStringLiteral("RT Monitor %1 (C++ / Qt %2)").arg(QLatin1String(RTM_VERSION), QLatin1String(qVersion()));
    lines << QStringLiteral("%1 (çekirdek %2, %3)")
                 .arg(QSysInfo::prettyProductName(), QSysInfo::kernelVersion(), QSysInfo::currentCpuArchitecture());
    lines << QStringLiteral("J-Link DLL: %1").arg(jlinkDllStatus());

    lines << QStringLiteral("USB hata ayıklayıcı cihazları:");
    int shown = 0;
    try {
        for (const usb::UsbDevice &d : usb::enumerateUsbDevices()) {
            if (!isProbeVendor(d.vid) && !d.description.contains(QLatin1String("CMSIS-DAP"), Qt::CaseInsensitive))
                continue;
            ++shown;
            lines << QStringLiteral("  - %1:%2%3  %4  [%5]  sürücü=%6  WinUSB=%7")
                         .arg(d.vid, 4, 16, QLatin1Char('0'))
                         .arg(d.pid, 4, 16, QLatin1Char('0'))
                         .arg(d.interfaceNumber >= 0 ? QStringLiteral(" MI_%1").arg(d.interfaceNumber, 2, 10, QLatin1Char('0'))
                                                     : QString())
                         .arg(d.description, d.serial, d.service.isEmpty() ? QStringLiteral("-") : d.service,
                              d.winusbPath.isEmpty() ? QStringLiteral("yok") : QStringLiteral("var"));
        }
    } catch (const std::exception &e) {
        lines << QStringLiteral("  USB listesi alınamadı: %1").arg(errorText(e));
    }
    if (shown == 0)
        lines << QStringLiteral("  (yok)");

    QStringList warnings;
    const std::vector<ProbeInfo> probes = listProbes(false, &warnings);
    lines << QStringLiteral("Bağlı probe: %1").arg(probes.size());
    for (const ProbeInfo &p : probes)
        lines << QStringLiteral("  - %1").arg(p.description);
    for (const QString &w : warnings)
        lines << QStringLiteral("Uyarı: %1").arg(w);

    if (!elfPath.isEmpty()) {
        try {
            const auto symbols = loadElf(elfPath);
            lines << QStringLiteral("ELF: %1 -> %2 değişken").arg(elfPath).arg(symbols->variables.size());
        } catch (const std::exception &e) {
            lines << QStringLiteral("ELF okunamadı: %1").arg(errorText(e));
        }
    }
    return lines.join(QLatin1Char('\n'));
}

} // namespace rtm
