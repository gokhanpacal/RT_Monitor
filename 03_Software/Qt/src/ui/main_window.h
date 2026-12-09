#pragma once

// Main window: ties the variable tree, the watch table, the plot and the log panel to the core.

#include "core/sampler.h"
#include "core/symbols.h"

#include <QMainWindow>
#include <QPointer>
#include <QSettings>
#include <QStringList>

#include <functional>
#include <memory>
#include <vector>

class LogPanel;
class PlotPanel;
class QComboBox;
class QLabel;
class QPushButton;
class QSplitter;
class QThread;
class QTimer;
class VariableTree;
class WatchTable;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(bool sim, const QString &elfPath, QWidget *parent = nullptr);
    ~MainWindow() override;

    void loadElf(const QString &path, const QStringList &restore);
    bool isLoading() const { return m_loading; }
    bool isLogging() const;
    void toggleLogging();

    // For tests
    VariableTree *variableTree() const { return m_varTree; }
    WatchTable *watchTable() const { return m_watchTable; }
    LogPanel *logPanel() const { return m_logPanel; }
    PlotPanel *plotPanel() const { return m_plotPanel; }
    QLabel *statusLabel() const { return m_status; }
    QComboBox *themeCombo() const { return m_themeCombo; }
    QComboBox *languageCombo() const { return m_languageCombo; }
    QPushButton *openButton() const { return m_btnOpen; }
    const rtm::Sampler *sampler() const { return m_sampler.get(); }
    const rtm::ElfSymbols *symbols() const { return m_symbols.get(); }
    QStringList watchedPaths() const;
    QStringList plottedPaths() const { return m_plotted; }

    // Settings live in the registry (tests switch QSettings::defaultFormat() to INI files).
    static QString settingsOrganization() { return QStringLiteral("RT_Monitor"); }
    static QString settingsApplication() { return QStringLiteral("RT_Monitor_Qt"); }

protected:
    void closeEvent(QCloseEvent *event) override;
    void changeEvent(QEvent *event) override;

private:
    void buildUi(bool sim);
    void retranslateUi();
    // The status text is kept as a function so that a language change can rebuild it.
    void setStatus(std::function<QString()> text);
    void updateElfLabel();
    void updateControls();
    void restoreSettings();
    void saveSettings();
    void chooseElf();
    void reloadElf();
    void onLoadProgress(int done, int total);
    void onLoaded(std::shared_ptr<rtm::ElfSymbols> symbols, const QString &error);
    void onVariableToggled(const rtm::VarNode &node, bool checked);
    void removeWatched(const QStringList &paths);
    void onPlotToggled(const QString &path, bool plotted);
    void syncPlot();
    void startLogging();
    void onThemeChosen(int index);
    void onLanguageChosen(int index);
    void onUiTick();
    int watchedIndex(const QString &path) const;

    QSettings m_settings;
    std::shared_ptr<rtm::ElfSymbols> m_symbols;
    std::vector<rtm::Leaf> m_watched; // in table order
    QStringList m_plotted; // watched variables drawn on the plot, in table order
    bool m_plotRestored = false; // false: the settings had no plot choice yet (draw the first ones)
    std::vector<double> m_plotTimes, m_plotValues; // samples moving from the sampler to the plot
    std::unique_ptr<rtm::Sampler> m_sampler;
    bool m_samplerHandled = true;
    bool m_loading = false;
    QStringList m_pendingRestore;
    QPointer<QThread> m_loader;

    QPushButton *m_btnOpen = nullptr;
    QPushButton *m_btnReload = nullptr;
    QLabel *m_elfLabel = nullptr;
    QComboBox *m_themeCombo = nullptr;
    QComboBox *m_languageCombo = nullptr;
    VariableTree *m_varTree = nullptr;
    WatchTable *m_watchTable = nullptr;
    QSplitter *m_splitter = nullptr;
    QSplitter *m_vsplitter = nullptr;
    PlotPanel *m_plotPanel = nullptr;
    LogPanel *m_logPanel = nullptr;
    QLabel *m_status = nullptr;
    std::function<QString()> m_statusText;
    QTimer *m_uiTimer = nullptr;
};
