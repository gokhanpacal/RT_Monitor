#pragma once

// Light (white) and dark (black) color themes on top of the Fusion style.

#include <QString>

enum class Theme { Light, Dark };

void applyTheme(Theme theme);

// "light" / "dark", as stored in the settings
QString themeKey(Theme theme);
Theme themeFromKey(const QString &key);
