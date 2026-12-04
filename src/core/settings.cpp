#include "core/settings.h"

#include <QDir>
#include <QFile>
#include <QSettings>
#include <QStandardPaths>
#include <QTextStream>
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
    m_assistantBaseUrl = s.value(QStringLiteral("assistantBaseUrl"), m_assistantBaseUrl).toString();
    m_assistantModel = s.value(QStringLiteral("assistantModel"), m_assistantModel).toString();
    m_apiKey = s.value(QStringLiteral("apiKey"), m_apiKey).toString();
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

QString Settings::assistantBaseUrl() const {
    return m_assistantBaseUrl;
}

void Settings::setAssistantBaseUrl(const QString& url) {
    if (m_assistantBaseUrl == url) {
        return;
    }
    m_assistantBaseUrl = url;
    makeSettings().setValue(QStringLiteral("assistantBaseUrl"), url);
    emit changed();
}

QString Settings::assistantModel() const {
    return m_assistantModel;
}

void Settings::setAssistantModel(const QString& model) {
    if (m_assistantModel == model) {
        return;
    }
    m_assistantModel = model;
    makeSettings().setValue(QStringLiteral("assistantModel"), model);
    emit changed();
}

QString Settings::apiKey() const {
    return m_apiKey;
}

void Settings::setApiKey(const QString& key) {
    if (m_apiKey == key) {
        return;
    }
    m_apiKey = key;
    makeSettings().setValue(QStringLiteral("apiKey"), key);
    emit changed();
}

QString Settings::readEnvFile(const QString& path) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    QTextStream in(&file);
    while (!in.atEnd()) {
        const QString line = in.readLine().trimmed();
        if (line.isEmpty() || line.startsWith(QLatin1Char('#'))) {
            continue;
        }
        const int eq = line.indexOf(QLatin1Char('='));
        if (eq <= 0) {
            continue;
        }
        if (line.left(eq).trimmed() == QLatin1String("OPENAI_API_KEY")) {
            QString value = line.mid(eq + 1).trimmed();
            if (value.size() >= 2 && value.startsWith(QLatin1Char('"')) &&
                value.endsWith(QLatin1Char('"'))) {
                value = value.mid(1, value.size() - 2);
            }
            return value;
        }
    }
    return {};
}

QString Settings::resolveApiKey() const {
    const QString env = qEnvironmentVariable("OPENAI_API_KEY");
    if (!env.isEmpty()) {
        return env;
    }

    const QString fromFile = readEnvFile(
        QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) +
        QStringLiteral("/.env"));
    if (!fromFile.isEmpty()) {
        return fromFile;
    }

    return m_apiKey;
}

QStringList Settings::searchEngineNames() {
    return {QStringLiteral("DuckDuckGo"), QStringLiteral("Google"),
            QStringLiteral("Bing"), QStringLiteral("Yandex")};
}

QStringList Settings::themeNames() {
    return {QStringLiteral("System"), QStringLiteral("Light"), QStringLiteral("Dark")};
}
