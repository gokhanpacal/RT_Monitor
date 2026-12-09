// RT Monitor: pick an ELF, select variables, log them live from the MCU over SWD.
//
// Usage:
//   RT_Monitor.exe                     normal
//   RT_Monitor.exe --sim               adds a simulated probe (no hardware needed)
//   RT_Monitor.exe firmware.elf
//   RT_Monitor.exe --diag report.txt   probe/driver report, no window

#include "core/diagnostics.h"
#include "ui/language.h"
#include "ui/main_window.h"

#include <QApplication>
#include <QCommandLineParser>
#include <QDir>
#include <QFile>
#include <QIcon>
#include <QSettings>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("RT Monitor"));
    QApplication::setApplicationVersion(QLatin1String(RTM_VERSION));
    QApplication::setStyle(QStringLiteral("Fusion"));
    {
        QIcon icon;
        for (int size : {16, 32, 48, 256})
            icon.addFile(QStringLiteral(":/icons/icon_%1.png").arg(size), QSize(size, size));
        QApplication::setWindowIcon(icon);
    }

    // The saved language (English on the first run) for our texts and Qt's own (dialog buttons,
    // --help...), already for the command line and the --diag report.
    {
        const QSettings settings(QSettings::defaultFormat(), QSettings::UserScope,
                                 MainWindow::settingsOrganization(), MainWindow::settingsApplication());
        setUiLanguage(settings.value(languageSettingsKey()).toString());
    }

    QCommandLineParser parser;
    parser.setApplicationDescription(QStringLiteral("RT Monitor"));
    parser.addHelpOption();
    parser.addPositionalArgument(QStringLiteral("elf"), QCoreApplication::translate("main", "ELF file to load at startup"));
    QCommandLineOption simOption(QStringLiteral("sim"),
                                 QCoreApplication::translate("main", "add a simulated probe for trying without hardware"));
    QCommandLineOption diagOption(QStringLiteral("diag"),
                                  QCoreApplication::translate("main", "write the probe/driver report to a file and exit"),
                                  QCoreApplication::translate("main", "FILE"));
    parser.addOption(simOption);
    parser.addOption(diagOption);
    parser.process(app);
    const QString elf = parser.positionalArguments().value(0);

    if (parser.isSet(diagOption)) {
        QFile out(parser.value(diagOption));
        if (!out.open(QIODevice::WriteOnly | QIODevice::Text))
            return 1;
        out.write(rtm::diagnosticsReport(elf).toUtf8() + '\n');
        return 0;
    }

    MainWindow window(parser.isSet(simOption), elf.isEmpty() ? QString() : QDir::toNativeSeparators(QFileInfo(elf).absoluteFilePath()));
    window.show();
    return app.exec();
}
