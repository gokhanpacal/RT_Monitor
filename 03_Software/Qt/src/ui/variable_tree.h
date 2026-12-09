#pragma once

// Left panel: searchable tree of the ELF's variables with check boxes on loggable ones.
// Children of structs and arrays are created only when their parent is expanded.

#include "core/symbols.h"

#include <QHash>
#include <QSet>
#include <QWidget>

class QLabel;
class QLineEdit;
class QTimer;
class QTreeWidget;
class QTreeWidgetItem;

class VariableTree : public QWidget {
    Q_OBJECT

public:
    explicit VariableTree(QWidget *parent = nullptr);

    void setSymbols(const rtm::ElfSymbols &symbols, const QStringList &checkedPaths);
    // Changes a check box without emitting toggled().
    void setChecked(const QString &path, bool checked);
    // The tree item of a loggable variable, if it has been created (parent expanded).
    QTreeWidgetItem *itemFor(const QString &path) const { return m_itemsByPath.value(path); }
    QTreeWidget *tree() const { return m_tree; }
    QLineEdit *searchBox() const { return m_search; }
    void applyFilter();

signals:
    void toggled(const rtm::VarNode &node, bool checked);

protected:
    void changeEvent(QEvent *event) override;

private:
    void retranslateUi();
    static QString notLoggableTip(const QString &path);
    static QString moreText(qint64 total);
    QTreeWidgetItem *makeItem(const rtm::VarNode &node);
    void onItemExpanded(QTreeWidgetItem *item);
    void onItemChanged(QTreeWidgetItem *item, int column);
    void onItemDoubleClicked(QTreeWidgetItem *item, int column);

    QLabel *m_title;
    QLineEdit *m_search;
    QTimer *m_searchTimer;
    QTreeWidget *m_tree;
    QHash<QString, QTreeWidgetItem *> m_itemsByPath;
    QSet<QString> m_checked;
    bool m_quiet = false; // true while the code (not the user) changes check boxes
};
