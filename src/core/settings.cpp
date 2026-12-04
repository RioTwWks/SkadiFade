#include "core/settings.h"

#include <QSettings>
#include <QUrl>

#include "core/appinfo.h"

namespace {

// Portable INI-file settings (UserScope) instead of the platform default
// (registry on Windows). Also makes QSettings redirectable in unit tests via
// QSettings::setPath.
QSettings makeSettings() {
    return QSettings(QSettings::IniFormat, QSettings::UserScope,
                     QString::fromLatin1(core::kOrgName), QString::fromLatin1(core::kAppName));
}

} // namespace

Settings::Settings(QObject* parent) : QObject(parent) {
    const QSettings s = makeSettings();
    m_homepage = s.value(QStringLiteral("homepage"), m_homepage).toString();
    m_searchEngine = static_cast<SearchEngine>(
        s.value(QStringLiteral("searchEngine"), static_cast<int>(m_searchEngine)).toInt());
    m_theme = static_cast<Theme>(s.value(QStringLiteral("theme"), static_cast<int>(m_theme)).toInt());
}

QString Settings::homepage() const {
    return m_homepage;
}

void Settings::setHomepage(const QString& url) {
    if (m_homepage == url) {
        return;
    }
    m_homepage = url;
    makeSettings().setValue(QStringLiteral("homepage"), url);
    emit changed();
}

SearchEngine Settings::searchEngine() const {
    return m_searchEngine;
}

void Settings::setSearchEngine(SearchEngine engine) {
    if (m_searchEngine == engine) {
        return;
    }
    m_searchEngine = engine;
    makeSettings().setValue(QStringLiteral("searchEngine"), static_cast<int>(engine));
    emit changed();
}

QString Settings::searchUrl(const QString& query) const {
    const QString encoded = QString::fromUtf8(QUrl::toPercentEncoding(query));
    switch (m_searchEngine) {
        case SearchEngine::DuckDuckGo:
            return QStringLiteral("https://duckduckgo.com/?q=%1").arg(encoded);
        case SearchEngine::Google:
            return QStringLiteral("https://www.google.com/search?q=%1").arg(encoded);
        case SearchEngine::Bing:
            return QStringLiteral("https://www.bing.com/search?q=%1").arg(encoded);
        case SearchEngine::Yandex:
            return QStringLiteral("https://yandex.com/search/?text=%1").arg(encoded);
    }
    return {};
}

Theme Settings::theme() const {
    return m_theme;
}

void Settings::setTheme(Theme theme) {
    if (m_theme == theme) {
        return;
    }
    m_theme = theme;
    makeSettings().setValue(QStringLiteral("theme"), static_cast<int>(theme));
    emit changed();
}

QStringList Settings::searchEngineNames() {
    return {QStringLiteral("DuckDuckGo"), QStringLiteral("Google"),
            QStringLiteral("Bing"), QStringLiteral("Yandex")};
}

QStringList Settings::themeNames() {
    return {QStringLiteral("System"), QStringLiteral("Light"), QStringLiteral("Dark")};
}
