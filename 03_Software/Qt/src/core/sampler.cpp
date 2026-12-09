#include "core/sampler.h"

#include "core/error.h"

#include <QCoreApplication>
#include <QElapsedTimer>
#include <QFile>
#include <QLocale>

#include <algorithm>
#include <chrono>
#include <cmath>

#include <windows.h>
#include <mmsystem.h>

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

namespace rtm {

namespace {

// Sub-millisecond sleeps: a high resolution waitable timer (Windows 10 1803+),
// else a normal timer with the system tick raised to 1 ms.
class PreciseSleeper {
public:
    PreciseSleeper()
    {
        m_timer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
        if (!m_timer) {
            timeBeginPeriod(1);
            m_raisedTick = true;
            m_timer = CreateWaitableTimerExW(nullptr, nullptr, 0, TIMER_ALL_ACCESS);
        }
    }
    ~PreciseSleeper()
    {
        if (m_timer)
            CloseHandle(m_timer);
        if (m_raisedTick)
            timeEndPeriod(1);
    }
    void sleep(double seconds)
    {
        if (!m_timer) {
            Sleep(DWORD(std::max(1.0, seconds * 1000.0)));
            return;
        }
        LARGE_INTEGER due;
        due.QuadPart = -std::max<LONGLONG>(1, LONGLONG(seconds * 1e7)); // relative, 100 ns units
        if (SetWaitableTimer(m_timer, &due, 0, nullptr, nullptr, FALSE))
            WaitForSingleObject(m_timer, INFINITE);
    }

private:
    HANDLE m_timer = nullptr;
    bool m_raisedTick = false;
};

QByteArray csvField(const QString &text, char delimiter)
{
    QByteArray utf8 = text.toUtf8();
    if (utf8.contains(delimiter) || utf8.contains('"') || utf8.contains('\n') || utf8.contains('\r')) {
        utf8.replace("\"", "\"\"");
        utf8 = '"' + utf8 + '"';
    }
    return utf8;
}

} // namespace

void planReads(const std::vector<Leaf> &leaves, std::vector<ReadBlock> *blocks, std::vector<Placement> *placement,
               quint64 maxGap, quint64 maxBlock)
{
    std::vector<size_t> order(leaves.size());
    for (size_t i = 0; i < order.size(); ++i)
        order[i] = i;
    std::stable_sort(order.begin(), order.end(),
                     [&](size_t a, size_t b) { return leaves[a].address < leaves[b].address; });
    blocks->clear();
    placement->assign(leaves.size(), Placement());
    for (size_t i : order) {
        const Leaf &leaf = leaves[i];
        const quint64 end = leaf.address + quint64(leaf.readSize);
        if (!blocks->empty()) {
            ReadBlock &last = blocks->back();
            const quint64 lastEnd = last.address + last.size;
            if (leaf.address <= lastEnd + maxGap && std::max(end, lastEnd) - last.address <= maxBlock) {
                last.size = std::max(lastEnd, end) - last.address;
                (*placement)[i] = {int(blocks->size()) - 1, leaf.address - last.address};
                continue;
            }
        }
        blocks->push_back({leaf.address, quint64(leaf.readSize)});
        (*placement)[i] = {int(blocks->size()) - 1, 0};
    }
}

QString pythonRepr(double value)
{
    if (std::isnan(value))
        return QStringLiteral("nan");
    if (std::isinf(value))
        return value < 0 ? QStringLiteral("-inf") : QStringLiteral("inf");
    // Shortest round-trip digits, e.g. "-2.718281828459045e+00"
    const QString sci = QString::number(std::fabs(value), 'e', QLocale::FloatingPointShortest);
    const int ePos = sci.indexOf(QLatin1Char('e'));
    QString digits = sci.left(ePos);
    digits.remove(QLatin1Char('.'));
    const int exponent = sci.mid(ePos + 1).toInt();
    const int n = digits.size();
    const int decpt = exponent + 1;
    QString text;
    if (decpt > -4 && decpt <= 16) {
        if (decpt <= 0)
            text = QStringLiteral("0.") + QString(-decpt, QLatin1Char('0')) + digits;
        else if (decpt >= n)
            text = digits + QString(decpt - n, QLatin1Char('0')) + QStringLiteral(".0");
        else
            text = digits.left(decpt) + QLatin1Char('.') + digits.mid(decpt);
    } else {
        text = digits.left(1);
        if (n > 1)
            text += QLatin1Char('.') + digits.mid(1);
        text += QString(QLatin1Char('e')) + QLatin1Char(exponent < 0 ? '-' : '+')
            + QString::number(std::abs(exponent)).rightJustified(2, QLatin1Char('0'));
    }
    return std::signbit(value) ? QLatin1Char('-') + text : text;
}

QString formatCsvValue(const Leaf &leaf, const Value &value, CsvStyle style)
{
    if (leaf.isFloat) {
        QString text = leaf.readSize == 4 ? QString::number(value.f, 'g', 9) : pythonRepr(value.f);
        if (style == CsvStyle::ExcelTr)
            text.replace(QLatin1Char('.'), QLatin1Char(','));
        return text;
    }
    return value.kind == Value::Signed ? QString::number(value.i) : QString::number(value.u);
}

// --------------------------------------------------------------------------- Sampler

Sampler::Sampler(std::unique_ptr<Probe> probe, std::vector<Leaf> leaves, double periodS, QString csvPath,
                 CsvStyle style)
    : m_probe(std::move(probe)),
      m_leaves(std::move(leaves)),
      m_periodS(std::max(periodS, 0.0005)),
      m_csvPath(std::move(csvPath)),
      m_style(style),
      m_latest(m_leaves.size())
{
    planReads(m_leaves, &m_blocks, &m_placement);
}

Sampler::~Sampler()
{
    m_stop = true;
    if (m_thread.joinable())
        m_thread.join();
}

void Sampler::start()
{
    m_state = int(State::Connecting);
    m_thread = std::thread([this] { run(); });
}

void Sampler::stop(double timeoutS)
{
    m_stop = true;
    if (!m_thread.joinable())
        return;
    std::unique_lock<std::mutex> lock(m_doneMutex);
    m_doneCv.wait_for(lock, std::chrono::duration<double>(std::max(timeoutS, 0.0)), [this] { return m_done; });
    if (m_done) {
        lock.unlock();
        m_thread.join();
    }
}

QString Sampler::error() const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_error;
}

QString Sampler::lastReadError() const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_lastReadError;
}

double Sampler::rateHz() const
{
    const double elapsed = elapsedS();
    return elapsed > 0 ? double(samples()) / elapsed : 0.0;
}

std::vector<Value> Sampler::latest() const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_latest;
}

void Sampler::takeSamples(std::vector<double> *times, std::vector<double> *values)
{
    times->clear();
    values->clear();
    std::lock_guard<std::mutex> lock(m_mutex);
    times->swap(m_pendingTimes); // the caller's emptied buffers are reused here
    values->swap(m_pendingValues);
}

void Sampler::finish(State state, const QString &error)
{
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!error.isEmpty())
            m_error = error;
    }
    m_state = int(state);
    {
        std::lock_guard<std::mutex> lock(m_doneMutex);
        m_done = true;
    }
    m_doneCv.notify_all();
}

void Sampler::run()
{
    try {
        m_probe->open();
    } catch (const std::exception &e) {
        try {
            m_probe->close();
        } catch (...) {
        }
        finish(State::Error, errorText(e));
        return;
    }
    m_state = int(State::Running);
    State outcome = State::Stopped;
    QString error;
    try {
        loop();
    } catch (const std::exception &e) {
        outcome = State::Error;
        error = errorText(e);
    }
    try {
        m_probe->close();
    } catch (...) {
    }
    finish(outcome, error);
}

std::vector<Value> Sampler::readOnce()
{
    std::vector<QByteArray> chunks;
    chunks.reserve(m_blocks.size());
    for (const ReadBlock &b : m_blocks) {
        QByteArray data = m_probe->read(b.address, quint32(b.size));
        if (quint64(data.size()) < b.size)
            throw ProbeError(QCoreApplication::translate("Sampler", "The probe returned incomplete data."));
        chunks.push_back(std::move(data));
    }
    std::vector<Value> values;
    values.reserve(m_leaves.size());
    for (size_t i = 0; i < m_leaves.size(); ++i) {
        const Placement &p = m_placement[i];
        values.push_back(m_leaves[i].decode(chunks[size_t(p.block)].constData() + p.offset));
    }
    return values;
}

void Sampler::loop()
{
    const bool excel = m_style == CsvStyle::ExcelTr;
    const char delimiter = excel ? ';' : ',';
    QFile file(m_csvPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
        throw Error(QCoreApplication::translate("Sampler", "Could not open the CSV file: %1\n%2")
                        .arg(m_csvPath, file.errorString()));

    QByteArray header;
    if (excel)
        header += "\xEF\xBB\xBF"; // UTF-8 BOM: Excel then reads the file as UTF-8
    header += "time_s";
    for (const Leaf &leaf : m_leaves)
        header += delimiter + csvField(leaf.path, delimiter);
    header += "\r\n";
    file.write(header);

    PreciseSleeper sleeper;
    QElapsedTimer clock;
    clock.start();
    auto now = [&clock] { return double(clock.nsecsElapsed()) * 1e-9; };
    double nextT = 0.0;
    double lastFlush = 0.0;
    int consecutiveErrors = 0;
    QByteArray row;
    while (!m_stop) {
        const double tRead = now();
        try {
            std::vector<Value> values = readOnce();
            consecutiveErrors = 0;
            QString stamp = QString::number(tRead, 'f', 6);
            if (excel)
                stamp.replace(QLatin1Char('.'), QLatin1Char(','));
            row = stamp.toLatin1();
            for (size_t i = 0; i < m_leaves.size(); ++i)
                row += delimiter + formatCsvValue(m_leaves[i], values[i], m_style).toLatin1();
            row += "\r\n";
            if (file.write(row) != row.size())
                throw Error(QCoreApplication::translate("Sampler", "Could not write to the CSV file: %1")
                                .arg(file.errorString()));
            {
                std::lock_guard<std::mutex> lock(m_mutex);
                if (m_pendingTimes.size() >= MAX_PENDING_SAMPLES) { // nobody collects them: keep the newer half
                    const size_t drop = m_pendingTimes.size() / 2;
                    m_pendingTimes.erase(m_pendingTimes.begin(), m_pendingTimes.begin() + ptrdiff_t(drop));
                    m_pendingValues.erase(m_pendingValues.begin(),
                                          m_pendingValues.begin() + ptrdiff_t(drop * m_leaves.size()));
                }
                m_pendingTimes.push_back(tRead);
                for (const Value &v : values)
                    m_pendingValues.push_back(v.toDouble());
                m_latest = std::move(values);
            }
            ++m_samples;
        } catch (const ProbeError &e) {
            ++m_readErrors;
            ++consecutiveErrors;
            {
                std::lock_guard<std::mutex> lock(m_mutex);
                m_lastReadError = e.message();
            }
            if (consecutiveErrors >= MAX_CONSECUTIVE_ERRORS)
                throw Error(QCoreApplication::translate("Sampler", "Reading failed %1 times in a row: %2")
                                .arg(QString::number(consecutiveErrors), e.message()));
        }

        const double t = now();
        m_elapsed = t;
        if (t - lastFlush > 0.5) {
            file.flush();
            lastFlush = t;
        }

        nextT += m_periodS;
        if (nextT < t)
            nextT = t; // fell behind (probe slower than the period): don't burst
        while (!m_stop) {
            const double remaining = nextT - now();
            if (remaining <= 0)
                break;
            sleeper.sleep(std::min(remaining, 0.05));
        }
    }
    file.flush();
}

} // namespace rtm
