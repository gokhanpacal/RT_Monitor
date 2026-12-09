#pragma once

// Reads the selected variables at a fixed period (worker thread) and writes every sample to a CSV file.

#include "core/probe.h"
#include "core/symbols.h"
#include "core/value.h"

#include <QString>

#include <atomic>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

namespace rtm {

// Variables closer than this many bytes are fetched in one probe read.
constexpr quint64 MAX_GAP = 32;
constexpr quint64 MAX_BLOCK = 512;
// Stop after this many failed reads in a row (probe unplugged, target powered off...).
constexpr int MAX_CONSECUTIVE_ERRORS = 20;
// Samples kept for takeSamples() when nobody collects them: beyond this the older half is dropped.
constexpr size_t MAX_PENDING_SAMPLES = 100000;

enum class CsvStyle {
    Standard, // comma separated, decimal point
    ExcelTr, // semicolon separated, decimal comma (Turkish Excel), UTF-8 with BOM
};

struct ReadBlock {
    quint64 address = 0;
    quint64 size = 0;
};

struct Placement {
    int block = 0;
    quint64 offset = 0;
    bool operator==(const Placement &o) const { return block == o.block && offset == o.offset; }
};

// Groups nearby variables into as few memory reads as possible. placement[i] tells where leaves[i] is.
void planReads(const std::vector<Leaf> &leaves, std::vector<ReadBlock> *blocks, std::vector<Placement> *placement,
               quint64 maxGap = MAX_GAP, quint64 maxBlock = MAX_BLOCK);

QString formatCsvValue(const Leaf &leaf, const Value &value, CsvStyle style);

// Shortest text that reads back as the same double, as Python's repr() writes it.
QString pythonRepr(double value);

class Sampler {
public:
    enum class State { Idle, Connecting, Running, Stopped, Error };

    Sampler(std::unique_ptr<Probe> probe, std::vector<Leaf> leaves, double periodS, QString csvPath,
            CsvStyle style = CsvStyle::Standard);
    ~Sampler(); // stops and waits for the worker
    Sampler(const Sampler &) = delete;
    Sampler &operator=(const Sampler &) = delete;

    void start();
    // Asks the worker to stop and waits up to `timeoutS` seconds for it to finish.
    void stop(double timeoutS = 5.0);

    State state() const { return State(m_state.load()); }
    bool active() const { return state() == State::Connecting || state() == State::Running; }
    QString error() const;
    qint64 samples() const { return m_samples.load(); }
    qint64 readErrors() const { return m_readErrors.load(); }
    QString lastReadError() const;
    double elapsedS() const { return m_elapsed.load(); }
    double rateHz() const;
    std::vector<Value> latest() const;
    // The samples read since the last call, for the plot: times[k] is the time of sample k (time_s in
    // the CSV) and values[k * leaves().size() + i] the value of leaves()[i] at that time.
    void takeSamples(std::vector<double> *times, std::vector<double> *values);

    const std::vector<Leaf> &leaves() const { return m_leaves; }
    const std::vector<ReadBlock> &blocks() const { return m_blocks; }
    const QString &csvPath() const { return m_csvPath; }

private:
    void run();
    void loop();
    std::vector<Value> readOnce();
    void finish(State state, const QString &error = QString());

    std::unique_ptr<Probe> m_probe;
    std::vector<Leaf> m_leaves;
    double m_periodS;
    QString m_csvPath;
    CsvStyle m_style;
    std::vector<ReadBlock> m_blocks;
    std::vector<Placement> m_placement;

    std::atomic<int> m_state{int(State::Idle)};
    std::atomic<bool> m_stop{false};
    std::atomic<qint64> m_samples{0};
    std::atomic<qint64> m_readErrors{0};
    std::atomic<double> m_elapsed{0.0};
    mutable std::mutex m_mutex; // guards the members below
    QString m_error;
    QString m_lastReadError;
    std::vector<Value> m_latest;
    std::vector<double> m_pendingTimes;
    std::vector<double> m_pendingValues;

    std::thread m_thread;
    std::mutex m_doneMutex;
    std::condition_variable m_doneCv;
    bool m_done = false;
};

} // namespace rtm
