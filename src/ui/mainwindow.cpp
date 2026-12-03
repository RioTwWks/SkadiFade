#include "ui/mainwindow.h"

#include <QHBoxLayout>
#include <QKeySequence>
#include <QLineEdit>
#include <QShortcut>
#include <QStackedWidget>
#include <QStyle>
#include <QTabBar>
#include <QToolBar>
#include <QToolButton>
#include <QVBoxLayout>

#include "browser/browserwidget.h"
#include "browser/cefbrowserwidget.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(QStringLiteral("SkadiFade"));

    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    auto* tabRow = new QHBoxLayout();
    tabRow->setContentsMargins(0, 0, 0, 0);
    tabRow->setSpacing(0);

    m_tabBar = new QTabBar(central);
    m_tabBar->setTabsClosable(true);
    m_tabBar->setUsesScrollButtons(true);
    m_tabBar->setExpanding(false);
    tabRow->addWidget(m_tabBar, 1);

    m_newTabButton = new QToolButton(central);
    m_newTabButton->setText(QStringLiteral("+"));
    m_newTabButton->setToolTip(tr("New tab (Ctrl+T)"));
    tabRow->addWidget(m_newTabButton, 0);

    layout->addLayout(tabRow);

    m_stack = new QStackedWidget(central);
    layout->addWidget(m_stack);

    setCentralWidget(central);

    auto* toolbar = addToolBar(QStringLiteral("Navigation"));
    toolbar->setMovable(false);

    m_backButton = new QToolButton(toolbar);
    m_backButton->setIcon(style()->standardIcon(QStyle::SP_ArrowBack));
    m_backButton->setToolTip(tr("Back"));
    toolbar->addWidget(m_backButton);

    m_forwardButton = new QToolButton(toolbar);
    m_forwardButton->setIcon(style()->standardIcon(QStyle::SP_ArrowForward));
    m_forwardButton->setToolTip(tr("Forward"));
    toolbar->addWidget(m_forwardButton);

    m_reloadButton = new QToolButton(toolbar);
    m_reloadButton->setIcon(style()->standardIcon(QStyle::SP_BrowserReload));
    m_reloadButton->setToolTip(tr("Reload"));
    toolbar->addWidget(m_reloadButton);

    m_addressBar = new QLineEdit(toolbar);
    m_addressBar->setPlaceholderText(tr("Enter a URL"));
    m_addressBar->setClearButtonEnabled(true);
    toolbar->addWidget(m_addressBar);

    connect(m_backButton, &QToolButton::clicked, this, [this]() {
        if (auto* b = currentBrowser()) {
            b->goBack();
        }
    });
    connect(m_forwardButton, &QToolButton::clicked, this, [this]() {
        if (auto* b = currentBrowser()) {
            b->goForward();
        }
    });
    connect(m_reloadButton, &QToolButton::clicked, this, [this]() {
        if (auto* b = currentBrowser()) {
            b->reload();
        }
    });
    connect(m_addressBar, &QLineEdit::returnPressed, this, &MainWindow::navigateToAddress);

    connect(m_newTabButton, &QToolButton::clicked, this, &MainWindow::openNewTab);

    connect(m_tabBar, &QTabBar::currentChanged, this, &MainWindow::onCurrentTabChanged);
    connect(m_tabBar, &QTabBar::tabCloseRequested, this, &MainWindow::closeTab);

    auto* newTabShortcut = new QShortcut(QKeySequence(QStringLiteral("Ctrl+T")), this);
    connect(newTabShortcut, &QShortcut::activated, this, &MainWindow::openNewTab);
    auto* closeTabShortcut = new QShortcut(QKeySequence(QStringLiteral("Ctrl+W")), this);
    connect(closeTabShortcut, &QShortcut::activated, this, [this]() {
        closeTab(m_tabBar->currentIndex());
    });

    openNewTab();
    updateNavigationState();
}

BrowserWidget* MainWindow::createBrowserWidget() {
    return new CefBrowserWidget(this);
}

BrowserWidget* MainWindow::currentBrowser() const {
    return qobject_cast<BrowserWidget*>(m_stack->currentWidget());
}

void MainWindow::connectBrowser(BrowserWidget* browser) {
    connect(browser, &BrowserWidget::titleChanged, this, [this, browser](const QString& title) {
        const int index = m_stack->indexOf(browser);
        if (index >= 0) {
            m_tabBar->setTabText(index, title.isEmpty() ? tr("New Tab") : title);
        }
    });

    connect(browser, &BrowserWidget::urlChanged, this, [this, browser](const QUrl& url) {
        if (browser == currentBrowser()) {
            m_addressBar->setText(url.toString());
        }
    });

    connect(browser, &BrowserWidget::loadingChanged, this, [this, browser](bool isLoading) {
        if (browser == currentBrowser()) {
            m_reloadButton->setIcon(
                style()->standardIcon(isLoading ? QStyle::SP_BrowserStop
                                                : QStyle::SP_BrowserReload));
        }
    });

    connect(browser, &BrowserWidget::historyChanged, this, [this, browser]() {
        if (browser == currentBrowser()) {
            updateNavigationState();
        }
    });
}

void MainWindow::openNewTab() {
    BrowserWidget* browser = createBrowserWidget();
    const int index = m_stack->addWidget(browser);
    connectBrowser(browser);
    browser->navigate(QUrl(QStringLiteral("about:blank")));
    m_tabBar->addTab(browser->title().isEmpty() ? tr("New Tab") : browser->title());
    m_tabBar->setCurrentIndex(index);
    m_addressBar->setText(browser->url().toString());
    m_addressBar->selectAll();
    m_addressBar->setFocus();
}

void MainWindow::closeTab(int index) {
    if (m_tabBar->count() <= 1) {
        return;
    }
    QWidget* widget = m_stack->widget(index);
    m_stack->removeWidget(widget);
    widget->deleteLater();

    m_tabBar->removeTab(index);

    m_stack->setCurrentIndex(m_tabBar->currentIndex());
    if (auto* b = currentBrowser()) {
        m_addressBar->setText(b->url().toString());
    }
    updateNavigationState();
}

void MainWindow::onCurrentTabChanged(int index) {
    if (index < 0) {
        return;
    }
    m_stack->setCurrentIndex(index);
    if (auto* b = currentBrowser()) {
        m_addressBar->setText(b->url().toString());
    }
    updateNavigationState();
}

void MainWindow::navigateToAddress() {
    if (auto* b = currentBrowser()) {
        b->navigate(QUrl::fromUserInput(m_addressBar->text()));
    }
}

void MainWindow::updateNavigationState() {
    const auto* b = currentBrowser();
    m_backButton->setEnabled(b && b->canGoBack());
    m_forwardButton->setEnabled(b && b->canGoForward());
}
