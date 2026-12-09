#include "ui/main_window.h"

#include "core/error.h"
#include "core/probe.h"
#include "ui/language.h"
#include "ui/log_panel.h"
#include "ui/plot_panel.h"
#include "ui/plot_view.h"
#include "ui/theme.h"
#include "ui/variable_tree.h"
#include "ui/watch_table.h"

#include <QCloseEvent>
#include <QComboBox>
#include <QDateTime>
#include <QDir>
#include <QEvent>
#include <QFileDialog>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSplitter>
#include <QStatusBar>
#include <QThread>
#include <QTimer>
#include <QVBoxLayout>

using rtm::Sampler;

MainWindow::MainWindow(bool sim, const QString &elfPath, QWidget *parent)
    : QMainWindow(parent),
      m_settings(QSettings::defaultFormat(), QSettings::UserScope, settingsOrganization(), settingsApplication())
{
    setWindowTitle(QStringLiteral("RT Monitor %1").arg(QLatin1String(RTM_VERSION)));
    resize(1280, 900);
    setUiLanguage(m_settings.value(languageSettingsKey()).toString()); // English when none is saved

    buildUi(sim);
    restoreSettings();
    m_logPanel->refreshProbes(m_settings.value(QStringLiteral("probe")).toString());

    m_uiTimer = new QTimer(this);
    m_uiTimer->setInterval(50); // also the plot's frame rate
    connect(m_uiTimer, &QTimer::timeout, this, &MainWindow::onUiTick);
    m_uiTimer->start();

    const QString startElf = elfPath.isEmpty() ? m_settings.value(QStringLiteral("elf_path")).toString() : elfPath;
    if (!startElf.isEmpty() && QFileInfo(startElf).isFile())
        loadElf(startElf, m_settings.value(QStringLiteral("watched")).toStringList());
}

MainWindow::~MainWindow()
{
    if (m_loader)
        m_loader->wait();
    if (m_sampler)
        m_sampler->stop(3.0);
}

// ---------------------------------------------------------------------------------- UI

void MainWindow::buildUi(bool sim)
{
    auto *central = new QWidget;
    auto *root = new QVBoxLayout(central);

    auto *top = new QHBoxLayout;
    m_btnOpen = new QPushButton;
    connect(m_btnOpen, &QPushButton::clicked, this, &MainWindow::chooseElf);
    m_btnReload = new QPushButton;
    connect(m_btnReload, &QPushButton::clicked, this, &MainWindow::reloadElf);
    m_elfLabel = new QLabel;
    m_elfLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    top->addWidget(m_btnOpen);
    top->addWidget(m_btnReload);
    top->addWidget(m_elfLabel, 1);
    m_themeCombo = new QComboBox;
    m_themeCombo->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    m_themeCombo->addItem(QString(), themeKey(Theme::Light));
    m_themeCombo->addItem(QString(), themeKey(Theme::Dark));
    connect(m_themeCombo, qOverload<int>(&QComboBox::currentIndexChanged), this, &MainWindow::onThemeChosen);
    top->addWidget(m_themeCombo);
    // Each language by its own name, so that it can be found from any other language
    m_languageCombo = new QComboBox;
    m_languageCombo->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    for (const UiLanguage &language : uiLanguages())
        m_languageCombo->addItem(language.nativeName, language.code);
    m_languageCombo->setCurrentIndex(std::max(0, m_languageCombo->findData(currentUiLanguage())));
    connect(m_languageCombo, qOverload<int>(&QComboBox::currentIndexChanged), this, &MainWindow::onLanguageChosen);
    top->addWidget(m_languageCombo);
    root->addLayout(top);

    m_varTree = new VariableTree;
    connect(m_varTree, &VariableTree::toggled, this, &MainWindow::onVariableToggled);
    m_watchTable = new WatchTable;
    connect(m_watchTable, &WatchTable::removeRequested, this, &MainWindow::removeWatched);
    connect(m_watchTable, &WatchTable::plotToggled, this, &MainWindow::onPlotToggled);
    m_splitter = new QSplitter(Qt::Horizontal);
    m_splitter->addWidget(m_varTree);
    m_splitter->addWidget(m_watchTable);
    m_splitter->setSizes({680, 570});
    m_plotPanel = new PlotPanel;
    m_vsplitter = new QSplitter(Qt::Vertical);
    m_vsplitter->addWidget(m_splitter);
    m_vsplitter->addWidget(m_plotPanel);
    m_vsplitter->setStretchFactor(1, 1);
    m_vsplitter->setSizes({330, 380});
    root->addWidget(m_vsplitter, 1);

    m_logPanel = new LogPanel(sim);
    connect(m_logPanel, &LogPanel::startStopClicked, this, &MainWindow::toggleLogging);
    connect(m_logPanel, &LogPanel::probeWarnings, this,
            [this](const QStringList &w) { statusBar()->showMessage(w.join(QStringLiteral("   ·   ")), 15000); });
    root->addWidget(m_logPanel);

    setCentralWidget(central);
    m_status = new QLabel;
    statusBar()->addWidget(m_status, 1);
    retranslateUi();
    setStatus([] { return tr("Ready"); });
    updateControls();
}

void MainWindow::retranslateUi()
{
    m_btnOpen->setText(tr("Open ELF…"));
    m_btnReload->setText(tr("Reload"));
    m_btnReload->setToolTip(tr("Reads the ELF again after the firmware was rebuilt, keeping the selected variables."));
    m_themeCombo->setItemText(m_themeCombo->findData(themeKey(Theme::Light)), tr("Light theme"));
    m_themeCombo->setItemText(m_themeCombo->findData(themeKey(Theme::Dark)), tr("Dark theme"));
    m_themeCombo->setToolTip(tr("Color theme"));
    m_languageCombo->setToolTip(tr("Language"));
    updateElfLabel();
    if (m_statusText)
        m_status->setText(m_statusText());
}

void MainWindow::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange)
        retranslateUi(); // the child widgets receive the event too and retranslate themselves
    QMainWindow::changeEvent(event);
}

void MainWindow::setStatus(std::function<QString()> text)
{
    m_statusText = std::move(text);
    m_status->setText(m_statusText());
}

void MainWindow::updateElfLabel()
{
    if (!m_symbols) {
        m_elfLabel->setText(tr("No ELF file selected"));
        return;
    }
    const QString stamp = QFileInfo(m_symbols->path).lastModified().toString(QStringLiteral("dd.MM.yyyy HH:mm:ss"));
    m_elfLabel->setText(QStringLiteral("%1   <span style='color:gray'>(%2)</span>")
                            .arg(m_symbols->path.toHtmlEscaped(), tr("built: %1").arg(stamp).toHtmlEscaped()));
}

void MainWindow::updateControls()
{
    const bool running = isLogging();
    const bool idle = !running && !m_loading;
    m_btnOpen->setEnabled(idle);
    m_btnReload->setEnabled(idle && m_symbols != nullptr);
    m_watchTable->setEditable(idle);
    m_logPanel->setState(running, m_loading);
}

// ---------------------------------------------------------------------------- settings

void MainWindow::restoreSettings()
{
    const QByteArray geometry = m_settings.value(QStringLiteral("geometry")).toByteArray();
    if (!geometry.isEmpty())
        restoreGeometry(geometry);
    const QByteArray splitter = m_settings.value(QStringLiteral("splitter")).toByteArray();
    if (!splitter.isEmpty())
        m_splitter->restoreState(splitter);
    const QByteArray vsplitter = m_settings.value(QStringLiteral("vsplitter")).toByteArray();
    if (!vsplitter.isEmpty())
        m_vsplitter->restoreState(vsplitter);
    m_logPanel->restore(m_settings);
    m_plotPanel->restore(m_settings);
    m_plotRestored = m_settings.contains(QStringLiteral("plotted"));
    m_plotted = m_settings.value(QStringLiteral("plotted")).toStringList();

    const Theme theme = themeFromKey(m_settings.value(QStringLiteral("theme")).toString());
    m_themeCombo->blockSignals(true);
    m_themeCombo->setCurrentIndex(std::max(0, m_themeCombo->findData(themeKey(theme))));
    m_themeCombo->blockSignals(false);
    applyTheme(theme);

    m_languageCombo->blockSignals(true);
    m_languageCombo->setCurrentIndex(std::max(0, m_languageCombo->findData(currentUiLanguage())));
    m_languageCombo->blockSignals(false);
}

void MainWindow::onThemeChosen(int index)
{
    const Theme theme = themeFromKey(m_themeCombo->itemData(index).toString());
    applyTheme(theme);
    m_settings.setValue(QStringLiteral("theme"), themeKey(theme));
    syncPlot(); // the series colors have a light and a dark step
}

void MainWindow::onLanguageChosen(int index)
{
    // Every widget is retranslated on the QEvent::LanguageChange that follows: no restart needed.
    const QString code = setUiLanguage(m_languageCombo->itemData(index).toString());
    m_settings.setValue(languageSettingsKey(), code);
}

void MainWindow::saveSettings()
{
    m_settings.setValue(QStringLiteral("geometry"), saveGeometry());
    m_settings.setValue(QStringLiteral("splitter"), m_splitter->saveState());
    m_settings.setValue(QStringLiteral("vsplitter"), m_vsplitter->saveState());
    m_settings.setValue(QStringLiteral("watched"), watchedPaths());
    m_settings.setValue(QStringLiteral("plotted"), m_plotted);
    m_logPanel->save(m_settings);
    m_plotPanel->save(m_settings);
    m_settings.sync();
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (isLogging()) {
        const auto answer = QMessageBox::question(this, QStringLiteral("RT Monitor"),
                                                  tr("A log is running. Stop it and quit?"));
        if (answer != QMessageBox::Yes) {
            event->ignore();
            return;
        }
        m_sampler->stop(3.0);
    }
    saveSettings();
    QMainWindow::closeEvent(event);
}

// --------------------------------------------------------------------------------- ELF

void MainWindow::chooseElf()
{
    const QString start = m_symbols ? QFileInfo(m_symbols->path).absolutePath()
                                    : m_settings.value(QStringLiteral("elf_dir")).toString();
    const QString path = QFileDialog::getOpenFileName(this, tr("Choose an ELF file"), start,
                                                      tr("ELF (*.elf *.axf *.out);;All files (*)"));
    if (path.isEmpty())
        return;
    m_settings.setValue(QStringLiteral("elf_dir"), QFileInfo(path).absolutePath());
    loadElf(QDir::toNativeSeparators(path), watchedPaths());
}

void MainWindow::reloadElf()
{
    if (m_symbols)
        loadElf(m_symbols->path, watchedPaths());
}

void MainWindow::loadElf(const QString &path, const QStringList &restore)
{
    if (m_loading)
        return;
    m_loading = true;
    m_pendingRestore = restore;
    updateControls();
    const QString name = QFileInfo(path).fileName();
    setStatus([name] { return tr("Reading ELF: %1 …").arg(name); });

    m_loader = QThread::create([this, path] {
        std::shared_ptr<rtm::ElfSymbols> symbols;
        QString error;
        try {
            symbols = rtm::loadElf(path, [this](int done, int total) {
                if (done % 10 == 0 || done == total)
                    QMetaObject::invokeMethod(this, [this, done, total] { onLoadProgress(done, total); },
                                              Qt::QueuedConnection);
            });
        } catch (const std::exception &e) {
            error = rtm::errorText(e);
        }
        QMetaObject::invokeMethod(this, [this, symbols, error] { onLoaded(symbols, error); }, Qt::QueuedConnection);
    });
    connect(m_loader, &QThread::finished, m_loader, &QObject::deleteLater);
    m_loader->start();
}

void MainWindow::onLoadProgress(int done, int total)
{
    if (m_loading)
        setStatus([done, total] { return tr("Reading ELF… %1/%2 compilation units").arg(done).arg(total); });
}

void MainWindow::onLoaded(std::shared_ptr<rtm::ElfSymbols> symbols, const QString &error)
{
    m_loading = false;
    if (!symbols) {
        updateControls();
        setStatus([] { return tr("Could not read the ELF"); });
        QMessageBox::critical(this, tr("Could not read the ELF"), error);
        return;
    }

    m_symbols = std::move(symbols);
    m_settings.setValue(QStringLiteral("elf_path"), m_symbols->path);
    updateElfLabel();

    // Re-resolve watched variables: addresses may have moved after a rebuild.
    m_watched.clear();
    QStringList missing;
    for (const QString &path : std::as_const(m_pendingRestore)) {
        const std::optional<rtm::VarNode> node = m_symbols->find(path);
        const std::optional<rtm::Leaf> leaf = node ? node->toLeaf() : std::nullopt;
        if (!leaf)
            missing << path;
        else if (watchedIndex(leaf->path) < 0)
            m_watched.push_back(*leaf);
    }
    m_pendingRestore.clear();
    if (!m_plotRestored) { // no plot choice saved yet: draw the first variables
        m_plotted = watchedPaths().mid(0, MAX_PLOT_SERIES);
        m_plotRestored = true;
    }

    m_varTree->setSymbols(*m_symbols, watchedPaths());
    m_watchTable->setLeaves(m_watched);
    syncPlot();
    updateControls();
    const qsizetype count = qsizetype(m_symbols->variables.size());
    setStatus([count] { return tr("Global/static variables found: %1").arg(count); });
    if (!missing.isEmpty())
        QMessageBox::warning(this, tr("Some variables were not found"),
                             tr("Variables that are not in the new ELF were removed from the list:") + QStringLiteral("\n\n")
                                 + missing.mid(0, 30).join(QLatin1Char('\n')));
}

// --------------------------------------------------------------------------- selection

QStringList MainWindow::watchedPaths() const
{
    QStringList paths;
    for (const rtm::Leaf &leaf : m_watched)
        paths << leaf.path;
    return paths;
}

int MainWindow::watchedIndex(const QString &path) const
{
    for (size_t i = 0; i < m_watched.size(); ++i)
        if (m_watched[i].path == path)
            return int(i);
    return -1;
}

void MainWindow::onVariableToggled(const rtm::VarNode &node, bool checked)
{
    if (isLogging()) {
        m_varTree->setChecked(node.path, !checked);
        statusBar()->showMessage(tr("The variable list cannot change while logging. Stop the log first."), 4000);
        return;
    }
    if (checked) {
        if (const std::optional<rtm::Leaf> leaf = node.toLeaf()) {
            if (watchedIndex(leaf->path) < 0) {
                m_watched.push_back(*leaf);
                if (m_plotted.size() < MAX_PLOT_SERIES) // a new variable is drawn while there is room
                    m_plotted << leaf->path;
            }
        }
    } else {
        const int index = watchedIndex(node.path);
        if (index >= 0)
            m_watched.erase(m_watched.begin() + index);
        m_plotted.removeAll(node.path);
    }
    m_watchTable->setLeaves(m_watched);
    syncPlot();
}

void MainWindow::removeWatched(const QStringList &paths)
{
    if (isLogging())
        return;
    for (const QString &path : paths) {
        const int index = watchedIndex(path);
        if (index >= 0)
            m_watched.erase(m_watched.begin() + index);
        m_plotted.removeAll(path);
        m_varTree->setChecked(path, false);
    }
    m_watchTable->setLeaves(m_watched);
    syncPlot();
}

void MainWindow::onPlotToggled(const QString &path, bool plotted)
{
    // Allowed while logging: only the drawing changes, not what is logged.
    if (plotted && !m_plotted.contains(path)) {
        if (m_plotted.size() >= MAX_PLOT_SERIES) {
            statusBar()->showMessage(tr("The plot shows at most %1 variables. Untick the 'Plot' box of one first.")
                                         .arg(MAX_PLOT_SERIES),
                                     6000);
        } else {
            m_plotted << path;
        }
    } else if (!plotted) {
        m_plotted.removeAll(path);
    }
    syncPlot();
}

void MainWindow::syncPlot()
{
    QStringList ordered; // table order, watched variables only
    for (const rtm::Leaf &leaf : m_watched)
        if (m_plotted.contains(leaf.path) && ordered.size() < MAX_PLOT_SERIES)
            ordered << leaf.path;
    m_plotted = ordered;
    m_plotPanel->setPlotted(m_plotted);
    m_watchTable->setPlotColors(m_plotPanel->seriesColors());
}

// ----------------------------------------------------------------------------- logging

bool MainWindow::isLogging() const
{
    return m_sampler && m_sampler->active();
}

void MainWindow::toggleLogging()
{
    if (isLogging()) {
        m_sampler->stop(0); // the UI timer notices when it has finished
        m_logPanel->setStopping();
        setStatus([] { return tr("Stopping…"); });
        return;
    }
    startLogging();
}

void MainWindow::startLogging()
{
    if (!m_symbols) {
        QMessageBox::information(this, QStringLiteral("RT Monitor"), tr("Open an ELF file first."));
        return;
    }
    if (m_watched.empty()) {
        QMessageBox::information(this, QStringLiteral("RT Monitor"), tr("Tick at least one variable to log."));
        return;
    }
    const QString probeId = m_logPanel->probeId();
    if (probeId.isEmpty()) {
        QMessageBox::information(this, QStringLiteral("RT Monitor"),
                                 tr("No probe is connected. Plug in the probe and press 'Refresh'."));
        return;
    }
    const QString folder = m_logPanel->logDir();
    if (!QDir().mkpath(folder)) {
        QMessageBox::critical(this, tr("Log folder"), tr("Could not create the folder:\n%1").arg(folder));
        return;
    }
    const QString csvPath = QDir(folder).filePath(
        QStringLiteral("rtlog_%1.csv").arg(QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd_HHmmss"))));

    std::unique_ptr<rtm::Probe> probe;
    try {
        probe = rtm::createProbe(probeId, m_logPanel->target(), m_logPanel->swdHz(), m_symbols->path);
    } catch (const std::exception &e) {
        QMessageBox::critical(this, QStringLiteral("RT Monitor"), rtm::errorText(e));
        return;
    }
    m_sampler = std::make_unique<Sampler>(std::move(probe), m_watched, m_logPanel->periodS(),
                                          QDir::toNativeSeparators(csvPath), m_logPanel->csvStyle());
    m_plotPanel->reset(m_watched);
    m_samplerHandled = false;
    m_sampler->start();
    saveSettings();
    updateControls();
    setStatus([] { return tr("Connecting…"); });
}

void MainWindow::onUiTick()
{
    Sampler *sampler = m_sampler.get();
    if (!sampler)
        return;
    const Sampler::State state = sampler->state();
    // State first: once it reads Stopped, every sample has been handed over and this takes the last ones.
    sampler->takeSamples(&m_plotTimes, &m_plotValues);
    if (!m_plotTimes.empty())
        m_plotPanel->append(m_plotTimes, m_plotValues);
    if (state == Sampler::State::Running || !m_samplerHandled)
        m_watchTable->showValues(sampler->leaves(), sampler->latest());
    if (m_samplerHandled)
        return;

    const QString name = QFileInfo(sampler->csvPath()).fileName();
    if (state == Sampler::State::Connecting) {
        setStatus([] { return tr("Connecting…"); });
    } else if (state == Sampler::State::Running) {
        const qint64 samples = sampler->samples();
        const QString rate = QString::number(sampler->rateHz(), 'f', 1);
        const qsizetype reads = qsizetype(sampler->blocks().size());
        const qint64 errors = sampler->readErrors();
        const QString lastError = errors ? sampler->lastReadError() : QString();
        setStatus([=] {
            QString text = tr("● Recording  %1 samples  ·  %2 Hz  ·  %3 reads/sample  ·  %4 errors  ·  %5")
                               .arg(QString::number(samples), rate, QString::number(reads), QString::number(errors),
                                    name);
            if (errors)
                text += QStringLiteral("  ") + tr("(last error: %1)").arg(lastError);
            return text;
        });
    } else {
        m_samplerHandled = true;
        updateControls();
        if (state == Sampler::State::Error) {
            const QString error = sampler->error();
            setStatus([error] { return tr("Error: %1").arg(error); });
            QMessageBox::critical(this, tr("Log stopped"), error);
        } else {
            const qint64 samples = sampler->samples();
            const QString elapsed = QString::number(sampler->elapsedS(), 'f', 1);
            const QString rate = QString::number(sampler->rateHz(), 'f', 1);
            const QString csv = sampler->csvPath();
            setStatus([=] {
                return tr("Log finished: %1 samples, %2 s, avg. %3 Hz  →  %4")
                    .arg(QString::number(samples), elapsed, rate, csv);
            });
        }
    }
}
