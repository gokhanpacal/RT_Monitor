#include "core/history.h"

#include <algorithm>

namespace rtm {

History::History(int columns, size_t maxValues) : m_maxValues(std::max<size_t>(maxValues, 1))
{
    reset(columns);
}

void History::reset(int columns)
{
    m_times = {};
    m_values.assign(size_t(std::max(columns, 0)), {});
    m_dropped = 0;
}

size_t History::maxSamples() const
{
    return std::max<size_t>(1, m_maxValues / size_t(std::max(columns(), 1)));
}

void History::append(const std::vector<double> &times, const std::vector<double> &values)
{
    const size_t cols = m_values.size();
    const size_t n = cols ? std::min(times.size(), values.size() / cols) : times.size();
    if (n == 0)
        return;
    m_times.insert(m_times.end(), times.begin(), times.begin() + ptrdiff_t(n));
    for (size_t c = 0; c < cols; ++c) {
        std::vector<double> &column = m_values[c];
        for (size_t k = 0; k < n; ++k)
            column.push_back(values[k * cols + c]);
    }

    const size_t cap = maxSamples();
    if (m_times.size() > cap) {
        // Drop a quarter more than needed, so that this does not run on every append.
        const size_t drop = std::min(m_times.size(), m_times.size() - cap + cap / 4);
        m_times.erase(m_times.begin(), m_times.begin() + ptrdiff_t(drop));
        for (std::vector<double> &column : m_values)
            column.erase(column.begin(), column.begin() + ptrdiff_t(drop));
        m_dropped += qint64(drop);
    }
}

size_t History::lowerBound(double t) const
{
    return size_t(std::lower_bound(m_times.begin(), m_times.end(), t) - m_times.begin());
}

size_t History::upperBound(double t) const
{
    return size_t(std::upper_bound(m_times.begin(), m_times.end(), t) - m_times.begin());
}

size_t History::nearest(double t) const
{
    if (m_times.empty())
        return 0;
    size_t i = lowerBound(t);
    if (i == m_times.size())
        return i - 1;
    if (i > 0 && t - m_times[i - 1] <= m_times[i] - t)
        --i;
    return i;
}

} // namespace rtm
