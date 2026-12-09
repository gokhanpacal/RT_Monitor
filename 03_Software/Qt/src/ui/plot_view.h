#pragma once

// Time plot of the logged variables, drawn with QPainter: follows the newest samples while logging,
// zooms and pans with the mouse, and has two measurement cursors and a hover read-out.
//
// Mouse: left click / drag = cursor 1, right click / drag = cursor 2 (a click next to a cursor grabs
// that one), wheel = zoom time, Ctrl+wheel = zoom Y, middle drag or Ctrl+left drag = pan.

#include "core/history.h"
#include "core/symbols.h"

#include <QColor>
#include <QList>
#include <QPointF>
#include <QRectF>
#include <QWidget>

#include <vector>

class QPainter;

// At most this many variables are drawn at once: one fixed color each, never reused.
constexpr int MAX_PLOT_SERIES = 8;

// Color of a series slot (0 .. MAX_PLOT_SERIES-1) on the light or the dark theme.
QColor plotSeriesColor(int slot, bool dark);
bool plotDarkTheme(const QPalette &palette);
// A plotted value as the watch table shows it (enum names, hex pointers...), and a difference of two.
QString plotValueText(const rtm::Leaf &leaf, double value);
QString plotDeltaText(const rtm::Leaf &leaf, double delta);

struct PlotSeries {
    QString path;
    int slot = 0; // color slot
};

class PlotView : public QWidget {
    Q_OBJECT

public:
    explicit PlotView(QWidget *parent = nullptr);

    // A new log: the columns are `leaves` (in sampler order); samples and cursors are cleared.
    void reset(const std::vector<rtm::Leaf> &leaves);
    // Samples as Sampler::takeSamples() returns them.
    void append(const std::vector<double> &times, const std::vector<double> &values);
    const rtm::History &history() const { return m_history; }
    const std::vector<rtm::Leaf> &leaves() const { return m_leaves; }

    // The variables to draw, by path. A path that is not a column of the current log is skipped.
    void setSeries(const QList<PlotSeries> &series);
    const QList<PlotSeries> &series() const { return m_series; }
    int seriesColumn(int index) const { return m_columns[size_t(index)]; } // -1: not in this log

    // Follow: show the newest `window` seconds (0 = all samples). Zooming or panning turns it off.
    bool follow() const { return m_follow; }
    void setFollow(bool on);
    double window() const { return m_window; }
    void setWindow(double seconds); // also turns follow on
    bool autoY() const { return m_autoY; }
    void setAutoY(bool on);
    void resetView(); // follow + auto Y
    // The ranges shown, as last laid out (x in seconds).
    double xMin() const { return m_frame.x0; }
    double xMax() const { return m_frame.x1; }
    double yMin() const { return m_frame.y0; }
    double yMax() const { return m_frame.y1; }
    QRectF plotArea() const { return m_frame.plot; }
    void layoutFrame() const; // recomputes the ranges and the plot area

    // Cursor k (0 or 1) is a time; when there are samples it snaps to the nearest one.
    bool isCursorPlaced(int k) const { return m_placed[k]; }
    double cursorTime(int k) const { return m_cursor[k]; }
    void placeCursor(int k, double t);
    void clearCursors();

signals:
    void viewChanged(); // follow / auto Y changed by the mouse or by reset()
    void cursorsChanged();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    struct Frame {
        double x0 = 0, x1 = 10, y0 = -1, y1 = 1;
        double xStep = 1, yStep = 1;
        std::vector<double> xTicks, yTicks;
        QRectF plot;
    };

    void updateColumns();
    void freezeX();
    void freezeY();
    double mapX(double x) const;
    double mapY(double y) const;
    double xAt(double px) const;
    double yAt(double py) const;
    int cursorNear(double px) const;
    void drawSeries(QPainter &p, int column, const QColor &color, const QColor &surface) const;
    void drawMarkers(QPainter &p, size_t index, const QColor &surface) const;
    void drawHover(QPainter &p) const;

    rtm::History m_history;
    std::vector<rtm::Leaf> m_leaves;
    QList<PlotSeries> m_series;
    std::vector<int> m_columns; // column of each series in m_history, -1 if none

    bool m_follow = true;
    double m_window = 10.0;
    bool m_autoY = true;
    double m_viewX0 = 0, m_viewX1 = 10; // used when not following
    double m_viewY0 = -1, m_viewY1 = 1; // used without auto Y

    bool m_placed[2] = {false, false};
    double m_cursor[2] = {0.0, 0.0};

    int m_drag = -1; // cursor being dragged
    bool m_panning = false;
    QPointF m_panStart;
    double m_panX0 = 0, m_panX1 = 0, m_panY0 = 0, m_panY1 = 0;
    bool m_hover = false;
    QPointF m_mouse;

    mutable Frame m_frame;
};
