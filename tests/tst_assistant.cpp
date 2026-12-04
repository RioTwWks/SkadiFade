#include <QtTest>

#include <QDir>
#include <QSettings>
#include <QSignalSpy>
#include <QStandardPaths>

#include "core/assistant.h"
#include "core/settings.h"

class TestAssistant : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void endpointUrl();
    void noApiKeyError();
};

void TestAssistant::initTestCase() {
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope,
                       QDir::tempPath() + QStringLiteral("/skadifade-test-assistant"));
    QStandardPaths::setTestModeEnabled(true);
}

void TestAssistant::endpointUrl() {
    Settings s;
    Assistant a(&s);
    QCOMPARE(a.endpointUrl(), QStringLiteral("https://api.deepseek.com/v1/chat/completions"));

    // trailing slash is stripped
    s.setAssistantBaseUrl(QStringLiteral("http://localhost:11434/v1/"));
    QCOMPARE(a.endpointUrl(), QStringLiteral("http://localhost:11434/v1/chat/completions"));
}

void TestAssistant::noApiKeyError() {
    Settings s;
    s.setApiKey(QString());
    qunsetenv("OPENAI_API_KEY");

    Assistant a(&s);
    QSignalSpy spy(&a, &Assistant::errorOccurred);
    a.send(QStringLiteral("hello"));

    QCOMPARE(spy.count(), 1);
    QVERIFY(spy.takeFirst().at(0).toString().contains(QStringLiteral("API key")));
}

QTEST_MAIN(TestAssistant)
#include "tst_assistant.moc"
