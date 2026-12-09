#include "core/jlink.h"

#include "core/error.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QSettings>

#include <algorithm>
#include <mutex>

#include <windows.h>

namespace rtm {

namespace {

// JLINKARM_EMU_CONNECT_INFO
struct ConnectInfo {
    quint32 serialNumber;
    quint32 connection;
    quint32 usbAddr;
    quint8 ipAddr[16];
    qint32 time;
    quint64 timeUs;
    quint32 hwVersion;
    quint8 mac[6];
    char product[32];
    char nickName[32];
    char firmware[112];
    char isDhcpAssignedIp;
    char isDhcpAssignedIpIsValid;
    char numIpConnections;
    char numIpConnectionsIsValid;
    quint8 padding[34];
};
static_assert(sizeof(ConnectInfo) == 264, "JLINKARM_EMU_CONNECT_INFO layout");

using LogFn = void (*)(const char *);

constexpr int HOSTIF_USB = 1;
constexpr int TIF_SWD = 1;

std::mutex g_errorMutex;
QString g_lastError;

void onJLinkError(const char *text)
{
    std::lock_guard<std::mutex> lock(g_errorMutex);
    g_lastError = QString::fromLocal8Bit(text).trimmed();
}
void onJLinkLog(const char *) {}

QString takeLastError()
{
    std::lock_guard<std::mutex> lock(g_errorMutex);
    QString e = g_lastError;
    g_lastError.clear();
    return e;
}

class JLinkDll {
public:
    static JLinkDll &instance()
    {
        static JLinkDll dll;
        return dll;
    }

    bool ok() const { return m_lib != nullptr; }
    QString path() const { return m_path; }
    QString error() const { return m_error; }

    int (*getList)(int, ConnectInfo *, int) = nullptr;
    int (*selectByUsbSn)(quint32) = nullptr;
    const char *(*openEx)(LogFn, LogFn) = nullptr;
    void (*close)() = nullptr;
    int (*execCommand)(const char *, char *, int) = nullptr;
    int (*tifSelect)(int) = nullptr;
    void (*setSpeed)(quint32) = nullptr;
    int (*connect)() = nullptr;
    int (*readMemEx)(quint32, quint32, void *, quint32) = nullptr;
    quint32 (*dllVersion)() = nullptr;

private:
    JLinkDll()
    {
        for (const QString &candidate : candidates()) {
            HMODULE lib = LoadLibraryExW(reinterpret_cast<const wchar_t *>(QDir::toNativeSeparators(candidate).utf16()),
                                         nullptr, LOAD_WITH_ALTERED_SEARCH_PATH);
            if (!lib)
                continue;
            if (resolve(lib)) {
                m_lib = lib;
                m_path = QDir::toNativeSeparators(candidate);
                return;
            }
            FreeLibrary(lib);
        }
        if (m_error.isEmpty())
            m_error = QCoreApplication::translate("Probe", "JLink_x64.dll not found (SEGGER J-Link Software is not "
                                                           "installed)");
    }

    template <typename T>
    bool get(HMODULE lib, T &fn, const char *name)
    {
        fn = reinterpret_cast<T>(reinterpret_cast<void *>(GetProcAddress(lib, name)));
        if (!fn)
            m_error = QCoreApplication::translate("Probe", "The J-Link DLL has no %1 (old version?)").arg(QLatin1String(name));
        return fn != nullptr;
    }

    bool resolve(HMODULE lib)
    {
        return get(lib, getList, "JLINKARM_EMU_GetList") && get(lib, selectByUsbSn, "JLINKARM_EMU_SelectByUSBSN")
            && get(lib, openEx, "JLINKARM_OpenEx") && get(lib, close, "JLINKARM_Close")
            && get(lib, execCommand, "JLINKARM_ExecCommand") && get(lib, tifSelect, "JLINKARM_TIF_Select")
            && get(lib, setSpeed, "JLINKARM_SetSpeed") && get(lib, connect, "JLINKARM_Connect")
            && get(lib, readMemEx, "JLINKARM_ReadMemEx") && get(lib, dllVersion, "JLINKARM_GetDLLVersion");
    }

    static QStringList candidates()
    {
        QStringList dirs;
        for (const char *key : {"HKEY_CURRENT_USER\\Software\\SEGGER\\J-Link",
                                "HKEY_LOCAL_MACHINE\\SOFTWARE\\SEGGER\\J-Link",
                                "HKEY_LOCAL_MACHINE\\SOFTWARE\\WOW6432Node\\SEGGER\\J-Link"}) {
            const QString dir = QSettings(QLatin1String(key), QSettings::NativeFormat).value(QStringLiteral("InstallPath")).toString();
            if (!dir.isEmpty())
                dirs << dir;
        }
        for (const QByteArray &env : {QByteArray("ProgramFiles"), QByteArray("ProgramW6432"), QByteArray("ProgramFiles(x86)")}) {
            const QString root = QString::fromLocal8Bit(qgetenv(env.constData()));
            if (root.isEmpty())
                continue;
            QDir segger(root + QStringLiteral("/SEGGER"));
            QStringList names = segger.entryList({QStringLiteral("JLink*")}, QDir::Dirs, QDir::Name);
            std::reverse(names.begin(), names.end()); // newest version first
            for (const QString &n : names)
                dirs << segger.filePath(n);
        }
        QStringList files;
        for (const QString &d : dirs) {
            const QString f = QDir(d).filePath(QStringLiteral("JLink_x64.dll"));
            if (QFileInfo::exists(f) && !files.contains(f))
                files << f;
        }
        files << QStringLiteral("JLink_x64.dll"); // anywhere on PATH
        return files;
    }

    HMODULE m_lib = nullptr;
    QString m_path;
    QString m_error;
};

JLinkDll &dll()
{
    return JLinkDll::instance(); // loaded on first use (thread-safe static)
}

} // namespace

QString jlinkDllStatus()
{
    JLinkDll &d = dll();
    if (!d.ok())
        return d.error();
    const quint32 v = d.dllVersion();
    const quint32 rev = v % 100;
    const QString letter = rev ? QString(QChar(QLatin1Char(char('a' + rev - 1)))) : QString();
    return QStringLiteral("%1 (V%2.%3%4)").arg(d.path()).arg(v / 10000).arg((v / 100) % 100, 2, 10, QLatin1Char('0')).arg(letter);
}

std::vector<ProbeInfo> listJLinkProbes()
{
    std::vector<ProbeInfo> result;
    JLinkDll &d = dll();
    if (!d.ok())
        return result;
    const int count = d.getList(HOSTIF_USB, nullptr, 0);
    if (count <= 0)
        return result;
    std::vector<ConnectInfo> infos(static_cast<size_t>(count));
    const int n = std::min(d.getList(HOSTIF_USB, infos.data(), count), count);
    for (int i = 0; i < n; ++i) {
        const ConnectInfo &c = infos[size_t(i)];
        QString product = QString::fromLatin1(c.product, int(qstrnlen(c.product, sizeof(c.product)))).trimmed();
        if (product.isEmpty())
            product = QStringLiteral("J-Link");
        result.push_back({QStringLiteral("jlink:%1").arg(c.serialNumber),
                          QStringLiteral("%1 [%2]").arg(product).arg(c.serialNumber)});
    }
    return result;
}

JLinkProbe::JLinkProbe(quint32 serial, QString device, int frequencyHz)
    : m_serial(serial), m_device(std::move(device)), m_frequencyHz(frequencyHz)
{
}

JLinkProbe::~JLinkProbe()
{
    close();
}

void JLinkProbe::open()
{
    JLinkDll &d = dll();
    if (!d.ok())
        throw ProbeError(QCoreApplication::translate("Probe", "J-Link is not available: %1.").arg(d.error()));
    if (d.selectByUsbSn(m_serial) < 0)
        throw ProbeError(QCoreApplication::translate("Probe", "J-Link not found (%1). Is it connected, or in use by "
                                                              "another program?")
                             .arg(m_serial));
    takeLastError();
    if (const char *err = d.openEx(onJLinkLog, onJLinkError))
        throw ProbeError(QCoreApplication::translate("Probe", "Could not open the J-Link: %1").arg(QString::fromLocal8Bit(err)));
    m_open = true;
    try {
        QString device = m_device.trimmed();
        if (device.isEmpty() || device.compare(QLatin1String("cortex_m"), Qt::CaseInsensitive) == 0)
            device = QStringLiteral("Cortex-M4");
        char error[256] = {};
        d.execCommand(QStringLiteral("Device = %1").arg(device).toLatin1().constData(), error, sizeof(error));
        if (error[0])
            throw ProbeError(QCoreApplication::translate("Probe", "The J-Link did not accept the device name (%1): %2")
                                 .arg(device, QString::fromLocal8Bit(error)));
        d.tifSelect(TIF_SWD);
        d.setSpeed(quint32(std::max(m_frequencyHz / 1000, 1)));
        if (d.connect() < 0) {
            const QString detail = takeLastError();
            throw ProbeError(QCoreApplication::translate("Probe", "The J-Link could not connect to the target MCU%1. "
                                                                  "Check the cable, the target's power supply and the "
                                                                  "device name in the 'Target' field.")
                                 .arg(detail.isEmpty() ? QString() : QStringLiteral(" (%1)").arg(detail)));
        }
    } catch (...) {
        close();
        throw;
    }
}

QByteArray JLinkProbe::read(quint64 address, quint32 size)
{
    if (address > 0xFFFFFFFFull)
        throw ProbeError(QCoreApplication::translate("Probe", "The address is outside 32 bits."));
    QByteArray buf(int(size), 0);
    if (dll().readMemEx(quint32(address), size, buf.data(), 0) < 0) {
        const QString detail = takeLastError();
        throw ProbeError(QCoreApplication::translate("Probe", "Could not read address 0x%1%2.")
                             .arg(QString::number(address, 16).toUpper().rightJustified(8, QLatin1Char('0')),
                                  detail.isEmpty() ? QString() : QStringLiteral(" (%1)").arg(detail)));
    }
    return buf;
}

void JLinkProbe::close()
{
    if (m_open) {
        dll().close();
        m_open = false;
    }
}

} // namespace rtm
