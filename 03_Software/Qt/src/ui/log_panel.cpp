#include "ui/log_panel.h"

#include "core/probe.h"

#include <QComboBox>
#include <QDir>
#include <QDoubleSpinBox>
#include <QEvent>
#include <QFileDialog>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSettings>
#include <QSpinBox>
#include <QStandardPaths>

QString defaultLogDir()
{
    QString docs = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    if (docs.isEmpty())
        docs = QDir::homePath() + QStringLiteral("/Documents");
    return QDir::toNativeSeparators(docs + QStringLiteral("/RT_Monitor_Logs"));
}

LogPanel::LogPanel(bool includeSim, QWidget *parent)
    : QGroupBox(parent), m_includeSim(includeSim)
{
    m_probe = new QComboBox;
    m_probe->setMinimumWidth(320);
    m_refresh = new QPushButton;
    connect(m_refresh, &QPushButton::clicked, this, [this] { refreshProbes(); });

    m_target = new QLineEdit(QStringLiteral("cortex_m"));

    m_swd = new QSpinBox;
    m_swd->setRange(100, 24000);
    m_swd->setSingleStep(500);
    m_swd->setValue(4000);
    m_swd->setSuffix(QStringLiteral(" kHz"));

    m_period = new QDoubleSpinBox;
    m_period->setRange(1, 60000);
    m_period->setDecimals(0);
    m_period->setValue(10);
    m_period->setSuffix(QStringLiteral(" ms"));
    m_rate = new QLabel;
    connect(m_period, qOverload<double>(&QDoubleSpinBox::valueChanged), this, &LogPanel::updateRateLabel);

    m_dir = new QLineEdit(defaultLogDir());
    m_dirButton = new QPushButton(QStringLiteral("…"));
    m_dirButton->setFixedWidth(30);
    connect(m_dirButton, &QPushButton::clicked, this, &LogPanel::chooseDir);

    // Only the labels are translated: the CSV itself is the same in every language.
    m_csv = new QComboBox;
    m_csv->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    m_csv->addItem(QString(), int(rtm::CsvStyle::Standard));
    m_csv->addItem(QString(), int(rtm::CsvStyle::ExcelTr));

    m_start = new QPushButton;
    m_start->setMinimumHeight(44);
    QFont bold = m_start->font();
    bold.setBold(true);
    bold.setPointSize(bold.pointSize() + 1);
    m_start->setFont(bold);
    connect(m_start, &QPushButton::clicked, this, &LogPanel::startStopClicked);

    m_probeLabel = new QLabel;
    m_targetLabel = new QLabel;
    m_periodLabel = new QLabel;
    m_dirLabel = new QLabel;

    auto *grid = new QGridLayout(this);
    auto *probeRow = new QHBoxLayout;
    probeRow->addWidget(m_probe, 1);
    probeRow->addWidget(m_refresh);
    grid->addWidget(m_probeLabel, 0, 0);
    grid->addLayout(probeRow, 0, 1, 1, 4);
    grid->addWidget(m_targetLabel, 0, 5);
    grid->addWidget(m_target, 0, 6);
    grid->addWidget(new QLabel(QStringLiteral("SWD:")), 0, 7);
    grid->addWidget(m_swd, 0, 8);
    grid->addWidget(m_periodLabel, 1, 0);
    grid->addWidget(m_period, 1, 1);
    grid->addWidget(m_rate, 1, 2);
    grid->addWidget(m_dirLabel, 1, 3, Qt::AlignRight);
    grid->addWidget(m_dir, 1, 4, 1, 3);
    grid->addWidget(m_dirButton, 1, 7);
    grid->addWidget(m_csv, 1, 8);
    grid->addWidget(m_start, 0, 9, 2, 1);
    grid->setColumnStretch(1, 1);
    grid->setColumnStretch(4, 1);
    grid->setColumnMinimumWidth(9, 170);

    retranslateUi();
    updateRateLabel();
    setState(false, false);
}

void LogPanel::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        retranslateUi();
    QGroupBox::changeEvent(event);
}

void LogPanel::retranslateUi()
{
    setTitle(tr("Connection and Log"));
    m_refresh->setText(tr("Refresh"));
    m_refresh->setToolTip(tr("Search for connected probes again"));
    m_target->setToolTip(tr("J-Link only: device name (e.g. STM32F407VG, STM32G474RE).\n"
                            "'cortex_m' connects as a generic Cortex-M.\n"
                            "ST-Link and CMSIS-DAP do not use this field."));
    m_probeLabel->setText(tr("Probe:"));
    m_targetLabel->setText(tr("Target:"));
    m_periodLabel->setText(tr("Period:"));
    m_dirLabel->setText(tr("Log folder:"));
    m_csv->setItemText(m_csv->findData(int(rtm::CsvStyle::Standard)), tr("Standard  ( ,  and  . )"));
    m_csv->setItemText(m_csv->findData(int(rtm::CsvStyle::ExcelTr)), tr("Excel TR  ( ;  and  , )"));
    m_start->setText(m_running ? tr("■  Stop Logging") : tr("▶  Start Logging"));
    // Probe names come from the probes; only the simulation and the "none found" entries are ours.
    for (int i = 0; i < m_probe->count(); ++i) {
        const QString id = m_probe->itemData(i).toString();
        if (id == rtm::SIM_ID)
            m_probe->setItemText(i, rtm::simProbeDescription());
        else if (id.isEmpty())
            m_probe->setItemText(i, noProbeText());
    }
}

QString LogPanel::noProbeText()
{
    return tr("No probe found — is an ST-Link / J-Link / CMSIS-DAP plugged in?");
}

QString LogPanel::probeId() const
{
    return m_probe->currentData().toString();
}

QString LogPanel::target() const
{
    const QString t = m_target->text().trimmed();
    return t.isEmpty() ? QStringLiteral("cortex_m") : t;
}

int LogPanel::swdHz() const
{
    return m_swd->value() * 1000;
}

double LogPanel::periodS() const
{
    return m_period->value() / 1000.0;
}

QString LogPanel::logDir() const
{
    const QString d = m_dir->text().trimmed();
    return d.isEmpty() ? defaultLogDir() : d;
}

rtm::CsvStyle LogPanel::csvStyle() const
{
    return rtm::CsvStyle(m_csv->currentData().toInt());
}

void LogPanel::setState(bool running, bool busy)
{
    const bool idle = !running && !busy;
    for (QWidget *w : {static_cast<QWidget *>(m_probe), static_cast<QWidget *>(m_refresh),
                       static_cast<QWidget *>(m_target), static_cast<QWidget *>(m_swd),
                       static_cast<QWidget *>(m_period), static_cast<QWidget *>(m_dir),
                       static_cast<QWidget *>(m_dirButton), static_cast<QWidget *>(m_csv)})
        w->setEnabled(idle);
    m_start->setEnabled(!busy);
    m_running = running;
    m_start->setText(running ? tr("■  Stop Logging") : tr("▶  Start Logging"));
}

void LogPanel::setStopping()
{
    m_start->setEnabled(false);
}

void LogPanel::refreshProbes(const QString &preferred)
{
    QString previous = probeId();
    if (previous.isEmpty())
        previous = preferred;
    m_probe->clear();
    QStringList warnings;
    const std::vector<rtm::ProbeInfo> probes = rtm::listProbes(m_includeSim, &warnings);
    for (const rtm::ProbeInfo &p : probes)
        m_probe->addItem(p.description, p.uniqueId);
    if (probes.empty())
        m_probe->addItem(noProbeText(), QString());
    const int index = previous.isEmpty() ? -1 : m_probe->findData(previous);
    if (index >= 0)
        m_probe->setCurrentIndex(index);
    if (!warnings.isEmpty())
        emit probeWarnings(warnings);
}

void LogPanel::restore(QSettings &s)
{
    m_target->setText(s.value(QStringLiteral("target"), QStringLiteral("cortex_m")).toString());
    m_swd->setValue(s.value(QStringLiteral("swd_khz"), 4000).toInt());
    m_period->setValue(s.value(QStringLiteral("period_ms"), 10.0).toDouble());
    m_dir->setText(s.value(QStringLiteral("log_dir"), defaultLogDir()).toString());
    const int index = m_csv->findData(s.value(QStringLiteral("csv_style"), int(rtm::CsvStyle::Standard)).toInt());
    m_csv->setCurrentIndex(std::max(index, 0));
}

void LogPanel::save(QSettings &s) const
{
    s.setValue(QStringLiteral("target"), target());
    s.setValue(QStringLiteral("swd_khz"), m_swd->value());
    s.setValue(QStringLiteral("period_ms"), m_period->value());
    s.setValue(QStringLiteral("log_dir"), logDir());
    s.setValue(QStringLiteral("csv_style"), int(csvStyle()));
    if (!probeId().isEmpty())
        s.setValue(QStringLiteral("probe"), probeId());
}

void LogPanel::updateRateLabel()
{
    m_rate->setText(QStringLiteral("≈ %1 Hz").arg(QString::number(1000.0 / m_period->value(), 'g', 6)));
}

void LogPanel::chooseDir()
{
    const QString folder = QFileDialog::getExistingDirectory(this, tr("Choose the log folder"), m_dir->text());
    if (!folder.isEmpty())
        m_dir->setText(QDir::toNativeSeparators(folder));
}
