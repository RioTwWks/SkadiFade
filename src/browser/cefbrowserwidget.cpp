#include "browser/cefbrowserwidget.h"

#include <QVBoxLayout>

#include <QCefView.h>

CefBrowserWidget::CefBrowserWidget(QWidget* parent) : BrowserWidget(parent) {
    m_view = new QCefView(this);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(m_view);

    connect(m_view, &QCefView::titleChanged, this, [this](const QString& title) {
        m_title = title;
        emit titleChanged(m_title);
    });

    connect(m_view, &QCefView::addressChanged, this,
            [this](const QCefFrameId& frameId, const QString& url) {
                if (frameId == QCefView::MainFrameID) {
                    m_url = QUrl(url);
                    emit urlChanged(m_url);
                }
            });

    connect(m_view, &QCefView::loadingStateChanged, this,
            [this](const QCefBrowserId& browserId, bool isLoading, bool canGoBack,
                   bool canGoForward) {
                Q_UNUSED(browserId);
                m_canGoBack = canGoBack;
                m_canGoForward = canGoForward;
                emit loadingChanged(isLoading);
                emit historyChanged();
            });
}

CefBrowserWidget::~CefBrowserWidget() = default;

void CefBrowserWidget::navigate(const QUrl& url) {
    m_view->navigateToUrl(url.toString());
}

void CefBrowserWidget::goBack() {
    m_view->browserGoBack();
}

void CefBrowserWidget::goForward() {
    m_view->browserGoForward();
}

void CefBrowserWidget::reload() {
    m_view->browserReload();
}

bool CefBrowserWidget::canGoBack() const {
    return m_canGoBack;
}

bool CefBrowserWidget::canGoForward() const {
    return m_canGoForward;
}

QString CefBrowserWidget::title() const {
    return m_title;
}

QUrl CefBrowserWidget::url() const {
    return m_url;
}
