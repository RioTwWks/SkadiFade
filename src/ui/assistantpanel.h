#pragma once

#include <QWidget>

class QLineEdit;
class QPushButton;
class QTextEdit;
class Assistant;

class AssistantPanel : public QWidget {
    Q_OBJECT

public:
    explicit AssistantPanel(Assistant* assistant, QWidget* parent = nullptr);

private slots:
    void send();
    void onReplyReady(const QString& reply);
    void onError(const QString& error);
    void onBusyChanged(bool busy);

private:
    Assistant* m_assistant;
    QTextEdit* m_history;
    QLineEdit* m_input;
    QPushButton* m_sendButton;
};
