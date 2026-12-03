#pragma once

#include "browser/browserwidget.h"

class QCefView;

// QCefView-backed implementation of BrowserWidget. This is the seam where the
// Chromium Embedded Framework plugs into the app; the rest of the UI never
// touches QCefView/CEF APIs directly.
class CefBrowserWidget : public BrowserWidget {
    Q_OBJECT

public:
    explicit CefBrowserWidget(QWidget* parent = nullptr);
    ~CefBrowserWidget() override;

    void navigate(const QUrl& url) override;
    void goBack() override;
    void goForward() override;
    void reload() override;

    bool canGoBack() const override;
    bool canGoForward() const override;

    QString title() const override;
    QUrl url() const override;

private:
    QCefView* m_view = nullptr;
    QString m_title;
    QUrl m_url;
    bool m_canGoBack = false;
    bool m_canGoForward = false;
};
