#pragma once

#include <QObject>
#include <QString>

class QNetworkAccessManager;
class QNetworkReply;
class Settings;

// Provider-agnostic client for OpenAI-compatible chat-completions APIs
// (DeepSeek, OpenAI, Ollama, LM Studio, ...). The endpoint and model come from
// Settings, so switching providers is a config change, not a code change.
class Assistant : public QObject {
    Q_OBJECT

public:
    explicit Assistant(Settings* settings, QObject* parent = nullptr);

    bool busy() const;

    // Sends a single user message; replyReady/errorOccurred is emitted when done.
    void send(const QString& message);

    // The full chat-completions endpoint URL for the current settings.
    QString endpointUrl() const;

signals:
    void replyReady(const QString& reply);
    void errorOccurred(const QString& error);
    void busyChanged(bool busy);

private:
    void onFinished();
    static QString extractContent(const QByteArray& data);
    static QString extractErrorMessage(const QByteArray& data);

    Settings* m_settings;
    QNetworkAccessManager* m_network = nullptr;
    QNetworkReply* m_activeReply = nullptr;
};
