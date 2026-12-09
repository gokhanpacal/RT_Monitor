#include "ui/language.h"

#include <QCoreApplication>
#include <QLibraryInfo>
#include <QPointer>
#include <QStringList>
#include <QTranslator>

namespace {

QPointer<QTranslator> g_appTranslator; // the application's texts
QPointer<QTranslator> g_qtTranslator;  // Qt's own texts
QString g_current;

} // namespace

const QList<UiLanguage> &uiLanguages()
{
    static const QList<UiLanguage> languages = {
        {QStringLiteral("en"), QStringLiteral("English")},
        {QStringLiteral("de"), QStringLiteral("Deutsch")},
        {QStringLiteral("es"), QStringLiteral("Español")},
        {QStringLiteral("fr"), QStringLiteral("Français")},
        {QStringLiteral("it"), QStringLiteral("Italiano")},
        {QStringLiteral("pt_BR"), QStringLiteral("Português (Brasil)")},
        {QStringLiteral("tr"), QStringLiteral("Türkçe")},
        {QStringLiteral("ru"), QStringLiteral("Русский")},
        {QStringLiteral("zh_CN"), QStringLiteral("简体中文")},
        {QStringLiteral("ja"), QStringLiteral("日本語")},
        {QStringLiteral("ko"), QStringLiteral("한국어")},
    };
    return languages;
}

QString defaultUiLanguage()
{
    return QStringLiteral("en");
}

QString normalizeUiLanguage(const QString &code)
{
    for (const UiLanguage &language : uiLanguages())
        if (language.code == code)
            return code;
    return defaultUiLanguage();
}

QString setUiLanguage(const QString &requested)
{
    const QString code = normalizeUiLanguage(requested);
    QCoreApplication *app = QCoreApplication::instance();
    if (!app)
        return currentUiLanguage();
    if (!g_appTranslator || !g_qtTranslator) { // first call, or a new application object
        g_appTranslator = new QTranslator(app);
        g_qtTranslator = new QTranslator(app);
        g_current = defaultUiLanguage();
    }
    if (code == g_current)
        return code;

    QCoreApplication::removeTranslator(g_appTranslator);
    QCoreApplication::removeTranslator(g_qtTranslator);
    g_current = code;
    if (code == defaultUiLanguage())
        return code; // the source texts are English

    if (g_appTranslator->load(QStringLiteral(":/i18n/rt_monitor_") + code))
        QCoreApplication::installTranslator(g_appTranslator);
    const QStringList dirs = {QCoreApplication::applicationDirPath() + QStringLiteral("/translations"),
                              QLibraryInfo::path(QLibraryInfo::TranslationsPath)};
    for (const QString &dir : dirs) {
        if (g_qtTranslator->load(QStringLiteral("qtbase_") + code, dir)) {
            QCoreApplication::installTranslator(g_qtTranslator);
            break;
        }
    }
    return code;
}

QString currentUiLanguage()
{
    return g_current.isEmpty() ? defaultUiLanguage() : g_current;
}
