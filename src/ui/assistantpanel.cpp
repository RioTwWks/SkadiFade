#include "ui/assistantpanel.h"

#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>

#include "core/assistant.h"

AssistantPanel::AssistantPanel(Assistant* assistant, QWidget* parent)
    : QWidget(parent), m_assistant(assistant) {
    auto* layout = new QVBoxLayout(this);

    m_history = new QTextEdit(this);
    m_history->setReadOnly(true);
    m_history->setPlaceholderText(tr("Ask me anything..."));
    layout->addWidget(m_history, 1);

    auto* inputRow = new QHBoxLayout();
    m_input = new QLineEdit(this);
    m_input->setPlaceholderText(tr("Message"));
    inputRow->addWidget(m_input, 1);

    m_sendButton = new QPushButton(tr("Send"), this);
    inputRow->addWidget(m_sendButton, 0);

    layout->addLayout(inputRow);

    connect(m_sendButton, &QPushButton::clicked, this, &AssistantPanel::send);
    connect(m_input, &QLineEdit::returnPressed, this, &AssistantPanel::send);
    connect(m_assistant, &Assistant::replyReady, this, &AssistantPanel::onReplyReady);
    connect(m_assistant, &Assistant::errorOccurred, this, &AssistantPanel::onError);
    connect(m_assistant, &Assistant::busyChanged, this, &AssistantPanel::onBusyChanged);
}

void AssistantPanel::send() {
    const QString text = m_input->text().trimmed();
    if (text.isEmpty() || m_assistant->busy()) {
        return;
    }
    m_input->clear();
    m_history->append(QStringLiteral("<b>You:</b> ") + text.toHtmlEscaped());
    m_assistant->send(text);
}

void AssistantPanel::onReplyReady(const QString& reply) {
    m_history->append(QStringLiteral("<b>Assistant:</b> ") + reply.toHtmlEscaped());
}

void AssistantPanel::onError(const QString& error) {
    m_history->append(QStringLiteral("<span style=\"color:#c62828\"><b>Error:</b> ") +
                      error.toHtmlEscaped() + QStringLiteral("</span>"));
}

void AssistantPanel::onBusyChanged(bool busy) {
    m_sendButton->setEnabled(!busy);
    m_input->setEnabled(!busy);
}
