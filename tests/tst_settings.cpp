#include <QtTest>

#include <QDir>
#include <QSettings>

#include "core/settings.h"

class TestSettings : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void defaults();
    void searchUrl();
    void persistence();
};

void TestSettings::initTestCase() {
    // Redirect QSettings (INI) to a temp dir so tests don't touch real config.
    const QString tmp = QDir::tempPath() + QStringLiteral("/skadifade-test-settings");
    QDir(tmp).removeRecursively();
    QDir().mkpath(tmp);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, tmp);
}

void TestSettings::defaults() {
    Settings s;
    QCOMPARE(s.homepage(), QStringLiteral("about:blank"));
    QCOMPARE(s.searchEngine(), SearchEngine::DuckDuckGo);
    QCOMPARE(s.theme(), Theme::System);
}

void TestSettings::searchUrl() {
    Settings s;
    s.setSearchEngine(SearchEngine::DuckDuckGo);
    QVERIFY(s.searchUrl(QStringLiteral("hello")).contains(QStringLiteral("duckduckgo.com")));
    s.setSearchEngine(SearchEngine::Google);
    QVERIFY(s.searchUrl(QStringLiteral("test")).contains(QStringLiteral("google.com")));
    s.setSearchEngine(SearchEngine::Bing);
    QVERIFY(s.searchUrl(QStringLiteral("test")).contains(QStringLiteral("bing.com")));
    s.setSearchEngine(SearchEngine::Yandex);
    QVERIFY(s.searchUrl(QStringLiteral("test")).contains(QStringLiteral("yandex.com")));
    // query is URL-encoded
    QVERIFY(s.searchUrl(QStringLiteral("a b")).contains(QStringLiteral("a%20b")));
}

void TestSettings::persistence() {
    Settings s;
    s.setHomepage(QStringLiteral("https://example.com"));
    s.setSearchEngine(SearchEngine::Bing);
    s.setTheme(Theme::Dark);

    Settings reloaded;
    QCOMPARE(reloaded.homepage(), QStringLiteral("https://example.com"));
    QCOMPARE(reloaded.searchEngine(), SearchEngine::Bing);
    QCOMPARE(reloaded.theme(), Theme::Dark);
}

QTEST_MAIN(TestSettings)
#include "tst_settings.moc"
