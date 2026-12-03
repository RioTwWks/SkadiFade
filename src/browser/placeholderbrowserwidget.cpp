#include "browser/placeholderbrowserwidget.h"

#include <QLabel>
#include <QVBoxLayout>

PlaceholderBrowserWidget::PlaceholderBrowserWidget(QWidget* parent)
    : BrowserWidget(parent),
      m_url(QStringLiteral("about:blank")),
      m_title(tr("New Tab")) {
    auto* layout = new QVBoxLayout(this);
    m_label = new QLabel(this);
    m_label->setAlignment(Qt::AlignCenter);
    m_label->setWordWrap(true);
    layout->addWidget(m_label);
    updateLabel();
}

void PlaceholderBrowserWidget::navigate(const QUrl& url) {
    m_url = url;
    m_title = url.toString();
    updateLabel();
    emit urlChanged(m_url);
    emit titleChanged(m_title);
}

void PlaceholderBrowserWidget::goBack() {}

void PlaceholderBrowserWidget::goForward() {}

void PlaceholderBrowserWidget::reload() {
    navigate(m_url);
}

bool PlaceholderBrowserWidget::canGoBack() const {
    return false;
}

bool PlaceholderBrowserWidget::canGoForward() const {
    return false;
}

QString PlaceholderBrowserWidget::title() const {
    return m_title;
}

QUrl PlaceholderBrowserWidget::url() const {
    return m_url;
}

void PlaceholderBrowserWidget::updateLabel() {
    m_label->setText(
        tr("Placeholder browser - QCefView is not wired in yet.\n\nCurrent URL: %1")
            .arg(m_url.toString()));
}
