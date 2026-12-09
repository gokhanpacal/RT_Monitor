#include "ui/variable_tree.h"

#include <QEvent>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QTimer>
#include <QTreeWidget>
#include <QTreeWidgetItemIterator>
#include <QVBoxLayout>

using rtm::VarNode;

namespace {

enum Column { ColName, ColType, ColAddr, ColSize, ColFile, ColumnCount };

// Tree item that carries its variable.
class VarItem : public QTreeWidgetItem {
public:
    static constexpr int Type = QTreeWidgetItem::UserType + 1;
    explicit VarItem(VarNode n) : QTreeWidgetItem(Type), node(std::move(n)) {}
    VarNode node;
};

VarItem *varItem(QTreeWidgetItem *item)
{
    return item && item->type() == VarItem::Type ? static_cast<VarItem *>(item) : nullptr;
}

const QColor kGray(140, 140, 140);

} // namespace

VariableTree::VariableTree(QWidget *parent) : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    m_title = new QLabel;
    m_search = new QLineEdit;
    m_search->setClearButtonEnabled(true);
    m_searchTimer = new QTimer(this);
    m_searchTimer->setSingleShot(true);
    m_searchTimer->setInterval(150);
    connect(m_searchTimer, &QTimer::timeout, this, &VariableTree::applyFilter);
    connect(m_search, &QLineEdit::textChanged, m_searchTimer, qOverload<>(&QTimer::start));

    m_tree = new QTreeWidget;
    m_tree->setColumnCount(ColumnCount);
    m_tree->setUniformRowHeights(true);
    m_tree->setAlternatingRowColors(true);
    connect(m_tree, &QTreeWidget::itemExpanded, this, &VariableTree::onItemExpanded);
    connect(m_tree, &QTreeWidget::itemChanged, this, &VariableTree::onItemChanged);
    connect(m_tree, &QTreeWidget::itemDoubleClicked, this, &VariableTree::onItemDoubleClicked);
    QHeaderView *header = m_tree->header();
    header->resizeSection(ColName, 280);
    header->resizeSection(ColType, 170);
    header->resizeSection(ColAddr, 95);
    header->resizeSection(ColSize, 50);

    layout->addWidget(m_title);
    layout->addWidget(m_search);
    layout->addWidget(m_tree, 1);
    retranslateUi();
}

void VariableTree::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        retranslateUi();
    QWidget::changeEvent(event);
}

void VariableTree::retranslateUi()
{
    m_title->setText(tr("<b>ELF variables</b> — tick the ones to log"));
    m_search->setPlaceholderText(tr("Search variables…"));
    m_tree->setHeaderLabels({tr("Variable"), tr("Type"), tr("Address"), tr("Size"), tr("File")});
    // Rows already created keep their texts: update the few that are ours
    for (QTreeWidgetItemIterator it(m_tree); *it; ++it) {
        QTreeWidgetItem *item = *it;
        if (const VarItem *vi = varItem(item)) {
            if (!vi->node.toLeaf() && !vi->node.hasChildren())
                item->setToolTip(ColName, notLoggableTip(vi->node.path));
        } else if (const VarItem *parent = varItem(item->parent())) { // "first N elements" row
            item->setText(ColName, moreText(parent->node.arrayLength()));
        }
    }
}

QString VariableTree::notLoggableTip(const QString &path)
{
    return path + QLatin1Char('\n') + tr("This type cannot be logged");
}

QString VariableTree::moreText(qint64 total)
{
    return tr("… showing the first %1 elements (%2 in total)").arg(rtm::MAX_ARRAY_CHILDREN).arg(total);
}

void VariableTree::setSymbols(const rtm::ElfSymbols &symbols, const QStringList &checkedPaths)
{
    m_checked = QSet<QString>(checkedPaths.begin(), checkedPaths.end());
    m_quiet = true;
    m_tree->setUpdatesEnabled(false);
    m_tree->clear();
    m_itemsByPath.clear();
    QList<QTreeWidgetItem *> items;
    items.reserve(int(symbols.variables.size()));
    for (const VarNode &node : symbols.variables)
        items << makeItem(node);
    m_tree->addTopLevelItems(items);
    m_tree->setUpdatesEnabled(true);
    m_quiet = false;
    applyFilter();
}

void VariableTree::setChecked(const QString &path, bool checked)
{
    if (checked)
        m_checked.insert(path);
    else
        m_checked.remove(path);
    if (QTreeWidgetItem *item = m_itemsByPath.value(path)) {
        m_quiet = true;
        item->setCheckState(ColName, checked ? Qt::Checked : Qt::Unchecked);
        m_quiet = false;
    }
}

void VariableTree::applyFilter()
{
    const QString text = m_search->text().trimmed();
    for (int i = 0; i < m_tree->topLevelItemCount(); ++i) {
        QTreeWidgetItem *item = m_tree->topLevelItem(i);
        item->setHidden(!text.isEmpty() && !item->text(ColName).contains(text, Qt::CaseInsensitive));
    }
}

QTreeWidgetItem *VariableTree::makeItem(const VarNode &node)
{
    auto *item = new VarItem(node);
    item->setText(ColName, node.name);
    item->setText(ColType, node.typeLabel());
    item->setText(ColAddr, QStringLiteral("0x") + QString::number(node.address, 16).toUpper().rightJustified(8, QLatin1Char('0')));
    item->setText(ColSize, QString::number(node.size()));
    item->setText(ColFile, node.file);
    item->setToolTip(ColName, node.path);
    if (node.toLeaf()) {
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(ColName, m_checked.contains(node.path) ? Qt::Checked : Qt::Unchecked);
        m_itemsByPath.insert(node.path, item);
        return item;
    }
    // QTreeWidgetItem is user-checkable by default: only loggable rows may get a check box
    item->setFlags(item->flags() & ~Qt::ItemIsUserCheckable);
    if (node.hasChildren()) {
        item->setChildIndicatorPolicy(QTreeWidgetItem::ShowIndicator);
    } else {
        for (int col = 0; col < ColumnCount; ++col)
            item->setForeground(col, kGray);
        item->setToolTip(ColName, notLoggableTip(node.path));
    }
    return item;
}

void VariableTree::onItemExpanded(QTreeWidgetItem *item)
{
    VarItem *vi = varItem(item);
    if (!vi || item->childCount() > 0)
        return;
    m_quiet = true;
    QList<QTreeWidgetItem *> children;
    for (const VarNode &child : vi->node.children())
        children << makeItem(child);
    item->addChildren(children);
    const qint64 total = vi->node.arrayLength();
    if (total > rtm::MAX_ARRAY_CHILDREN) {
        auto *more = new QTreeWidgetItem({moreText(total)});
        more->setForeground(ColName, kGray);
        more->setFlags(Qt::NoItemFlags);
        item->addChild(more);
    }
    m_quiet = false;
}

void VariableTree::onItemDoubleClicked(QTreeWidgetItem *item, int)
{
    if (item->flags() & Qt::ItemIsUserCheckable)
        item->setCheckState(ColName, item->checkState(ColName) == Qt::Checked ? Qt::Unchecked : Qt::Checked);
}

void VariableTree::onItemChanged(QTreeWidgetItem *item, int column)
{
    if (column != ColName || m_quiet)
        return;
    VarItem *vi = varItem(item);
    if (!vi || !(item->flags() & Qt::ItemIsUserCheckable))
        return;
    const bool checked = item->checkState(ColName) == Qt::Checked;
    if (checked == m_checked.contains(vi->node.path))
        return;
    if (checked)
        m_checked.insert(vi->node.path);
    else
        m_checked.remove(vi->node.path);
    const VarNode node = vi->node; // the slot may rebuild the tree
    emit toggled(node, checked);
}
