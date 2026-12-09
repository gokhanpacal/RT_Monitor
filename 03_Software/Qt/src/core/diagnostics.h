#pragma once

#include <QString>

namespace rtm {

// Text report about drivers and connected probes, for troubleshooting (RT_Monitor.exe --diag).
QString diagnosticsReport(const QString &elfPath = QString());

} // namespace rtm
