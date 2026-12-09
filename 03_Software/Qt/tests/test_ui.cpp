// UI test: the main window with the simulated probe, end to end (offscreen).
// Set RTM_SCREENSHOT=<file.png> to save a picture of the window while logging,
// RTM_SCREENSHOT_PLOT=<file.png> for the plot panel with synthetic signals and both cursors,
// RTM_SCREENSHOT_LANG=<folder> for the window in every UI language (<code>.png).

#include "core/probe.h"
#include "ui/language.h"
#include "ui/log_panel.h"
#include "ui/main_window.h"
#include "ui/plot_panel.h"
#include "ui/plot_view.h"
#include "ui/theme.h"
#include "ui/variable_tree.h"
#include "ui/watch_table.h"

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDir>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSettings>
#include <QTableWidget>
#include <QTemporaryDir>
#include <QTreeWidget>
#include <QWheelEvent>
#include <QtTest>

#include <cmath>

namespace {
const QString ELF = QStringLiteral(FIXTURES_DIR "/sample_gcc14.elf");

QTreeWidgetItem *topItem(QTreeWidget *tree, const QString &name)
{
    for (int i = 0; i < tree->topLevelItemCount(); ++i)
        if (tree->topLevelItem(i)->text(0) == name)
            return tree->topLevelItem(i);
    return nullptr;
}

void chooseLanguage(MainWindow &w, const QString &code)
{
    w.languageCombo()->setCurrentIndex(w.languageCombo()->findData(code));
    QCOMPARE(currentUiLanguage(), code);
    QApplication::processEvents(); // QEvent::LanguageChange is posted to the windows
}

// Text of a standard button: comes from Qt's own translation (qtbase_<code>.qm)
QString cancelText()
{
    QDialogButtonBox box(QDialogButtonBox::Cancel);
    return box.button(QDialogButtonBox::Cancel)->text().remove(QLatin1Char('&'));
}
} // namespace

class UiTest : public QObject {
    Q_OBJECT

private:
    QTemporaryDir m_tmp;

private slots:
    void initTestCase()
    {
        QVERIFY(m_tmp.isValid());
        QSettings::setDefaultFormat(QSettings::IniFormat);
        QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, m_tmp.filePath(QStringLiteral("settings")));
        QSettings s(QSettings::IniFormat, QSettings::UserScope, MainWindow::settingsOrganization(),
                    MainWindow::settingsApplication());
        s.setValue(QStringLiteral("log_dir"), m_tmp.filePath(QStringLiteral("logs")));
        s.setValue(QStringLiteral("probe"), rtm::SIM_ID);
        s.setValue(QStringLiteral("period_ms"), 5.0);
    }

    void selectLogAndRestore()
    {
        QStringList watched;
        {
            MainWindow w(true, ELF);
            w.resize(1250, 780);
            w.show();
            QTRY_VERIFY_WITH_TIMEOUT(!w.isLoading() && w.symbols(), 10000);
            QTreeWidget *tree = w.variableTree()->tree();
            QCOMPARE(tree->topLevelItemCount(), 18);
            QCOMPARE(w.logPanel()->probeId(), rtm::SIM_ID);

            // Search filter
            w.variableTree()->searchBox()->setText(QStringLiteral("MOTOR"));
            w.variableTree()->applyFilter();
            int visible = 0;
            for (int i = 0; i < tree->topLevelItemCount(); ++i)
                visible += tree->topLevelItem(i)->isHidden() ? 0 : 1;
            QCOMPARE(visible, 1);
            w.variableTree()->searchBox()->clear();
            w.variableTree()->applyFilter();

            // Tick top-level variables and members of an expanded struct
            topItem(tree, QStringLiteral("g_i16"))->setCheckState(0, Qt::Checked);
            topItem(tree, QStringLiteral("g_mode"))->setCheckState(0, Qt::Checked);
            QTreeWidgetItem *motor = topItem(tree, QStringLiteral("g_motor"));
            QVERIFY(!(motor->flags() & Qt::ItemIsUserCheckable));
            emit tree->itemDoubleClicked(motor, 0);
            QCOMPARE(motor->data(0, Qt::CheckStateRole), QVariant());
            motor->setExpanded(true);
            QVERIFY(motor->childCount() > 0);
            QTreeWidgetItem *pid = motor->child(0);
            pid->setExpanded(true);
            pid->child(0)->setCheckState(0, Qt::Checked); // g_motor.pid.kp
            QTreeWidgetItem *flags = motor->child(3);
            flags->setExpanded(true);
            flags->child(3)->setCheckState(0, Qt::Checked); // g_motor.flags.d
            QCOMPARE(w.watchedPaths(), (QStringList{QStringLiteral("g_i16"), QStringLiteral("g_mode"),
                                                     QStringLiteral("g_motor.pid.kp"), QStringLiteral("g_motor.flags.d")}));
            QCOMPARE(w.watchTable()->table()->rowCount(), 4);

            // Log with the simulated probe
            w.toggleLogging();
            QVERIFY(w.isLogging());
            QTRY_VERIFY_WITH_TIMEOUT(w.sampler()->samples() > 20, 5000);
            QTRY_COMPARE_WITH_TIMEOUT(w.watchTable()->valueText(0), QStringLiteral("-30000"), 2000);
            QCOMPARE(w.watchTable()->valueText(1), QStringLiteral("MODE_FAULT (2)"));
            QCOMPARE(w.watchTable()->valueText(2), QStringLiteral("1.5"));
            QCOMPARE(w.watchTable()->valueText(3), QStringLiteral("-20"));
            QTRY_VERIFY_WITH_TIMEOUT(w.statusLabel()->text().startsWith(QStringLiteral("● Recording")), 2000);

            // Plot: new variables are drawn by default, the samples reach the plot
            PlotPanel *plot = w.plotPanel();
            PlotView *view = plot->view();
            QCOMPARE(w.plottedPaths(), w.watchedPaths());
            QCOMPARE(view->series().size(), 4);
            for (int row = 0; row < 4; ++row)
                QVERIFY(w.watchTable()->isPlotted(row));
            QTRY_VERIFY_WITH_TIMEOUT(view->history().size() > 20, 3000);
            QCOMPARE(view->history().columns(), 4);
            QVERIFY(view->follow());
            // The plot choice can change while logging (the log itself cannot)
            w.watchTable()->table()->item(1, 0)->setCheckState(Qt::Unchecked); // g_mode
            QCOMPARE(view->series().size(), 3);
            QCOMPARE(view->series()[1].path, QStringLiteral("g_motor.pid.kp"));
            QVERIFY(!w.watchTable()->isPlotted(1));
            QCOMPARE(plot->readout()->rowCount(), 1 + 3);

            // Changing the selection is refused while logging
            topItem(tree, QStringLiteral("g_u8"))->setCheckState(0, Qt::Checked);
            QCOMPARE(w.watchedPaths().size(), 4);
            QCOMPARE(topItem(tree, QStringLiteral("g_u8"))->checkState(0), Qt::Unchecked);

            const QString shot = qEnvironmentVariable("RTM_SCREENSHOT");
            if (!shot.isEmpty())
                QVERIFY(w.grab().save(shot));

            // Black theme, then back to white
            QCOMPARE(w.themeCombo()->currentData().toString(), QStringLiteral("light"));
            QVERIFY(QApplication::palette().color(QPalette::Window).lightness() > 180);
            w.themeCombo()->setCurrentIndex(w.themeCombo()->findData(QStringLiteral("dark")));
            QVERIFY(QApplication::palette().color(QPalette::Window).lightness() < 60);
            QVERIFY(QApplication::palette().color(QPalette::Text).lightness() > 180);
            QApplication::processEvents();
            qInfo("window %d, tree base %d", w.palette().color(QPalette::Window).lightness(),
                  tree->palette().color(QPalette::Base).lightness());
            QVERIFY(w.palette().color(QPalette::Window).lightness() < 60);
            QVERIFY(tree->palette().color(QPalette::Base).lightness() < 60);
            const QString darkShot = qEnvironmentVariable("RTM_SCREENSHOT_DARK");
            if (!darkShot.isEmpty())
                QVERIFY(w.grab().save(darkShot));

            w.toggleLogging(); // stop
            QTRY_VERIFY_WITH_TIMEOUT(w.statusLabel()->text().startsWith(QStringLiteral("Log finished")), 5000);
            QVERIFY(!w.isLogging());
            QVERIFY(w.logPanel()->startButton()->isEnabled());
            const QString csv = w.sampler()->csvPath();
            QVERIFY(QFileInfo::exists(csv));
            QVERIFY(QFileInfo(csv).fileName().startsWith(QStringLiteral("rtlog_")));

            // Every logged sample is on the plot; cursors read the values back
            const rtm::History &h = view->history();
            QCOMPARE(qint64(h.size()), w.sampler()->samples());
            view->placeCursor(0, h.time(5) + 1e-7); // snaps to the sample
            view->placeCursor(1, h.time(15));
            QCOMPARE(view->cursorTime(0), h.time(5));
            QTableWidget *readout = plot->readout();
            QCOMPARE(readout->item(0, 1)->text(), QString::number(h.time(5), 'f', 6));
            QCOMPARE(readout->item(0, 3)->text(), QString::number(h.time(15) - h.time(5), 'f', 6));
            QCOMPARE(readout->item(1, 0)->text(), QStringLiteral("g_i16"));
            QCOMPARE(readout->item(1, 1)->text(), QStringLiteral("-30000"));
            QCOMPARE(readout->item(1, 3)->text(), QStringLiteral("0"));
            QCOMPARE(readout->item(2, 2)->text(), QStringLiteral("1.5"));
            QCOMPARE(readout->item(3, 1)->text(), QStringLiteral("-20"));
            QVERIFY(plot->deltaLabel()->text().contains(QStringLiteral("1/Δt")));

            // Remove one row from the table: its tree box is unticked
            w.watchTable()->table()->selectRow(1);
            QPushButton *remove = nullptr;
            for (QPushButton *b : w.watchTable()->findChildren<QPushButton *>())
                if (b->text() == QStringLiteral("Remove Selected"))
                    remove = b;
            QVERIFY(remove);
            remove->click();
            QCOMPARE(w.watchedPaths().size(), 3);
            QCOMPARE(topItem(tree, QStringLiteral("g_mode"))->checkState(0), Qt::Unchecked);
            QCOMPARE(view->series().size(), 3);
            // Unticking g_motor.flags.d (now row 2) keeps the others' colors
            const int kpSlot = view->series()[1].slot;
            w.watchTable()->table()->item(2, 0)->setCheckState(Qt::Unchecked);
            QCOMPARE(w.plottedPaths(), (QStringList{QStringLiteral("g_i16"), QStringLiteral("g_motor.pid.kp")}));
            QCOMPARE(view->series()[1].slot, kpSlot);
            watched = w.watchedPaths();
            w.close(); // saves the settings
        }
        // A new window restores the ELF, the selection and the theme
        applyTheme(Theme::Light);
        MainWindow w2(true, QString());
        QCOMPARE(w2.themeCombo()->currentData().toString(), QStringLiteral("dark"));
        QVERIFY(QApplication::palette().color(QPalette::Window).lightness() < 60);
        QTRY_VERIFY_WITH_TIMEOUT(!w2.isLoading() && w2.symbols(), 10000);
        QCOMPARE(w2.watchedPaths(), watched);
        QCOMPARE(w2.variableTree()->itemFor(QStringLiteral("g_i16"))->checkState(0), Qt::Checked);
        QCOMPARE(w2.plottedPaths(), (QStringList{QStringLiteral("g_i16"), QStringLiteral("g_motor.pid.kp")}));
        QVERIFY(w2.watchTable()->isPlotted(0));
        QVERIFY(!w2.watchTable()->isPlotted(2));
        QCOMPARE(w2.plotPanel()->view()->series().size(), 2);
    }

    void languageSwitch()
    {
        {
            // Nothing saved yet: English, whatever the system language is
            MainWindow w(true, ELF);
            QTRY_VERIFY_WITH_TIMEOUT(!w.isLoading() && w.symbols(), 10000);
            QCOMPARE(currentUiLanguage(), QStringLiteral("en"));
            QCOMPARE(w.languageCombo()->currentData().toString(), QStringLiteral("en"));
            QCOMPARE(w.languageCombo()->count(), uiLanguages().size());
            QCOMPARE(w.languageCombo()->itemText(w.languageCombo()->findData(QStringLiteral("tr"))),
                     QStringLiteral("Türkçe"));
            QCOMPARE(w.languageCombo()->itemText(w.languageCombo()->findData(QStringLiteral("ja"))),
                     QStringLiteral("日本語"));
            QCOMPARE(w.openButton()->text(), QStringLiteral("Open ELF…"));
            QCOMPARE(w.logPanel()->startButton()->text(), QStringLiteral("▶  Start Logging"));
            QCOMPARE(cancelText(), QStringLiteral("Cancel"));

            // Every language has its translation built in
            const QString shots = qEnvironmentVariable("RTM_SCREENSHOT_LANG");
            if (!shots.isEmpty()) {
                w.resize(1250, 780);
                w.show();
            }
            for (const UiLanguage &language : uiLanguages()) {
                chooseLanguage(w, language.code);
                if (language.code != defaultUiLanguage())
                    QVERIFY2(w.openButton()->text() != QStringLiteral("Open ELF…"), qPrintable(language.code));
                if (!shots.isEmpty()) {
                    QTest::qWait(50); // the layouts follow the new text sizes
                    QVERIFY(w.grab().save(QDir(shots).filePath(language.code + QStringLiteral(".png"))));
                }
            }

            // Turkish: the texts of the earlier Turkish-only versions; switched live, no restart
            chooseLanguage(w, QStringLiteral("tr"));
            QCOMPARE(w.openButton()->text(), QStringLiteral("ELF Aç…"));
            QCOMPARE(w.logPanel()->startButton()->text(), QStringLiteral("▶  Logu Başlat"));
            QCOMPARE(w.logPanel()->title(), QStringLiteral("Bağlantı ve Log"));
            QCOMPARE(w.logPanel()->csvCombo()->itemText(1), QStringLiteral("Excel TR  ( ;  ve  , )"));
            QCOMPARE(w.watchTable()->table()->horizontalHeaderItem(0)->text(), QStringLiteral("Grafik"));
            QCOMPARE(w.variableTree()->searchBox()->placeholderText(), QStringLiteral("Değişken ara…"));
            QCOMPARE(w.themeCombo()->itemText(0), QStringLiteral("Beyaz tema"));
            QCOMPARE(w.plotPanel()->windowCombo()->itemText(w.plotPanel()->windowCombo()->count() - 1),
                     QStringLiteral("Tümü"));
            QCOMPARE(w.plotPanel()->readout()->item(0, 0)->text(), QStringLiteral("Zaman (s)"));
            QVERIFY2(w.statusLabel()->text().endsWith(QStringLiteral("global/static değişken bulundu")),
                     qPrintable(w.statusLabel()->text()));
            QCOMPARE(w.logPanel()->probeCombo()->itemText(w.logPanel()->probeCombo()->findData(rtm::SIM_ID)),
                     QStringLiteral("Simülasyon (ELF başlangıç değerleri)"));
            QCOMPARE(cancelText(), QStringLiteral("İptal"));

            chooseLanguage(w, QStringLiteral("de"));
            QCOMPARE(w.openButton()->text(), QStringLiteral("ELF öffnen…"));
            QCOMPARE(w.logPanel()->startButton()->text(), QStringLiteral("▶  Aufzeichnung starten"));
            QCOMPARE(cancelText(), QStringLiteral("Abbrechen"));
            w.close();
        }
        // The choice survives a restart
        setUiLanguage(QStringLiteral("en"));
        MainWindow w2(true, ELF);
        QCOMPARE(currentUiLanguage(), QStringLiteral("de"));
        QCOMPARE(w2.languageCombo()->currentData().toString(), QStringLiteral("de"));
        QCOMPARE(w2.openButton()->text(), QStringLiteral("ELF öffnen…"));
        QTRY_VERIFY_WITH_TIMEOUT(!w2.isLoading() && w2.symbols(), 10000);
        // Back to English for the tests that follow
        chooseLanguage(w2, QStringLiteral("en"));
        QCOMPARE(w2.openButton()->text(), QStringLiteral("Open ELF…"));
        QCOMPARE(cancelText(), QStringLiteral("Cancel"));
    }

    void plotCursorsAndZoom()
    {
        applyTheme(Theme::Light);
        PlotPanel panel;
        panel.resize(1100, 380);
        panel.show();
        QVERIFY(QTest::qWaitForWindowExposed(&panel));
        PlotView *view = panel.view();

        // Two synthetic signals at 1 kHz: a 5 Hz sine (float) and a sawtooth (int16_t)
        std::vector<rtm::Leaf> leaves(2);
        leaves[0].path = QStringLiteral("sine");
        leaves[0].typeName = QStringLiteral("float");
        leaves[0].readSize = 4;
        leaves[0].isFloat = true;
        leaves[1].path = QStringLiteral("saw");
        leaves[1].typeName = QStringLiteral("int16_t");
        leaves[1].readSize = 2;
        leaves[1].isSigned = true;
        panel.reset(leaves);
        panel.setPlotted({QStringLiteral("sine"), QStringLiteral("saw")});
        std::vector<double> t, v;
        const double pi = 3.14159265358979323846;
        for (int k = 0; k < 3000; ++k) {
            t.push_back(k * 0.001);
            v.push_back(std::sin(2 * pi * 5 * k * 0.001));
            v.push_back(k % 200 - 100);
        }
        panel.append(t, v);
        QCOMPARE(view->history().size(), size_t(3000));
        view->layoutFrame();
        QCOMPARE(view->xMin(), 0.0); // following, 10 s window: grows from the left
        QCOMPARE(view->xMax(), 10.0);
        QVERIFY(view->yMin() < -100 && view->yMax() > 99);

        // The sine peaks at 50 ms, the saw restarts at 200 ms
        view->placeCursor(0, 0.0504);
        view->placeCursor(1, 0.2001);
        QCOMPARE(view->cursorTime(0), t[50]);
        QCOMPARE(view->cursorTime(1), t[200]);
        QTableWidget *readout = panel.readout();
        QCOMPARE(readout->item(1, 0)->text(), QStringLiteral("sine"));
        QCOMPARE(readout->item(1, 1)->text(), QStringLiteral("1"));
        QCOMPARE(readout->item(2, 1)->text(), QStringLiteral("-50"));
        QCOMPARE(readout->item(2, 2)->text(), QStringLiteral("-100"));
        QCOMPARE(readout->item(2, 3)->text(), QStringLiteral("-50"));
        QCOMPARE(readout->item(0, 3)->text(), QStringLiteral("0.150000"));
        QVERIFY2(panel.deltaLabel()->text().contains(QStringLiteral("150.000 ms")), qPrintable(panel.deltaLabel()->text()));
        QVERIFY(panel.deltaLabel()->text().contains(QStringLiteral("6.66667 Hz")));
        QCOMPARE(readout->item(1, 0)->data(Qt::DecorationRole).value<QColor>(), plotSeriesColor(0, false));

        // Wheel over the plot zooms in on time and stops following
        const QRectF area = view->plotArea();
        const QPointF centre = area.center();
        QWheelEvent wheel(centre, view->mapToGlobal(centre), QPoint(), QPoint(0, 120 * 3), Qt::NoButton,
                          Qt::NoModifier, Qt::NoScrollPhase, false);
        QApplication::sendEvent(view, &wheel);
        view->layoutFrame();
        QVERIFY(!view->follow());
        QVERIFY(!panel.followBox()->isChecked());
        QVERIFY(view->xMax() - view->xMin() < 6);
        // Ctrl+wheel zooms the values and turns auto Y off
        QWheelEvent ctrlWheel(centre, view->mapToGlobal(centre), QPoint(), QPoint(0, 120), Qt::NoButton,
                              Qt::ControlModifier, Qt::NoScrollPhase, false);
        QApplication::sendEvent(view, &ctrlWheel);
        QVERIFY(!view->autoY());
        QVERIFY(!panel.autoYBox()->isChecked());

        // Left click moves cursor 1 to the clicked sample, right click cursor 2
        panel.windowCombo()->setCurrentIndex(panel.windowCombo()->findData(QVariant(2.0)));
        QVERIFY(view->follow());
        view->resetView();
        QVERIFY(panel.autoYBox()->isChecked());
        view->layoutFrame();
        QCOMPARE(view->xMin(), 1.0 - 0.001); // the newest 2 s
        const QRectF plot = view->plotArea();
        const QPoint at1(int(plot.left() + plot.width() * 0.25), int(plot.center().y()));
        QTest::mouseClick(view, Qt::LeftButton, Qt::NoModifier, at1);
        const double expected1 = view->xMin() + (at1.x() - plot.left()) / plot.width() * (view->xMax() - view->xMin());
        QVERIFY2(std::fabs(view->cursorTime(0) - expected1) < 0.002, qPrintable(QString::number(view->cursorTime(0))));
        const QPoint at2(int(plot.left() + plot.width() * 0.75), int(plot.center().y()));
        QTest::mouseClick(view, Qt::RightButton, Qt::NoModifier, at2);
        QVERIFY(view->cursorTime(1) > view->cursorTime(0));
        // Dragging grabs the nearest cursor
        const QPoint grab(int(std::round(plot.left() + (view->cursorTime(1) - view->xMin()) / (view->xMax() - view->xMin())
                                                          * plot.width())),
                          at2.y());
        QTest::mousePress(view, Qt::LeftButton, Qt::NoModifier, grab);
        QTest::mouseMove(view, QPoint(grab.x() + 40, grab.y()));
        QTest::mouseRelease(view, Qt::LeftButton, Qt::NoModifier, QPoint(grab.x() + 40, grab.y()));
        QVERIFY(std::fabs(view->cursorTime(0) - expected1) < 0.002); // cursor 1 stayed
        QVERIFY(view->cursorTime(1) > t[2000]);

        // Hover read-out is drawn; the picture is saved on request
        QTest::mouseMove(view, QPoint(int(plot.left() + plot.width() * 0.5), int(plot.top() + 40)));
        const QString shot = qEnvironmentVariable("RTM_SCREENSHOT_PLOT");
        if (!shot.isEmpty())
            QVERIFY(panel.grab().save(shot));

        view->clearCursors();
        QCOMPARE(readout->item(1, 1)->text(), QStringLiteral("—"));
        // Theme switch recolors the swatches (dark steps of the same hues)
        applyTheme(Theme::Dark);
        panel.setPlotted({QStringLiteral("sine"), QStringLiteral("saw")});
        QCOMPARE(panel.seriesColors().value(QStringLiteral("saw")), plotSeriesColor(1, true));
        const QString darkShot = qEnvironmentVariable("RTM_SCREENSHOT_PLOT_DARK");
        if (!darkShot.isEmpty()) {
            view->placeCursor(0, 1.5);
            view->placeCursor(1, 1.8);
            QApplication::processEvents();
            QVERIFY(panel.grab().save(darkShot));
        }
        applyTheme(Theme::Light);
    }
};

int main(int argc, char **argv)
{
    // The offscreen platform has no font directory of its own: use the Windows fonts.
    if (qEnvironmentVariableIsEmpty("QT_QPA_FONTDIR"))
        qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    QApplication::setStyle(QStringLiteral("Fusion"));
    UiTest test;
    QTEST_SET_MAIN_SOURCE_PATH
    return QTest::qExec(&test, argc, argv);
}

#include "test_ui.moc"
