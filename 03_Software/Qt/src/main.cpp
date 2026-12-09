// RT Monitor: pick an ELF, select variables, log them live from the MCU over SWD.
//
// Usage:
//   RT_Monitor.exe                     normal
//   RT_Monitor.exe --sim               adds a simulated probe (no hardware needed)
//   RT_Monitor.exe firmware.elf
//   RT_Monitor.exe --diag rapor.txt    probe/driver report, no window

#include "core/diagnostics.h"
#include "ui/main_window.h"

#include <QApplication>
#include <QCommandLineParser>
#include <QDir>
#include <QFile>
#include <QLibraryInfo>
#include <QTranslator>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("RT Monitor"));
    QApplication::setApplicationVersion(QLatin1String(RTM_VERSION));
    QApplication::setStyle(QStringLiteral("Fusion"));

    // Turkish texts for Qt's own buttons and dialogs (Evet/Hayır, Aç/İptal...).
    auto *translator = new QTranslator(&app);
    const QStringList dirs = {QApplication::applicationDirPath() + QStringLiteral("/translations"),
                              QLibraryInfo::path(QLibraryInfo::TranslationsPath)};
    for (const QString &dir : dirs) {
        if (translator->load(QStringLiteral("qtbase_tr"), dir)) {
            QApplication::installTranslator(translator);
            break;
        }
    }

    QCommandLineParser parser;
    parser.setApplicationDescription(QStringLiteral("RT Monitor"));
    parser.addHelpOption();
    parser.addPositionalArgument(QStringLiteral("elf"), QStringLiteral("açılışta yüklenecek ELF dosyası"));
    QCommandLineOption simOption(QStringLiteral("sim"), QStringLiteral("donanımsız deneme için simülasyon probe'u ekle"));
    QCommandLineOption diagOption(QStringLiteral("diag"), QStringLiteral("probe/sürücü raporunu dosyaya yaz ve çık"),
                                  QStringLiteral("DOSYA"));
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
