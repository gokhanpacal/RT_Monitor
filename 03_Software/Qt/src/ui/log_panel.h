#pragma once

// Bottom panel: probe selection, sampling period, log folder, CSV format, start/stop.

#include "core/sampler.h"

#include <QGroupBox>

class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QSettings;
class QSpinBox;

QString defaultLogDir();

class LogPanel : public QGroupBox {
    Q_OBJECT

public:
    explicit LogPanel(bool includeSim, QWidget *parent = nullptr);

    QString probeId() const;
    QString target() const;
    int swdHz() const;
    double periodS() const;
    QString logDir() const;
    rtm::CsvStyle csvStyle() const;

    // running: a log is active. busy: an ELF is loading.
    void setState(bool running, bool busy);
    void setStopping();
    void refreshProbes(const QString &preferred = QString());

    void restore(QSettings &s);
    void save(QSettings &s) const;

    QComboBox *probeCombo() const { return m_probe; }
    QPushButton *startButton() const { return m_start; }
    QDoubleSpinBox *periodSpin() const { return m_period; }
    QComboBox *csvCombo() const { return m_csv; }

protected:
    void changeEvent(QEvent *event) override;

signals:
    void startStopClicked();
    // Problems found while listing probes (missing driver...).
    void probeWarnings(const QStringList &warnings);

private:
    void retranslateUi();
    static QString noProbeText();
    void updateRateLabel();
    void chooseDir();

    bool m_includeSim;
    bool m_running = false;
    QComboBox *m_probe;
    QPushButton *m_refresh;
    QLineEdit *m_target;
    QSpinBox *m_swd;
    QDoubleSpinBox *m_period;
    QLabel *m_rate;
    QLineEdit *m_dir;
    QPushButton *m_dirButton;
    QComboBox *m_csv;
    QPushButton *m_start;
    QLabel *m_probeLabel;
    QLabel *m_targetLabel;
    QLabel *m_periodLabel;
    QLabel *m_dirLabel;
};
