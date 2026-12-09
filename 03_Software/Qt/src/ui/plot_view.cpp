#include "ui/plot_view.h"

#include <QFontMetricsF>
#include <QMouseEvent>
#include <QPainter>
#include <QPalette>
#include <QWheelEvent>

#include <algorithm>
#include <climits>
#include <cmath>

namespace {

// The same eight hues in a fixed order, stepped for the light and for the dark background.
// The order keeps neighbouring series apart for color-blind readers too.
const QRgb SERIES_LIGHT[MAX_PLOT_SERIES] = {0x257de0, 0xf47230, 0x00b894, 0xf2a600,
                                            0xee7fac, 0x008a17, 0x6a4ce2, 0xec4647};
const QRgb SERIES_DARK[MAX_PLOT_SERIES] = {0x338ced, 0xe76624, 0x00a888, 0xd28e05,
                                           0xe24d8b, 0x0aac23, 0x9887ef, 0xeb6263};

// Chart chrome: recessive grid and axes, text in the theme's ink (never in a series color).
struct Ink {
    bool dark = false;
    QColor surface, grid, axis, text, text2;
};

Ink inkFor(const QPalette &palette)
{
    Ink ink;
    ink.dark = plotDarkTheme(palette);
    ink.surface = palette.color(QPalette::Base);
    ink.grid = ink.dark ? QColor(0x30, 0x30, 0x30) : QColor(0xe7, 0xe7, 0xe7);
    ink.axis = ink.dark ? QColor(0x47, 0x47, 0x47) : QColor(0xc2, 0xc2, 0xc2);
    ink.text = ink.dark ? QColor(0xef, 0xef, 0xef) : QColor(0x19, 0x19, 0x19);
    ink.text2 = ink.dark ? QColor(0x9c, 0x9c, 0x9c) : QColor(0x66, 0x66, 0x66);
    return ink;
}

// 1, 2 or 5 times a power of ten, giving about `target` intervals over `span`.
double niceStep(double span, int target)
{
    if (!(span > 0) || !std::isfinite(span))
        return 1.0;
    const double raw = span / std::max(target, 1);
    const double mag = std::pow(10.0, std::floor(std::log10(raw)));
    const double norm = raw / mag;
    return (norm < 1.5 ? 1.0 : norm < 3.0 ? 2.0 : norm < 7.0 ? 5.0 : 10.0) * mag;
}

std::vector<double> ticksFor(double lo, double hi, double step)
{
    std::vector<double> ticks;
    const double first = std::ceil(lo / step - 1e-9);
    for (int k = 0; k < 100; ++k) {
        const double v = (first + k) * step;
        if (v > hi + step * 1e-9)
            break;
        ticks.push_back(std::fabs(v) < step * 1e-9 ? 0.0 : v);
    }
    return ticks;
}

QString tickLabel(double v, double step)
{
    if (std::fabs(v) >= 1e7 || step < 1e-6)
        return QString::number(v, 'g', 6);
    const int decimals = std::max(0, int(std::ceil(-std::log10(step) - 1e-9)));
    return QString::number(v, 'f', decimals);
}

// Draws a polyline in pieces: a NaN / inf sample leaves a gap.
class Polyline {
public:
    explicit Polyline(QPainter *painter) : m_painter(painter) {}
    ~Polyline() { flush(); }
    void add(double x, double y)
    {
        // Points far outside the widget would overflow the rasterizer; they are clipped anyway.
        m_points.push_back(QPointF(std::clamp(x, -1e5, 1e5), std::clamp(y, -1e5, 1e5)));
    }
    void flush()
    {
        if (m_points.size() >= 2)
            m_painter->drawPolyline(m_points.data(), int(m_points.size()));
        else if (m_points.size() == 1)
            m_painter->drawPoint(m_points[0]);
        m_points.clear();
    }

private:
    QPainter *m_painter;
    std::vector<QPointF> m_points;
};

void drawMarker(QPainter &p, const QPointF &at, const QColor &color, const QColor &surface)
{
    p.setPen(QPen(surface, 2));
    p.setBrush(color);
    p.drawEllipse(at, 4.5, 4.5);
}

} // namespace

QColor plotSeriesColor(int slot, bool dark)
{
    const int i = ((slot % MAX_PLOT_SERIES) + MAX_PLOT_SERIES) % MAX_PLOT_SERIES;
    return QColor::fromRgb(dark ? SERIES_DARK[i] : SERIES_LIGHT[i]);
}

bool plotDarkTheme(const QPalette &palette)
{
    return palette.color(QPalette::Base).lightness() < 128;
}

QString plotValueText(const rtm::Leaf &leaf, double value)
{
    if (leaf.isFloat)
        return leaf.format(rtm::Value::fromFloat(value));
    if (!std::isfinite(value))
        return QString::number(value);
    if (leaf.isSigned) {
        const qint64 v = value >= 9.2233720368547758e18 ? INT64_MAX
            : value <= -9.2233720368547758e18           ? INT64_MIN
                                                        : qint64(std::llround(value));
        return leaf.format(rtm::Value::fromSigned(v));
    }
    const quint64 v = value >= 1.8446744073709552e19 ? UINT64_MAX : value <= 0 ? 0 : quint64(std::round(value));
    return leaf.format(rtm::Value::fromUnsigned(v));
}

QString plotDeltaText(const rtm::Leaf &leaf, double delta)
{
    if (!std::isfinite(delta))
        return QString::number(delta);
    if (leaf.isFloat || std::fabs(delta) >= 9e15)
        return QString::number(delta, 'g', 7);
    return QString::number(qint64(std::llround(delta)));
}

// ----------------------------------------------------------------------------- PlotView

PlotView::PlotView(QWidget *parent) : QWidget(parent)
{
    setMouseTracking(true);
    setMinimumSize(320, 180);
    setFocusPolicy(Qt::ClickFocus);
    setToolTip(QString()); // the hover read-out is drawn on the plot itself
}

void PlotView::reset(const std::vector<rtm::Leaf> &leaves)
{
    m_leaves = leaves;
    m_history.reset(int(leaves.size()));
    updateColumns();
    m_placed[0] = m_placed[1] = false;
    const bool wasFollowing = m_follow;
    m_follow = true;
    if (!wasFollowing)
        emit viewChanged();
    emit cursorsChanged();
    update();
}

void PlotView::append(const std::vector<double> &times, const std::vector<double> &values)
{
    if (times.empty())
        return;
    m_history.append(times, values);
    update();
}

void PlotView::setSeries(const QList<PlotSeries> &series)
{
    m_series = series;
    updateColumns();
    update();
}

void PlotView::updateColumns()
{
    m_columns.assign(size_t(m_series.size()), -1);
    for (int s = 0; s < m_series.size(); ++s)
        for (size_t c = 0; c < m_leaves.size(); ++c)
            if (m_leaves[c].path == m_series[s].path) {
                m_columns[size_t(s)] = int(c);
                break;
            }
}

void PlotView::setFollow(bool on)
{
    if (on == m_follow)
        return;
    if (!on)
        freezeX();
    m_follow = on;
    update();
}

void PlotView::setWindow(double seconds)
{
    m_window = std::max(seconds, 0.0);
    const bool changed = !m_follow;
    m_follow = true;
    if (changed)
        emit viewChanged();
    update();
}

void PlotView::setAutoY(bool on)
{
    if (on == m_autoY)
        return;
    if (!on)
        freezeY();
    m_autoY = on;
    update();
}

void PlotView::resetView()
{
    const bool changed = !m_follow || !m_autoY;
    m_follow = true;
    m_autoY = true;
    if (changed)
        emit viewChanged();
    update();
}

void PlotView::freezeX()
{
    layoutFrame();
    m_viewX0 = m_frame.x0;
    m_viewX1 = m_frame.x1;
}

void PlotView::freezeY()
{
    layoutFrame();
    m_viewY0 = m_frame.y0;
    m_viewY1 = m_frame.y1;
}

void PlotView::placeCursor(int k, double t)
{
    if (k < 0 || k > 1 || !std::isfinite(t))
        return;
    if (!m_history.empty())
        t = m_history.time(m_history.nearest(t));
    if (m_placed[k] && m_cursor[k] == t)
        return;
    m_placed[k] = true;
    m_cursor[k] = t;
    emit cursorsChanged();
    update();
}

void PlotView::clearCursors()
{
    if (!m_placed[0] && !m_placed[1])
        return;
    m_placed[0] = m_placed[1] = false;
    emit cursorsChanged();
    update();
}

// ------------------------------------------------------------------------------ layout

void PlotView::layoutFrame() const
{
    Frame f;
    const rtm::History &h = m_history;

    // Time range
    if (!m_follow) {
        f.x0 = m_viewX0;
        f.x1 = m_viewX1;
    } else if (h.empty()) {
        f.x0 = 0;
        f.x1 = m_window > 0 ? m_window : 10.0;
    } else {
        const double first = h.time(0);
        const double last = h.time(h.size() - 1);
        if (m_window <= 0) {
            f.x0 = first;
            f.x1 = std::max(last, first + 1e-3);
        } else {
            // Starts at 0 s (the log start) and grows until the window is full, then scrolls.
            f.x0 = std::max(std::min(first, 0.0), last - m_window);
            f.x1 = f.x0 + m_window;
        }
    }

    // Value range: the visible samples of the drawn variables
    if (!m_autoY) {
        f.y0 = m_viewY0;
        f.y1 = m_viewY1;
    } else {
        double lo = INFINITY;
        double hi = -INFINITY;
        if (!h.empty()) {
            const size_t i0 = h.lowerBound(f.x0);
            const size_t i1 = h.upperBound(f.x1);
            for (int column : m_columns) {
                if (column < 0)
                    continue;
                const std::vector<double> &y = h.column(column);
                for (size_t i = i0; i < i1; ++i) {
                    const double v = y[i];
                    if (std::isfinite(v)) {
                        lo = std::min(lo, v);
                        hi = std::max(hi, v);
                    }
                }
            }
        }
        if (lo > hi) {
            lo = -1;
            hi = 1;
        } else if (hi - lo <= 1e-12 * std::max(1.0, std::fabs(hi))) {
            const double pad = lo != 0 ? std::fabs(lo) * 0.1 : 1.0; // a flat line sits in the middle
            lo -= pad;
            hi += pad;
        } else {
            const double pad = (hi - lo) * 0.06;
            lo -= pad;
            hi += pad;
        }
        f.y0 = lo;
        f.y1 = hi;
    }

    // Ticks, then the plot area left of the widest value label
    const QFontMetricsF fm(font());
    const double top = 10;
    const double bottom = fm.height() + 10;
    f.yStep = niceStep(f.y1 - f.y0, std::max(2, int((height() - top - bottom) / 46)));
    f.yTicks = ticksFor(f.y0, f.y1, f.yStep);
    double labelWidth = 0;
    for (double y : f.yTicks)
        labelWidth = std::max(labelWidth, fm.horizontalAdvance(tickLabel(y, f.yStep)));
    const double left = std::ceil(labelWidth) + 14;
    const double right = 16;
    f.plot = QRectF(left, top, std::max(10.0, width() - left - right), std::max(10.0, height() - top - bottom));
    f.xStep = niceStep(f.x1 - f.x0, std::max(2, int(f.plot.width() / 110)));
    f.xTicks = ticksFor(f.x0, f.x1, f.xStep);
    m_frame = f;
}

double PlotView::mapX(double x) const
{
    const Frame &f = m_frame;
    return f.plot.left() + (x - f.x0) / (f.x1 - f.x0) * f.plot.width();
}

double PlotView::mapY(double y) const
{
    const Frame &f = m_frame;
    return f.plot.bottom() - (y - f.y0) / (f.y1 - f.y0) * f.plot.height();
}

double PlotView::xAt(double px) const
{
    const Frame &f = m_frame;
    return f.x0 + (px - f.plot.left()) / f.plot.width() * (f.x1 - f.x0);
}

double PlotView::yAt(double py) const
{
    const Frame &f = m_frame;
    return f.y0 + (f.plot.bottom() - py) / f.plot.height() * (f.y1 - f.y0);
}

int PlotView::cursorNear(double px) const
{
    int best = -1;
    double bestDistance = 7; // pixels
    for (int k = 0; k < 2; ++k) {
        if (!m_placed[k])
            continue;
        const double d = std::fabs(mapX(m_cursor[k]) - px);
        if (d < bestDistance) {
            best = k;
            bestDistance = d;
        }
    }
    return best;
}

// ----------------------------------------------------------------------------- drawing

void PlotView::paintEvent(QPaintEvent *)
{
    layoutFrame();
    const Frame &f = m_frame;
    const Ink ink = inkFor(palette());
    const QFontMetricsF fm(font());
    QPainter p(this);
    p.fillRect(rect(), ink.surface);

    // Grid: solid hairlines one shade off the surface
    p.setPen(QPen(ink.grid, 1));
    for (double y : f.yTicks) {
        const double py = std::round(mapY(y)) + 0.5;
        p.drawLine(QPointF(f.plot.left(), py), QPointF(f.plot.right(), py));
    }
    for (double x : f.xTicks) {
        const double px = std::round(mapX(x)) + 0.5;
        p.drawLine(QPointF(px, f.plot.top()), QPointF(px, f.plot.bottom()));
    }
    p.setPen(QPen(ink.axis, 1));
    const double axisX = std::round(f.plot.left()) + 0.5;
    const double axisY = std::round(f.plot.bottom()) + 0.5;
    p.drawLine(QPointF(axisX, f.plot.top()), QPointF(axisX, axisY));
    p.drawLine(QPointF(axisX, axisY), QPointF(f.plot.right(), axisY));

    p.setPen(ink.text2);
    for (double y : f.yTicks)
        p.drawText(QRectF(0, mapY(y) - fm.height() / 2, f.plot.left() - 7, fm.height()),
                   Qt::AlignRight | Qt::AlignVCenter, tickLabel(y, f.yStep));
    for (double x : f.xTicks) {
        const QString label = tickLabel(x, f.xStep) + QStringLiteral(" s");
        const double w = fm.horizontalAdvance(label);
        const double lx = mapX(x) - w / 2;
        if (lx >= 0 && lx + w <= width())
            p.drawText(QRectF(lx, f.plot.bottom() + 4, w + 1, fm.height()), Qt::AlignCenter, label);
    }

    // Data, clipped to the plot area
    p.save();
    p.setClipRect(f.plot.adjusted(-1, -1, 1, 1));
    if (m_placed[0] && m_placed[1]) {
        QColor band = palette().color(QPalette::Highlight);
        band.setAlpha(ink.dark ? 40 : 26);
        const double a = mapX(m_cursor[0]);
        const double b = mapX(m_cursor[1]);
        p.fillRect(QRectF(QPointF(std::min(a, b), f.plot.top()), QPointF(std::max(a, b), f.plot.bottom())), band);
    }
    p.setRenderHint(QPainter::Antialiasing, true);
    for (int s = 0; s < m_series.size(); ++s)
        if (m_columns[size_t(s)] >= 0)
            drawSeries(p, m_columns[size_t(s)], plotSeriesColor(m_series[s].slot, ink.dark), ink.surface);

    // Cursors: a line each, a marker where it meets every series
    for (int k = 0; k < 2; ++k) {
        if (!m_placed[k])
            continue;
        p.setRenderHint(QPainter::Antialiasing, false);
        p.setPen(QPen(ink.text, 1));
        const double px = std::round(mapX(m_cursor[k])) + 0.5;
        p.drawLine(QPointF(px, f.plot.top()), QPointF(px, f.plot.bottom()));
        p.setRenderHint(QPainter::Antialiasing, true);
        if (!m_history.empty())
            drawMarkers(p, m_history.nearest(m_cursor[k]), ink.surface);
    }
    p.restore();

    // Cursor tags at the top of their lines
    for (int k = 0; k < 2; ++k) {
        if (!m_placed[k])
            continue;
        const double px = mapX(m_cursor[k]);
        if (px < f.plot.left() - 1 || px > f.plot.right() + 1)
            continue;
        const QString tag = QString::number(k + 1);
        const double w = fm.horizontalAdvance(tag) + 10;
        const QRectF box(std::round(px - w / 2), f.plot.top(), w, fm.height() + 2);
        p.setRenderHint(QPainter::Antialiasing, true);
        p.setPen(Qt::NoPen);
        p.setBrush(ink.text);
        p.drawRoundedRect(box, 3, 3);
        p.setPen(ink.surface);
        p.drawText(box, Qt::AlignCenter, tag);
    }

    // Empty states
    QString message;
    if (m_series.isEmpty())
        message = QStringLiteral("Grafikte gösterilecek değişken yok: tablodaki 'Grafik' kutusunu işaretleyin.");
    else if (m_history.empty())
        message = QStringLiteral("Log başlatıldığında işaretli değişkenler burada çizilir.");
    if (!message.isEmpty()) {
        p.setPen(ink.text2);
        p.drawText(f.plot, Qt::AlignCenter | Qt::TextWordWrap, message);
        return;
    }
    drawHover(p);
}

void PlotView::drawSeries(QPainter &p, int column, const QColor &color, const QColor &surface) const
{
    const Frame &f = m_frame;
    const rtm::History &h = m_history;
    if (h.empty())
        return;
    // One sample beyond each edge, so that the line runs to the border
    size_t i0 = h.lowerBound(f.x0);
    if (i0 > 0)
        --i0;
    size_t i1 = h.upperBound(f.x1);
    if (i1 < h.size())
        ++i1;
    if (i1 <= i0)
        return;
    const std::vector<double> &t = h.times();
    const std::vector<double> &y = h.column(column);
    const size_t count = i1 - i0;
    const double width = std::max(1.0, f.plot.width());

    p.setPen(QPen(color, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    Polyline line(&p);
    if (count <= size_t(width) * 2) {
        for (size_t i = i0; i < i1; ++i) {
            if (std::isfinite(y[i]))
                line.add(mapX(t[i]), mapY(y[i]));
            else
                line.flush();
        }
        line.flush();
        // Zoomed in far enough to tell the samples apart: mark each one
        const double spacing = count > 1 ? (t[i1 - 1] - t[i0]) / (f.x1 - f.x0) * width / double(count - 1) : width;
        if (spacing >= 14) {
            for (size_t i = i0; i < i1; ++i)
                if (std::isfinite(y[i]))
                    drawMarker(p, QPointF(mapX(t[i]), mapY(y[i])), color, surface);
        }
        return;
    }

    // More samples than pixels: per pixel column keep the first, the lowest, the highest and the
    // last sample, so that no peak is lost.
    const double scale = width / (f.x1 - f.x0);
    long long current = LLONG_MIN;
    double first = 0, last = 0, low = 0, high = 0;
    size_t lowAt = 0, highAt = 0;
    auto emitColumn = [&] {
        if (current == LLONG_MIN)
            return;
        const double px = f.plot.left() + double(current) + 0.5;
        line.add(px, mapY(first));
        if (lowAt < highAt) {
            line.add(px, mapY(low));
            line.add(px, mapY(high));
        } else {
            line.add(px, mapY(high));
            line.add(px, mapY(low));
        }
        line.add(px, mapY(last));
    };
    for (size_t i = i0; i < i1; ++i) {
        const double v = y[i];
        if (!std::isfinite(v)) {
            emitColumn();
            current = LLONG_MIN;
            line.flush();
            continue;
        }
        const long long col = (long long)std::floor(std::clamp((t[i] - f.x0) * scale, -1e6, 1e6));
        if (col != current) {
            emitColumn();
            current = col;
            first = last = low = high = v;
            lowAt = highAt = i;
        } else {
            last = v;
            if (v < low) {
                low = v;
                lowAt = i;
            }
            if (v > high) {
                high = v;
                highAt = i;
            }
        }
    }
    emitColumn();
}

void PlotView::drawMarkers(QPainter &p, size_t index, const QColor &surface) const
{
    if (index >= m_history.size())
        return;
    const bool dark = plotDarkTheme(palette());
    const double x = mapX(m_history.time(index));
    for (int s = 0; s < m_series.size(); ++s) {
        const int column = m_columns[size_t(s)];
        if (column < 0)
            continue;
        const double v = m_history.value(column, index);
        if (std::isfinite(v))
            drawMarker(p, QPointF(x, mapY(v)), plotSeriesColor(m_series[s].slot, dark), surface);
    }
}

void PlotView::drawHover(QPainter &p) const
{
    const Frame &f = m_frame;
    if (!m_hover || m_drag >= 0 || m_panning || !f.plot.contains(m_mouse) || m_history.empty())
        return;
    const size_t index = m_history.nearest(xAt(m_mouse.x()));
    const double t = m_history.time(index);
    const double px = std::round(mapX(t)) + 0.5;
    if (px < f.plot.left() || px > f.plot.right())
        return;
    const Ink ink = inkFor(palette());

    // Crosshair on the nearest sample
    p.save();
    p.setClipRect(f.plot.adjusted(-1, -1, 1, 1));
    p.setRenderHint(QPainter::Antialiasing, false);
    p.setPen(QPen(ink.axis, 1));
    p.drawLine(QPointF(px, f.plot.top()), QPointF(px, f.plot.bottom()));
    p.setRenderHint(QPainter::Antialiasing, true);
    drawMarkers(p, index, ink.surface);
    p.restore();

    // Read-out box: time, then every drawn variable with its color swatch
    struct Line {
        QColor swatch;
        QString text;
    };
    std::vector<Line> lines;
    lines.push_back({QColor(), QStringLiteral("t = %1 s").arg(QString::number(t, 'f', 6))});
    for (int s = 0; s < m_series.size(); ++s) {
        const int column = m_columns[size_t(s)];
        if (column < 0)
            continue;
        lines.push_back({plotSeriesColor(m_series[s].slot, ink.dark),
                         QStringLiteral("%1:  %2").arg(m_series[s].path,
                                                       plotValueText(m_leaves[size_t(column)],
                                                                     m_history.value(column, index)))});
    }
    const QFontMetricsF fm(font());
    const double lineHeight = fm.height() + 2;
    const double swatch = 10;
    double textWidth = 0;
    for (const Line &line : lines)
        textWidth = std::max(textWidth, fm.horizontalAdvance(line.text) + (line.swatch.isValid() ? swatch + 6 : 0));
    const double w = textWidth + 16;
    const double h = lines.size() * lineHeight + 10;
    double x = m_mouse.x() + 16;
    double y = m_mouse.y() + 16;
    if (x + w > width() - 2)
        x = m_mouse.x() - 16 - w;
    if (y + h > height() - 2)
        y = std::max(2.0, height() - 2 - h);
    x = std::max(2.0, x);
    const QRectF box(x, y, w, h);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setPen(QPen(ink.axis, 1));
    p.setBrush(ink.surface);
    p.drawRoundedRect(box, 4, 4);
    double ly = y + 5;
    for (const Line &line : lines) {
        double lx = x + 8;
        if (line.swatch.isValid()) {
            p.setPen(Qt::NoPen);
            p.setBrush(line.swatch);
            p.drawRoundedRect(QRectF(lx, ly + (lineHeight - swatch) / 2, swatch, swatch), 2, 2);
            lx += swatch + 6;
        }
        p.setPen(ink.text);
        p.drawText(QRectF(lx, ly, w, lineHeight), Qt::AlignLeft | Qt::AlignVCenter, line.text);
        ly += lineHeight;
    }
}

// ------------------------------------------------------------------------------- mouse

void PlotView::mousePressEvent(QMouseEvent *event)
{
    layoutFrame();
    const QPointF pos = event->position();
    const Frame &f = m_frame;
    const bool pan = event->button() == Qt::MiddleButton
        || (event->button() == Qt::LeftButton && (event->modifiers() & Qt::ControlModifier));
    if (pan) {
        m_panning = true;
        m_panStart = pos;
        m_panX0 = f.x0;
        m_panX1 = f.x1;
        m_panY0 = f.y0;
        m_panY1 = f.y1;
        m_viewX0 = f.x0;
        m_viewX1 = f.x1;
        if (m_follow) {
            m_follow = false;
            emit viewChanged();
        }
        setCursor(Qt::ClosedHandCursor);
        return;
    }
    if (event->button() != Qt::LeftButton && event->button() != Qt::RightButton)
        return;
    if (!f.plot.adjusted(-8, -8, 8, 8).contains(pos))
        return;
    int k = cursorNear(pos.x());
    if (k < 0)
        k = event->button() == Qt::LeftButton ? 0 : 1;
    m_drag = k;
    placeCursor(k, xAt(std::clamp(pos.x(), f.plot.left(), f.plot.right())));
    update();
}

void PlotView::mouseMoveEvent(QMouseEvent *event)
{
    m_mouse = event->position();
    m_hover = true;
    if (m_drag >= 0) {
        layoutFrame();
        placeCursor(m_drag, xAt(std::clamp(m_mouse.x(), m_frame.plot.left(), m_frame.plot.right())));
    } else if (m_panning) {
        const QRectF &plot = m_frame.plot;
        const double dt = (m_mouse.x() - m_panStart.x()) / plot.width() * (m_panX1 - m_panX0);
        m_viewX0 = m_panX0 - dt;
        m_viewX1 = m_panX1 - dt;
        if (!m_autoY) {
            const double dv = (m_mouse.y() - m_panStart.y()) / plot.height() * (m_panY1 - m_panY0);
            m_viewY0 = m_panY0 + dv;
            m_viewY1 = m_panY1 + dv;
        }
    }
    update();
}

void PlotView::mouseReleaseEvent(QMouseEvent *)
{
    m_drag = -1;
    if (m_panning) {
        m_panning = false;
        unsetCursor();
    }
    update();
}

void PlotView::wheelEvent(QWheelEvent *event)
{
    const double steps = event->angleDelta().y() / 120.0;
    if (steps == 0) {
        event->ignore();
        return;
    }
    layoutFrame();
    const Frame &f = m_frame;
    const QPointF pos = event->position();
    const double factor = std::pow(0.8, steps); // < 1 zooms in
    if (event->modifiers() & Qt::ControlModifier) {
        const double c = yAt(std::clamp(pos.y(), f.plot.top(), f.plot.bottom()));
        const double y0 = c - (c - f.y0) * factor;
        const double y1 = c + (f.y1 - c) * factor;
        if (y1 - y0 > 1e-12 * std::max(1.0, std::fabs(c)) && y1 - y0 < 1e18) {
            m_viewY0 = y0;
            m_viewY1 = y1;
            if (m_autoY) {
                m_autoY = false;
                emit viewChanged();
            }
        }
    } else {
        const double c = xAt(std::clamp(pos.x(), f.plot.left(), f.plot.right()));
        const double x0 = c - (c - f.x0) * factor;
        const double x1 = c + (f.x1 - c) * factor;
        if (x1 - x0 > 1e-6 && x1 - x0 < 1e7) {
            m_viewX0 = x0;
            m_viewX1 = x1;
            if (m_follow) {
                m_follow = false;
                emit viewChanged();
            }
        }
    }
    event->accept();
    update();
}

void PlotView::leaveEvent(QEvent *)
{
    m_hover = false;
    update();
}
