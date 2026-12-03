#pragma once

#include <QUrl>
#include <QWidget>

// Abstract browser view. Concrete implementations embed a real engine (QCefView
// in the future); the rest of the app depends only on this interface and never
// touches engine/CEF APIs directly.
class BrowserWidget : public QWidget {
    Q_OBJECT

public:
    explicit BrowserWidget(QWidget* parent = nullptr) : QWidget(parent) {}
    ~BrowserWidget() override = default;

    virtual void navigate(const QUrl& url) = 0;
    virtual void goBack() = 0;
    virtual void goForward() = 0;
    virtual void reload() = 0;

    virtual bool canGoBack() const = 0;
    virtual bool canGoForward() const = 0;

    virtual QString title() const = 0;
    virtual QUrl url() const = 0;

signals:
    void titleChanged(const QString& title);
    void urlChanged(const QUrl& url);
    void loadingChanged(bool isLoading);
    void historyChanged();
};
