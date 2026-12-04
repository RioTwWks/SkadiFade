#include "core/datastore.h"

#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>

namespace {
constexpr int kMaxHistoryEntries = 1000;
}

DataStore::DataStore(QObject* parent) : DataStore(QString(), parent) {}

DataStore::DataStore(const QString& filePath, QObject* parent) : QObject(parent) {
    if (filePath.isEmpty()) {
        const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
        QDir().mkpath(dir);
        m_filePath = dir + QStringLiteral("/data.json");
    } else {
        m_filePath = filePath;
    }
    load();
}

void DataStore::load() {
    QFile file(m_filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return;  // First run, no data yet.
    }
    const QJsonObject root = QJsonDocument::fromJson(file.readAll()).object();

    m_bookmarks.clear();
    const QJsonArray bookmarks = root.value(QStringLiteral("bookmarks")).toArray();
    for (const QJsonValue& v : bookmarks) {
        const QJsonObject o = v.toObject();
        m_bookmarks.append({o.value(QStringLiteral("url")).toString(),
                            o.value(QStringLiteral("title")).toString(),
                            QDateTime::fromString(o.value(QStringLiteral("added")).toString(), Qt::ISODate)});
    }

    m_history.clear();
    const QJsonArray history = root.value(QStringLiteral("history")).toArray();
    for (const QJsonValue& v : history) {
        const QJsonObject o = v.toObject();
        m_history.append({o.value(QStringLiteral("url")).toString(),
                          o.value(QStringLiteral("title")).toString(),
                          o.value(QStringLiteral("visitCount")).toInt(1),
                          QDateTime::fromString(o.value(QStringLiteral("lastVisited")).toString(), Qt::ISODate)});
    }
}

void DataStore::save() {
    QJsonArray bookmarks;
    for (const Bookmark& b : m_bookmarks) {
        bookmarks.append(QJsonObject{{QStringLiteral("url"), b.url},
                                     {QStringLiteral("title"), b.title},
                                     {QStringLiteral("added"), b.added.toString(Qt::ISODate)}});
    }

    QJsonArray history;
    for (const HistoryEntry& h : m_history) {
        history.append(QJsonObject{{QStringLiteral("url"), h.url},
                                   {QStringLiteral("title"), h.title},
                                   {QStringLiteral("visitCount"), h.visitCount},
                                   {QStringLiteral("lastVisited"), h.lastVisited.toString(Qt::ISODate)}});
    }

    const QJsonObject root{{QStringLiteral("bookmarks"), bookmarks},
                           {QStringLiteral("history"), history}};

    QFile file(m_filePath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        file.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    }
}

void DataStore::recordVisit(const QString& url, const QString& title) {
    if (url.isEmpty() || url == QStringLiteral("about:blank")) {
        return;
    }

    const QDateTime now = QDateTime::currentDateTime();
    for (int i = 0; i < m_history.size(); ++i) {
        if (m_history[i].url == url) {
            HistoryEntry entry = m_history.takeAt(i);
            ++entry.visitCount;
            entry.lastVisited = now;
            if (!title.isEmpty()) {
                entry.title = title;
            }
            m_history.prepend(entry);
            save();
            emit historyChanged();
            return;
        }
    }

    m_history.prepend({url, title, 1, now});
    while (m_history.size() > kMaxHistoryEntries) {
        m_history.removeLast();
    }
    save();
    emit historyChanged();
}

QList<HistoryEntry> DataStore::recentHistory(int limit) const {
    return m_history.mid(0, limit);
}

void DataStore::clearHistory() {
    m_history.clear();
    save();
    emit historyChanged();
}

void DataStore::addBookmark(const QString& url, const QString& title) {
    if (url.isEmpty() || isBookmarked(url)) {
        return;
    }
    m_bookmarks.append({url, title, QDateTime::currentDateTime()});
    save();
    emit bookmarksChanged();
}

void DataStore::removeBookmark(const QString& url) {
    for (int i = 0; i < m_bookmarks.size(); ++i) {
        if (m_bookmarks[i].url == url) {
            m_bookmarks.removeAt(i);
            save();
            emit bookmarksChanged();
            return;
        }
    }
}

bool DataStore::isBookmarked(const QString& url) const {
    for (const Bookmark& b : m_bookmarks) {
        if (b.url == url) {
            return true;
        }
    }
    return false;
}

QList<Bookmark> DataStore::bookmarks() const {
    return m_bookmarks;
}
