#include "ui/watch_table.h"

#include <QEvent>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QSet>
#include <QTableWidget>
#include <QVBoxLayout>

#include <algorithm>

namespace {
enum Column { ColPlot, ColName, ColType, ColAddr, ColValue, ColumnCount };
}

WatchTable::WatchTable(QWidget *parent) : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    m_label = new QLabel;

    m_table = new QTableWidget(0, ColumnCount);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->verticalHeader()->setVisible(false);
    m_table->verticalHeader()->setDefaultSectionSize(24);
    m_table->setWordWrap(false);
    m_table->setAlternatingRowColors(true);
    QHeaderView *th = m_table->horizontalHeader();
    th->setSectionResizeMode(ColPlot, QHeaderView::ResizeToContents);
    th->setSectionResizeMode(ColName, QHeaderView::Stretch);
    th->setSectionResizeMode(ColType, QHeaderView::ResizeToContents);
    th->setSectionResizeMode(ColAddr, QHeaderView::ResizeToContents);
    th->setSectionResizeMode(ColValue, QHeaderView::Interactive);
    th->resizeSection(ColValue, 160);
    connect(m_table, &QTableWidget::itemChanged, this, [this](QTableWidgetItem *item) {
        if (m_updating || item->column() != ColPlot || item->row() >= m_paths.size())
            return;
        emit plotToggled(m_paths[item->row()], item->checkState() == Qt::Checked);
    });

    auto *buttons = new QHBoxLayout;
    m_btnRemove = new QPushButton;
    connect(m_btnRemove, &QPushButton::clicked, this, &WatchTable::removeSelected);
    m_btnClear = new QPushButton;
    connect(m_btnClear, &QPushButton::clicked, this, [this] { emit removeRequested(m_paths); });
    buttons->addWidget(m_btnRemove);
    buttons->addWidget(m_btnClear);
    buttons->addStretch(1);

    layout->addWidget(m_label);
    layout->addWidget(m_table, 1);
    layout->addLayout(buttons);
    setLeaves({});
    retranslateUi();
}

void WatchTable::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        retranslateUi();
    QWidget::changeEvent(event);
}

void WatchTable::retranslateUi()
{
    m_table->setHorizontalHeaderLabels({tr("Plot"), tr("Variable"), tr("Type"), tr("Address"), tr("Value")});
    m_table->horizontalHeaderItem(ColPlot)->setToolTip(tr("Ticked variables are drawn on the plot below"));
    m_btnRemove->setText(tr("Remove Selected"));
    m_btnClear->setText(tr("Remove All"));
    m_label->setText(tr("<b>Logged variables</b> (%1)").arg(m_paths.size()));
    const QString plotTip = tr("Show on plot");
    for (int row = 0; row < m_table->rowCount(); ++row)
        if (QTableWidgetItem *item = m_table->item(row, ColPlot))
            item->setToolTip(plotTip);
}

void WatchTable::setLeaves(const std::vector<rtm::Leaf> &leaves)
{
    m_updating = true;
    m_paths.clear();
    m_table->setRowCount(int(leaves.size()));
    QFont mono(QStringLiteral("Consolas"));
    for (int row = 0; row < int(leaves.size()); ++row) {
        const rtm::Leaf &leaf = leaves[size_t(row)];
        m_paths << leaf.path;
        auto *value = new QTableWidgetItem;
        value->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        value->setFont(mono);
        auto *plot = new QTableWidgetItem;
        plot->setFlags(Qt::ItemIsUserCheckable | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
        plot->setCheckState(Qt::Unchecked);
        plot->setToolTip(tr("Show on plot"));
        m_table->setItem(row, ColPlot, plot);
        m_table->setItem(row, ColName, new QTableWidgetItem(leaf.path));
        m_table->setItem(row, ColType, new QTableWidgetItem(leaf.typeName));
        m_table->setItem(row, ColAddr, new QTableWidgetItem(
            QStringLiteral("0x") + QString::number(leaf.address, 16).toUpper().rightJustified(8, QLatin1Char('0'))));
        m_table->setItem(row, ColValue, value);
    }
    m_label->setText(tr("<b>Logged variables</b> (%1)").arg(leaves.size()));
    m_updating = false;
}

void WatchTable::setPlotColors(const QHash<QString, QColor> &colors)
{
    m_updating = true;
    for (int row = 0; row < m_paths.size(); ++row) {
        QTableWidgetItem *item = m_table->item(row, ColPlot);
        const auto it = colors.constFind(m_paths[row]);
        const bool plotted = it != colors.constEnd();
        item->setCheckState(plotted ? Qt::Checked : Qt::Unchecked);
        item->setData(Qt::DecorationRole, plotted ? QVariant(it.value()) : QVariant());
    }
    m_updating = false;
}

bool WatchTable::isPlotted(int row) const
{
    const QTableWidgetItem *item = m_table->item(row, ColPlot);
    return item && item->checkState() == Qt::Checked;
}

void WatchTable::showValues(const std::vector<rtm::Leaf> &leaves, const std::vector<rtm::Value> &values)
{
    const size_t n = std::min(leaves.size(), values.size());
    for (size_t row = 0; row < n; ++row) {
        QTableWidgetItem *item = m_table->item(int(row), ColValue);
        if (item && !values[row].isEmpty()) {
            const QString text = leaves[row].format(values[row]);
            if (item->text() != text)
                item->setText(text);
        }
    }
}

QString WatchTable::valueText(int row) const
{
    QTableWidgetItem *item = m_table->item(row, ColValue);
    return item ? item->text() : QString();
}

void WatchTable::setEditable(bool editable)
{
    m_btnRemove->setEnabled(editable);
    m_btnClear->setEnabled(editable);
}

void WatchTable::removeSelected()
{
    QSet<int> rows;
    for (const QModelIndex &index : m_table->selectionModel()->selectedIndexes())
        rows.insert(index.row());
    QList<int> sorted(rows.begin(), rows.end());
    std::sort(sorted.begin(), sorted.end());
    QStringList paths;
    for (int row : sorted)
        if (row < m_paths.size())
            paths << m_paths[row];
    if (!paths.isEmpty())
        emit removeRequested(paths);
}
