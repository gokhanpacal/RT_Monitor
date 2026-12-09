#pragma once

// Right panel: the variables chosen for logging, with their live values. The first column ticks
// the variables drawn on the plot and shows their color.

#include "core/symbols.h"
#include "core/value.h"

#include <QColor>
#include <QHash>
#include <QStringList>
#include <QWidget>

class QLabel;
class QPushButton;
class QTableWidget;

class WatchTable : public QWidget {
    Q_OBJECT

public:
    explicit WatchTable(QWidget *parent = nullptr);

    void setLeaves(const std::vector<rtm::Leaf> &leaves);
    void showValues(const std::vector<rtm::Leaf> &leaves, const std::vector<rtm::Value> &values);
    QString valueText(int row) const;
    void setEditable(bool editable);
    // Ticks the plotted variables (the keys) and shows their colors; the others are unticked.
    void setPlotColors(const QHash<QString, QColor> &colors);
    bool isPlotted(int row) const;
    QTableWidget *table() const { return m_table; }

signals:
    void removeRequested(const QStringList &paths);
    void plotToggled(const QString &path, bool plotted);

protected:
    void changeEvent(QEvent *event) override;

private:
    void retranslateUi();
    void removeSelected();

    QStringList m_paths;
    bool m_updating = false;
    QLabel *m_label;
    QTableWidget *m_table;
    QPushButton *m_btnRemove;
    QPushButton *m_btnClear;
};
