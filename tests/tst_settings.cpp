#include <QtTest>

#include <QDir>
#include <QFile>
#include <QSettings>
#include <QStandardPaths>
#include <QTemporaryDir>

#include "core/settings.h"

class TestSettings : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void defaults();
    void searchUrl();
    void persistence();
    void assistantConfig();
    void apiKeyResolution();
    void envFileParsing();
};

void TestSettings::initTestCase() {
    // Redirect QSettings (INI) and standard paths to temp locations so tests
    // don't touch the real config or app data.
    const QString tmp = QDir::tempPath() + QStringLiteral("/skadifade-test-settings");
    QDir(tmp).removeRecursively();
    QDir().mkpath(tmp);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, tmp);
    QStandardPaths::setTestModeEnabled(true);
}

void TestSettings::defaults() {
    Settings s;
    QCOMPARE(s.homepage(), QStringLiteral("about:blank"));
    QCOMPARE(s.searchEngine(), SearchEngine::DuckDuckGo);
    QCOMPARE(s.theme(), Theme::System);
    QCOMPARE(s.assistantBaseUrl(), QStringLiteral("https://api.deepseek.com/v1"));
    QCOMPARE(s.assistantModel(), QStringLiteral("deepseek-chat"));
    QVERIFY(s.apiKey().isEmpty());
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

void TestSettings::assistantConfig() {
    Settings s;
    s.setAssistantBaseUrl(QStringLiteral("http://localhost:11434/v1"));
    s.setAssistantModel(QStringLiteral("llama3"));

    Settings reloaded;
    QCOMPARE(reloaded.assistantBaseUrl(), QStringLiteral("http://localhost:11434/v1"));
    QCOMPARE(reloaded.assistantModel(), QStringLiteral("llama3"));
}

void TestSettings::apiKeyResolution() {
    Settings s;
    s.setApiKey(QStringLiteral("sk-settings"));

    qunsetenv("OPENAI_API_KEY");
    QCOMPARE(s.resolveApiKey(), QStringLiteral("sk-settings"));

    qputenv("OPENAI_API_KEY", "sk-env");
    QCOMPARE(s.resolveApiKey(), QStringLiteral("sk-env"));

    qunsetenv("OPENAI_API_KEY");
}

void TestSettings::envFileParsing() {
    QTemporaryDir dir;
    const QString path = dir.filePath(QStringLiteral(".env"));
    QFile f(path);
    QVERIFY(f.open(QIODevice::WriteOnly | QIODevice::Truncate));
    f.write("# comment\nOPENAI_API_KEY=\"sk-from-file\"\nOTHER=1\n");
    f.close();

    QCOMPARE(Settings::readEnvFile(path), QStringLiteral("sk-from-file"));

    // missing file -> empty
    QCOMPARE(Settings::readEnvFile(dir.filePath(QStringLiteral("missing.env"))), QString());
}

QTEST_MAIN(TestSettings)
#include "tst_settings.moc"
