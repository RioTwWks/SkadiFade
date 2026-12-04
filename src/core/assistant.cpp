#include "core/assistant.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>

#include "core/settings.h"

Assistant::Assistant(Settings* settings, QObject* parent)
    : QObject(parent), m_settings(settings), m_network(new QNetworkAccessManager(this)) {}

bool Assistant::busy() const {
    return m_activeReply != nullptr;
}

QString Assistant::endpointUrl() const {
    QString base = m_settings->assistantBaseUrl();
    while (base.endsWith(QLatin1Char('/'))) {
        base.chop(1);
    }
    return base + QStringLiteral("/chat/completions");
}

void Assistant::send(const QString& message) {
    if (busy()) {
        emit errorOccurred(tr("A request is already in progress."));
        return;
    }

    const QString apiKey = m_settings->resolveApiKey();
    if (apiKey.isEmpty()) {
        emit errorOccurred(tr("No API key configured. Set OPENAI_API_KEY or add it in Settings."));
        return;
    }

    QNetworkRequest request{QUrl(endpointUrl())};
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    request.setRawHeader("Authorization", "Bearer " + apiKey.toUtf8());
    request.setTransferTimeout(60000);

    QJsonArray messages;
    messages.append(QJsonObject{{QStringLiteral("role"), QStringLiteral("user")},
                                {QStringLiteral("content"), message}});
    QJsonObject body;
    body.insert(QStringLiteral("model"), m_settings->assistantModel());
    body.insert(QStringLiteral("messages"), messages);
    body.insert(QStringLiteral("stream"), false);

    m_activeReply = m_network->post(request, QJsonDocument(body).toJson(QJsonDocument::Compact));
    emit busyChanged(true);
    connect(m_activeReply, &QNetworkReply::finished, this, &Assistant::onFinished);
}

void Assistant::onFinished() {
    QNetworkReply* reply = m_activeReply;
    m_activeReply = nullptr;
    emit busyChanged(false);

    const QByteArray data = reply->readAll();

    if (reply->error() != QNetworkReply::NoError) {
        QString message = extractErrorMessage(data);
        if (message.isEmpty()) {
            message = reply->errorString();
        }
        emit errorOccurred(message);
    } else {
        const QString content = extractContent(data);
        if (content.isEmpty()) {
            emit errorOccurred(tr("Unexpected response from the API."));
        } else {
            emit replyReady(content);
        }
    }

    reply->deleteLater();
}

QString Assistant::extractContent(const QByteArray& data) {
    const QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        return {};
    }
    const QJsonArray choices = doc.object().value(QStringLiteral("choices")).toArray();
    if (choices.isEmpty()) {
        return {};
    }
    return choices.first()
        .toObject()
        .value(QStringLiteral("message"))
        .toObject()
        .value(QStringLiteral("content"))
        .toString();
}

QString Assistant::extractErrorMessage(const QByteArray& data) {
    const QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        return {};
    }
    return doc.object()
        .value(QStringLiteral("error"))
        .toObject()
        .value(QStringLiteral("message"))
        .toString();
}
