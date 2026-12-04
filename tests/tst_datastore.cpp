#include <QtTest>
#include <QTemporaryDir>

#include "core/datastore.h"

class TestDataStore : public QObject {
    Q_OBJECT

private slots:
    void recordAndHistory();
    void visitCountAndOrder();
    void bookmarks();
    void persistence();
};

void TestDataStore::recordAndHistory() {
    QTemporaryDir dir;
    DataStore store(dir.filePath(QStringLiteral("data.json")));

    QVERIFY(store.recentHistory().isEmpty());

    store.recordVisit(QStringLiteral("https://example.com"), QStringLiteral("Example"));
    QCOMPARE(store.recentHistory().size(), 1);
    QCOMPARE(store.recentHistory().first().url, QStringLiteral("https://example.com"));
    QCOMPARE(store.recentHistory().first().title, QStringLiteral("Example"));

    // about:blank and empty URLs are ignored
    store.recordVisit(QStringLiteral("about:blank"), QString());
    store.recordVisit(QString(), QString());
    QCOMPARE(store.recentHistory().size(), 1);
}

void TestDataStore::visitCountAndOrder() {
    QTemporaryDir dir;
    DataStore store(dir.filePath(QStringLiteral("data.json")));

    store.recordVisit(QStringLiteral("https://a.com"), QStringLiteral("A"));
    store.recordVisit(QStringLiteral("https://b.com"), QStringLiteral("B"));
    store.recordVisit(QStringLiteral("https://a.com"), QStringLiteral("A again"));

    const auto history = store.recentHistory();
    QCOMPARE(history.size(), 2);
    // most recent first, visit count incremented, title updated
    QCOMPARE(history.first().url, QStringLiteral("https://a.com"));
    QCOMPARE(history.first().visitCount, 2);
    QCOMPARE(history.first().title, QStringLiteral("A again"));
    QCOMPARE(history.last().url, QStringLiteral("https://b.com"));
}

void TestDataStore::bookmarks() {
    QTemporaryDir dir;
    DataStore store(dir.filePath(QStringLiteral("data.json")));

    QVERIFY(!store.isBookmarked(QStringLiteral("https://example.com")));

    store.addBookmark(QStringLiteral("https://example.com"), QStringLiteral("Example"));
    QVERIFY(store.isBookmarked(QStringLiteral("https://example.com")));
    QCOMPARE(store.bookmarks().size(), 1);

    // duplicate bookmark is ignored
    store.addBookmark(QStringLiteral("https://example.com"), QStringLiteral("Example"));
    QCOMPARE(store.bookmarks().size(), 1);

    store.removeBookmark(QStringLiteral("https://example.com"));
    QVERIFY(!store.isBookmarked(QStringLiteral("https://example.com")));
    QVERIFY(store.bookmarks().isEmpty());
}

void TestDataStore::persistence() {
    QTemporaryDir dir;
    const QString path = dir.filePath(QStringLiteral("data.json"));
    {
        DataStore store(path);
        store.addBookmark(QStringLiteral("https://example.com"), QStringLiteral("Example"));
        store.recordVisit(QStringLiteral("https://example.com"), QStringLiteral("Example"));
    }
    // reload from disk
    DataStore store(path);
    QCOMPARE(store.bookmarks().size(), 1);
    QCOMPARE(store.recentHistory().size(), 1);
    QVERIFY(store.isBookmarked(QStringLiteral("https://example.com")));
}

QTEST_MAIN(TestDataStore)
#include "tst_datastore.moc"
