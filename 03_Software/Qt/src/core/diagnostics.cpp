#include "core/diagnostics.h"

#include "core/error.h"
#include "core/jlink.h"
#include "core/probe.h"
#include "core/symbols.h"
#include "core/win_usb.h"

#include <QCoreApplication>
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
    lines << QCoreApplication::translate("Diagnostics", "%1 (kernel %2, %3)")
                 .arg(QSysInfo::prettyProductName(), QSysInfo::kernelVersion(), QSysInfo::currentCpuArchitecture());
    lines << QStringLiteral("J-Link DLL: %1").arg(jlinkDllStatus());

    lines << QCoreApplication::translate("Diagnostics", "USB debug devices:");
    int shown = 0;
    try {
        for (const usb::UsbDevice &d : usb::enumerateUsbDevices()) {
            if (!isProbeVendor(d.vid) && !d.description.contains(QLatin1String("CMSIS-DAP"), Qt::CaseInsensitive))
                continue;
            ++shown;
            lines << QStringLiteral("  - ") + QCoreApplication::translate("Diagnostics", "%1:%2%3  %4  [%5]  driver=%6  WinUSB=%7")
                         .arg(d.vid, 4, 16, QLatin1Char('0'))
                         .arg(d.pid, 4, 16, QLatin1Char('0'))
                         .arg(d.interfaceNumber >= 0 ? QStringLiteral(" MI_%1").arg(d.interfaceNumber, 2, 10, QLatin1Char('0'))
                                                     : QString())
                         .arg(d.description, d.serial, d.service.isEmpty() ? QStringLiteral("-") : d.service,
                              d.winusbPath.isEmpty() ? QCoreApplication::translate("Diagnostics", "no", "WinUSB=no")
                                                     : QCoreApplication::translate("Diagnostics", "yes", "WinUSB=yes"));
        }
    } catch (const std::exception &e) {
        lines << QStringLiteral("  ") + QCoreApplication::translate("Diagnostics", "Could not list the USB devices: %1").arg(errorText(e));
    }
    if (shown == 0)
        lines << QStringLiteral("  ") + QCoreApplication::translate("Diagnostics", "(none)");

    QStringList warnings;
    const std::vector<ProbeInfo> probes = listProbes(false, &warnings);
    lines << QCoreApplication::translate("Diagnostics", "Connected probes: %1").arg(probes.size());
    for (const ProbeInfo &p : probes)
        lines << QStringLiteral("  - %1").arg(p.description);
    for (const QString &w : warnings)
        lines << QCoreApplication::translate("Diagnostics", "Warning: %1").arg(w);

    if (!elfPath.isEmpty()) {
        try {
            const auto symbols = loadElf(elfPath);
            lines << QCoreApplication::translate("Diagnostics", "ELF: %1 -> %2 variables")
                         .arg(elfPath)
                         .arg(symbols->variables.size());
        } catch (const std::exception &e) {
            lines << QCoreApplication::translate("Diagnostics", "Could not read the ELF: %1").arg(errorText(e));
        }
    }
    return lines.join(QLatin1Char('\n'));
}

} // namespace rtm
