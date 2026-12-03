#pragma once

#include "browser/browserwidget.h"

class QLabel;

// Temporary stand-in for the real QCefView-backed widget. Renders the current
// URL as text so the browser shell is usable before CEF is integrated.
class PlaceholderBrowserWidget : public BrowserWidget {
    Q_OBJECT

public:
    explicit PlaceholderBrowserWidget(QWidget* parent = nullptr);

    void navigate(const QUrl& url) override;
    void goBack() override;
    void goForward() override;
    void reload() override;

    bool canGoBack() const override;
    bool canGoForward() const override;

    QString title() const override;
    QUrl url() const override;

private:
    void updateLabel();

    QLabel* m_label = nullptr;
    QUrl m_url;
    QString m_title;
};
