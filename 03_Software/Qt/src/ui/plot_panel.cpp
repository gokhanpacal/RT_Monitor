#include "ui/plot_panel.h"

#include "ui/plot_view.h"

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QEvent>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QSettings>
#include <QSplitter>
#include <QTableWidget>
#include <QVBoxLayout>

#include <cmath>

namespace {

enum ReadoutColumn { RName, RCursor1, RCursor2, RDelta, ReadoutColumnCount };

const QString DASH = QStringLiteral("—");

QString durationText(double seconds)
{
    const double a = std::fabs(seconds);
    if (a < 1e-3)
        return QString::number(seconds * 1e6, 'f', 1) + QStringLiteral(" µs");
    if (a < 1)
        return QString::number(seconds * 1e3, 'f', 3) + QStringLiteral(" ms");
    return QString::number(seconds, 'f', 6) + QStringLiteral(" s");
}

void setCellText(QTableWidget *table, int row, int column, const QString &text)
{
    QTableWidgetItem *item = table->item(row, column);
    if (item->text() != text)
        item->setText(text);
}

} // namespace

PlotPanel::PlotPanel(QWidget *parent) : QWidget(parent)
{
    m_view = new PlotView;

    m_windowCombo = new QComboBox;
    m_windowCombo->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    for (double seconds : {1.0, 2.0, 5.0, 10.0, 30.0, 60.0, 300.0, 0.0}) // 0: all samples
        m_windowCombo->addItem(QString(), QVariant(seconds));
    m_windowCombo->setCurrentIndex(m_windowCombo->findData(QVariant(10.0)));
    m_followBox = new QCheckBox;
    m_autoYBox = new QCheckBox;
    m_resetButton = new QPushButton;
    m_clearButton = new QPushButton;

    connect(m_windowCombo, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int index) {
        m_view->setWindow(m_windowCombo->itemData(index).toDouble());
        syncControls();
    });
    connect(m_followBox, &QCheckBox::toggled, m_view, &PlotView::setFollow);
    connect(m_autoYBox, &QCheckBox::toggled, m_view, &PlotView::setAutoY);
    connect(m_resetButton, &QPushButton::clicked, m_view, &PlotView::resetView);
    connect(m_clearButton, &QPushButton::clicked, m_view, &PlotView::clearCursors);
    connect(m_view, &PlotView::viewChanged, this, &PlotPanel::syncControls);
    connect(m_view, &PlotView::cursorsChanged, this, &PlotPanel::refreshReadout);

    // Cursor read-out: also the legend of the plot (color swatch + name)
    m_readout = new QTableWidget(0, ReadoutColumnCount);
    m_readout->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_readout->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_readout->verticalHeader()->setVisible(false);
    m_readout->verticalHeader()->setDefaultSectionSize(22);
    m_readout->setWordWrap(false);
    m_readout->setAlternatingRowColors(true);
    QHeaderView *header = m_readout->horizontalHeader();
    header->setSectionResizeMode(RName, QHeaderView::Stretch);
    for (int c = RCursor1; c < ReadoutColumnCount; ++c) {
        header->setSectionResizeMode(c, QHeaderView::Interactive);
        header->resizeSection(c, 92);
    }
    m_delta = new QLabel;
    m_delta->setTextInteractionFlags(Qt::TextSelectableByMouse);
    m_hint = new QLabel;
    m_hint->setWordWrap(true);
    m_hint->setForegroundRole(QPalette::PlaceholderText);

    auto *side = new QWidget;
    auto *sideLayout = new QVBoxLayout(side);
    sideLayout->setContentsMargins(0, 0, 0, 0);
    sideLayout->addWidget(m_readout, 1);
    sideLayout->addWidget(m_delta);
    sideLayout->addWidget(m_hint);

    m_split = new QSplitter(Qt::Horizontal);
    m_split->addWidget(m_view);
    m_split->addWidget(side);
    m_split->setStretchFactor(0, 1);
    m_split->setCollapsible(0, false);
    m_split->setSizes({800, 480});

    m_title = new QLabel;
    m_windowLabel = new QLabel;
    auto *bar = new QHBoxLayout;
    bar->addWidget(m_title);
    bar->addSpacing(12);
    bar->addWidget(m_windowLabel);
    bar->addWidget(m_windowCombo);
    bar->addWidget(m_followBox);
    bar->addWidget(m_autoYBox);
    bar->addSpacing(12);
    bar->addWidget(m_resetButton);
    bar->addWidget(m_clearButton);
    bar->addStretch(1);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addLayout(bar);
    layout->addWidget(m_split, 1);

    m_view->setWindow(m_windowCombo->currentData().toDouble());
    retranslateUi();
    syncControls();
}

void PlotPanel::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        retranslateUi();
    QWidget::changeEvent(event);
}

void PlotPanel::retranslateUi()
{
    for (int i = 0; i < m_windowCombo->count(); ++i) {
        const double seconds = m_windowCombo->itemData(i).toDouble();
        const QString label = seconds == 0  ? tr("All")
            : seconds >= 60                 ? tr("%1 min").arg(seconds / 60)
                                            : QStringLiteral("%1 s").arg(seconds);
        m_windowCombo->setItemText(i, label);
    }
    m_windowCombo->setToolTip(tr("Time span shown while following"));
    m_followBox->setText(tr("Follow"));
    m_followBox->setToolTip(tr("Show the newest samples: the plot scrolls while logging.\n"
                               "Turns off when you zoom or pan."));
    m_autoYBox->setText(tr("Auto Y"));
    m_autoYBox->setToolTip(tr("Scale the Y axis to the visible values"));
    m_resetButton->setText(tr("Reset View"));
    m_resetButton->setToolTip(tr("Turns Follow and Auto Y back on"));
    m_clearButton->setText(tr("Clear Cursors"));
    m_readout->setHorizontalHeaderLabels(
        {tr("Variable"), tr("Cursor 1"), tr("Cursor 2"), QStringLiteral("Δ (2 − 1)")});
    m_hint->setText(tr("Left click: Cursor 1  ·  Right click: Cursor 2  ·  drag a cursor to move it\n"
                       "Wheel: zoom time  ·  Ctrl+Wheel: zoom Y\n"
                       "Drag with the middle button or Ctrl+left button: pan"));
    m_title->setText(QStringLiteral("<b>%1</b>").arg(tr("Plot").toHtmlEscaped()));
    m_windowLabel->setText(tr("Window:"));
    refreshReadout();
    m_view->update(); // its empty-state messages
}

void PlotPanel::reset(const std::vector<rtm::Leaf> &leaves)
{
    m_view->reset(leaves);
    refreshReadout();
}

void PlotPanel::append(const std::vector<double> &times, const std::vector<double> &values)
{
    m_view->append(times, values);
    if (m_view->isCursorPlaced(0) || m_view->isCursorPlaced(1))
        refreshReadout(); // old samples may have been dropped
}

void PlotPanel::setPlotted(const QStringList &paths)
{
    const QStringList drawn = paths.mid(0, MAX_PLOT_SERIES);
    // Variables already drawn keep their color; new ones take the first free slot.
    QHash<QString, int> slotOf;
    bool used[MAX_PLOT_SERIES] = {};
    for (const QString &path : drawn) {
        const auto it = m_colorSlot.constFind(path);
        if (it != m_colorSlot.constEnd()) {
            slotOf.insert(path, it.value());
            used[it.value()] = true;
        }
    }
    for (const QString &path : drawn) {
        if (slotOf.contains(path))
            continue;
        int slot = 0;
        while (slot < MAX_PLOT_SERIES - 1 && used[slot])
            ++slot;
        slotOf.insert(path, slot);
        used[slot] = true;
    }
    m_colorSlot = slotOf;

    QList<PlotSeries> series;
    for (const QString &path : drawn)
        series.append({path, m_colorSlot.value(path)});
    m_view->setSeries(series);
    refreshReadout();
}

QHash<QString, QColor> PlotPanel::seriesColors() const
{
    const bool dark = plotDarkTheme(QApplication::palette());
    QHash<QString, QColor> colors;
    for (auto it = m_colorSlot.constBegin(); it != m_colorSlot.constEnd(); ++it)
        colors.insert(it.key(), plotSeriesColor(it.value(), dark));
    return colors;
}

void PlotPanel::restore(QSettings &settings)
{
    const int index = m_windowCombo->findData(QVariant(settings.value(QStringLiteral("plot_window"), 10.0).toDouble()));
    if (index >= 0)
        m_windowCombo->setCurrentIndex(index);
    const QByteArray split = settings.value(QStringLiteral("plot_splitter")).toByteArray();
    if (!split.isEmpty())
        m_split->restoreState(split);
}

void PlotPanel::save(QSettings &settings) const
{
    settings.setValue(QStringLiteral("plot_window"), m_windowCombo->currentData().toDouble());
    settings.setValue(QStringLiteral("plot_splitter"), m_split->saveState());
}

void PlotPanel::syncControls()
{
    for (QCheckBox *box : {m_followBox, m_autoYBox}) {
        const bool on = box == m_followBox ? m_view->follow() : m_view->autoY();
        if (box->isChecked() != on) {
            box->blockSignals(true);
            box->setChecked(on);
            box->blockSignals(false);
        }
    }
}

void PlotPanel::refreshReadout()
{
    const QList<PlotSeries> &series = m_view->series();
    const rtm::History &history = m_view->history();
    const bool dark = plotDarkTheme(QApplication::palette());

    const int rows = 1 + int(series.size());
    if (m_readout->rowCount() != rows) {
        const QFont mono(QStringLiteral("Consolas"));
        const int old = m_readout->rowCount();
        m_readout->setRowCount(rows);
        for (int row = old; row < rows; ++row) {
            m_readout->setItem(row, RName, new QTableWidgetItem);
            for (int c = RCursor1; c < ReadoutColumnCount; ++c) {
                auto *item = new QTableWidgetItem;
                item->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
                item->setFont(mono);
                m_readout->setItem(row, c, item);
            }
        }
    }

    // The sample under each cursor
    bool placed[2] = {false, false};
    size_t index[2] = {0, 0};
    for (int k = 0; k < 2; ++k) {
        placed[k] = m_view->isCursorPlaced(k) && !history.empty();
        if (placed[k])
            index[k] = history.nearest(m_view->cursorTime(k));
    }
    const bool both = placed[0] && placed[1];

    setCellText(m_readout, 0, RName, tr("Time (s)"));
    for (int k = 0; k < 2; ++k)
        setCellText(m_readout, 0, RCursor1 + k, placed[k] ? QString::number(history.time(index[k]), 'f', 6) : DASH);
    const double dt = both ? history.time(index[1]) - history.time(index[0]) : 0.0;
    setCellText(m_readout, 0, RDelta, both ? QString::number(dt, 'f', 6) : DASH);

    for (int s = 0; s < series.size(); ++s) {
        const int row = s + 1;
        QTableWidgetItem *name = m_readout->item(row, RName);
        if (name->text() != series[s].path)
            name->setText(series[s].path);
        name->setToolTip(series[s].path);
        name->setData(Qt::DecorationRole, plotSeriesColor(series[s].slot, dark));
        const int column = m_view->seriesColumn(s);
        if (column < 0) {
            name->setToolTip(series[s].path + QLatin1Char('\n') + tr("This variable is not in the last log"));
            for (int c = RCursor1; c < ReadoutColumnCount; ++c)
                setCellText(m_readout, row, c, DASH);
            continue;
        }
        const rtm::Leaf &leaf = m_view->leaves()[size_t(column)];
        double v[2] = {0.0, 0.0};
        for (int k = 0; k < 2; ++k) {
            if (placed[k])
                v[k] = history.value(column, index[k]);
            setCellText(m_readout, row, RCursor1 + k, placed[k] ? plotValueText(leaf, v[k]) : DASH);
        }
        setCellText(m_readout, row, RDelta, both ? plotDeltaText(leaf, v[1] - v[0]) : DASH);
    }

    if (!both)
        m_delta->setText(tr("Place both cursors to measure Δt."));
    else if (dt == 0)
        m_delta->setText(QStringLiteral("Δt = 0"));
    else
        m_delta->setText(QStringLiteral("Δt = %1   ·   1/Δt = %2 Hz")
                             .arg(durationText(dt), QString::number(1.0 / std::fabs(dt), 'g', 6)));
}
