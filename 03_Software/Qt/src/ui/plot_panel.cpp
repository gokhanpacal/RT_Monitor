#include "ui/plot_panel.h"

#include "ui/plot_view.h"

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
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
    const std::pair<const char *, double> windows[] = {{"1 s", 1},    {"2 s", 2},     {"5 s", 5},
                                                       {"10 s", 10},  {"30 s", 30},   {"1 dk", 60},
                                                       {"5 dk", 300}, {"Tümü", 0.0}};
    for (const auto &[label, seconds] : windows)
        m_windowCombo->addItem(QString::fromUtf8(label), QVariant(seconds));
    m_windowCombo->setCurrentIndex(m_windowCombo->findData(QVariant(10.0)));
    m_windowCombo->setToolTip(QStringLiteral("Takip açıkken gösterilen zaman aralığı"));
    m_followBox = new QCheckBox(QStringLiteral("Takip"));
    m_followBox->setToolTip(QStringLiteral("Son örnekleri göster: log sırasında grafik kayar.\n"
                                           "Yakınlaştırınca ya da kaydırınca kapanır."));
    m_autoYBox = new QCheckBox(QStringLiteral("Oto Y"));
    m_autoYBox->setToolTip(QStringLiteral("Y eksenini görünen değerlere göre ölçekle"));
    m_resetButton = new QPushButton(QStringLiteral("Görünümü Sıfırla"));
    m_resetButton->setToolTip(QStringLiteral("Takip ve Oto Y'yi yeniden açar"));
    m_clearButton = new QPushButton(QStringLiteral("İmleçleri Kaldır"));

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
    m_readout->setHorizontalHeaderLabels(
        {QStringLiteral("Değişken"), QStringLiteral("İmleç 1"), QStringLiteral("İmleç 2"), QStringLiteral("Δ (2 − 1)")});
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
    auto *hint = new QLabel(QStringLiteral(
        "Sol tık: İmleç 1  ·  Sağ tık: İmleç 2  ·  imleci sürükleyerek taşıyın\n"
        "Tekerlek: zamanı yakınlaştır  ·  Ctrl+Tekerlek: Y'yi yakınlaştır\n"
        "Orta tuş ya da Ctrl+sol tuş ile sürükle: kaydır"));
    hint->setWordWrap(true);
    hint->setForegroundRole(QPalette::PlaceholderText);

    auto *side = new QWidget;
    auto *sideLayout = new QVBoxLayout(side);
    sideLayout->setContentsMargins(0, 0, 0, 0);
    sideLayout->addWidget(m_readout, 1);
    sideLayout->addWidget(m_delta);
    sideLayout->addWidget(hint);

    m_split = new QSplitter(Qt::Horizontal);
    m_split->addWidget(m_view);
    m_split->addWidget(side);
    m_split->setStretchFactor(0, 1);
    m_split->setCollapsible(0, false);
    m_split->setSizes({800, 480});

    auto *bar = new QHBoxLayout;
    bar->addWidget(new QLabel(QStringLiteral("<b>Grafik</b>")));
    bar->addSpacing(12);
    bar->addWidget(new QLabel(QStringLiteral("Pencere:")));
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
    syncControls();
    refreshReadout();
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

    setCellText(m_readout, 0, RName, QStringLiteral("Zaman (s)"));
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
            name->setToolTip(series[s].path + QStringLiteral("\nBu değişken son logda yok"));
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
        m_delta->setText(QStringLiteral("Δt için iki imleci de yerleştirin."));
    else if (dt == 0)
        m_delta->setText(QStringLiteral("Δt = 0"));
    else
        m_delta->setText(QStringLiteral("Δt = %1   ·   1/Δt = %2 Hz")
                             .arg(durationText(dt), QString::number(1.0 / std::fabs(dt), 'g', 6)));
}
