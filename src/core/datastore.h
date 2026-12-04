#pragma once

#include <QDateTime>
#include <QList>
#include <QObject>
#include <QString>

// A single bookmarked URL.
struct Bookmark {
    QString url;
    QString title;
    QDateTime added;
};

// A single history entry.
struct HistoryEntry {
    QString url;
    QString title;
    int visitCount = 1;
    QDateTime lastVisited;
};

// Persistent storage for bookmarks and browsing history. Lives in the shared
// core layer (no UI dependencies) so it stays reusable across platforms.
class DataStore : public QObject {
    Q_OBJECT

public:
    explicit DataStore(QObject* parent = nullptr);
    DataStore(const QString& filePath, QObject* parent = nullptr);

    void recordVisit(const QString& url, const QString& title);
    QList<HistoryEntry> recentHistory(int limit = 50) const;
    void clearHistory();

    void addBookmark(const QString& url, const QString& title);
    void removeBookmark(const QString& url);
    bool isBookmarked(const QString& url) const;
    QList<Bookmark> bookmarks() const;

signals:
    void historyChanged();
    void bookmarksChanged();

private:
    void load();
    void save();

    QString m_filePath;
    QList<Bookmark> m_bookmarks;
    QList<HistoryEntry> m_history;  // most recent first
};
