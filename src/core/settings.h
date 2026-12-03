#pragma once

#include <QObject>
#include <QString>
#include <QStringList>

enum class SearchEngine { DuckDuckGo, Google, Bing, Yandex };
enum class Theme { System, Light, Dark };

// Application preferences (homepage, search engine, theme). Lives in the shared
// core layer and persists via QSettings.
class Settings : public QObject {
    Q_OBJECT

public:
    explicit Settings(QObject* parent = nullptr);

    QString homepage() const;
    void setHomepage(const QString& url);

    SearchEngine searchEngine() const;
    void setSearchEngine(SearchEngine engine);
    QString searchUrl(const QString& query) const;

    Theme theme() const;
    void setTheme(Theme theme);

    static QStringList searchEngineNames();
    static QStringList themeNames();

signals:
    void changed();

private:
    QString m_homepage = QStringLiteral("about:blank");
    SearchEngine m_searchEngine = SearchEngine::DuckDuckGo;
    Theme m_theme = Theme::System;
};
