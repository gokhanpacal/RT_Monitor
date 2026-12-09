#pragma once

// Bottom panel: the plot of the variables ticked in the watch table, its view controls and the
// cursor read-out (value of every drawn variable at cursor 1, cursor 2 and their difference).

#include "core/symbols.h"

#include <QColor>
#include <QHash>
#include <QStringList>
#include <QWidget>

#include <vector>

class PlotView;
class QCheckBox;
class QComboBox;
class QLabel;
class QPushButton;
class QSettings;
class QSplitter;
class QTableWidget;

class PlotPanel : public QWidget {
    Q_OBJECT

public:
    explicit PlotPanel(QWidget *parent = nullptr);

    // A new log over these variables: the plot is cleared.
    void reset(const std::vector<rtm::Leaf> &leaves);
    void append(const std::vector<double> &times, const std::vector<double> &values);
    // The variables to draw, in table order (the first MAX_PLOT_SERIES). A variable keeps its color
    // for as long as it stays drawn.
    void setPlotted(const QStringList &paths);
    // Color of every drawn variable, for the current theme.
    QHash<QString, QColor> seriesColors() const;

    void restore(QSettings &settings);
    void save(QSettings &settings) const;

    PlotView *view() const { return m_view; }
    QTableWidget *readout() const { return m_readout; }
    QLabel *deltaLabel() const { return m_delta; }
    QCheckBox *followBox() const { return m_followBox; }
    QCheckBox *autoYBox() const { return m_autoYBox; }
    QComboBox *windowCombo() const { return m_windowCombo; }

protected:
    void changeEvent(QEvent *event) override;

private:
    void retranslateUi();
    void syncControls();
    void refreshReadout();

    QHash<QString, int> m_colorSlot; // drawn variable -> color slot

    PlotView *m_view;
    QComboBox *m_windowCombo;
    QCheckBox *m_followBox;
    QCheckBox *m_autoYBox;
    QPushButton *m_resetButton;
    QPushButton *m_clearButton;
    QTableWidget *m_readout;
    QLabel *m_delta;
    QLabel *m_hint;
    QLabel *m_title;
    QLabel *m_windowLabel;
    QSplitter *m_split;
};
