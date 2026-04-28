#include "ThemeManager.h"

Theme ThemeManager::s_theme = Theme::light();

const Theme& ThemeManager::current() {
    return s_theme;
}

void ThemeManager::setCurrent(const Theme& theme) {
    s_theme = theme;
}
