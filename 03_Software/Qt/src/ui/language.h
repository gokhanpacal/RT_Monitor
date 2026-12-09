#pragma once

// UI language. English is the source language of every text; the others come from
// translations/rt_monitor_<code>.ts, built into the executable as :/i18n/rt_monitor_<code>.qm.
// Qt's own texts (dialog buttons, command-line help...) come from qtbase_<code>.qm in the
// "translations" folder next to the executable, or in the Qt installation.

#include <QList>
#include <QString>

struct UiLanguage {
    QString code;       // as saved in the settings and used in the file names: "en", "tr", "pt_BR"...
    QString nativeName; // as shown in the selector: "English", "Türkçe"...
};

// Every language the selector offers, English first.
const QList<UiLanguage> &uiLanguages();
// English: also used when nothing is saved yet (the system locale is not consulted).
QString defaultUiLanguage();
// The code itself if it is offered, else the default.
QString normalizeUiLanguage(const QString &code);

// Installs the translators of a language in place of the previous ones. Every widget then receives
// QEvent::LanguageChange. Returns the language now in use.
QString setUiLanguage(const QString &code);
QString currentUiLanguage();

// Settings key of the chosen language.
inline QString languageSettingsKey()
{
    return QStringLiteral("language");
}
