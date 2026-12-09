#pragma once

// The samples of a log kept in memory for the plot: one time stamp per sample and one value per
// variable (column). Beyond a memory limit the oldest samples are dropped.

#include <QtGlobal>

#include <cstddef>
#include <vector>

namespace rtm {

class History {
public:
    // About 80 MB of values; the number of samples kept is this divided by the number of columns.
    static constexpr size_t DEFAULT_MAX_VALUES = 10000000;

    explicit History(int columns = 0, size_t maxValues = DEFAULT_MAX_VALUES);

    // Removes all samples and sets the number of columns.
    void reset(int columns);
    // times[k] is the time of sample k (non-decreasing); values holds columns() numbers per sample,
    // sample after sample.
    void append(const std::vector<double> &times, const std::vector<double> &values);

    int columns() const { return int(m_values.size()); }
    size_t size() const { return m_times.size(); }
    bool empty() const { return m_times.empty(); }
    size_t maxSamples() const;
    qint64 dropped() const { return m_dropped; } // samples removed to stay within the limit

    double time(size_t i) const { return m_times[i]; }
    double value(int column, size_t i) const { return m_values[size_t(column)][i]; }
    const std::vector<double> &times() const { return m_times; }
    const std::vector<double> &column(int column) const { return m_values[size_t(column)]; }

    size_t lowerBound(double t) const; // first sample at or after t, size() if none
    size_t upperBound(double t) const; // first sample after t, size() if none
    size_t nearest(double t) const; // the sample closest to t (the earlier one on a tie), size() if empty

private:
    std::vector<double> m_times;
    std::vector<std::vector<double>> m_values;
    size_t m_maxValues;
    qint64 m_dropped = 0;
};

} // namespace rtm
