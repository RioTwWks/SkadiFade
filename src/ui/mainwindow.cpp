#include "ui/mainwindow.h"

#include <QApplication>
#include <QDockWidget>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QLineEdit>
#include <QMenu>
#include <QMenuBar>
#include <QPalette>
#include <QShortcut>
#include <QStackedWidget>
#include <QStyle>
#include <QStyleHints>
#include <QTabBar>
#include <QToolBar>
#include <QToolButton>
#include <QVBoxLayout>

#include "browser/browserwidget.h"
#include "browser/cefbrowserwidget.h"
#include "core/assistant.h"
#include "core/datastore.h"
#include "core/settings.h"
#include "ui/assistantpanel.h"
#include "ui/settingsdialog.h"

namespace {

// Whether address-bar input looks like a URL rather than a search query.
bool looksLikeUrl(const QString& text) {
    if (text.contains(QStringLiteral("://")) || text.startsWith(QStringLiteral("about:"))) {
        return true;
    }
    if (text.contains(QChar(' '))) {
        return false;  // spaces -> search query
    }
    if (text == QStringLiteral("localhost") || text.contains(QChar('.'))) {
        return true;
    }
    return false;
}

QPalette darkPalette() {
    QPalette p;
    const QColor window(53, 53, 53);
    const QColor text(255, 255, 255);
    const QColor base(25, 25, 25);
    const QColor button(53, 53, 53);
    const QColor highlight(42, 130, 218);
    const QColor disabled(127, 127, 127);

    p.setColor(QPalette::Window, window);
    p.setColor(QPalette::WindowText, text);
    p.setColor(QPalette::Base, base);
    p.setColor(QPalette::AlternateBase, window);
    p.setColor(QPalette::ToolTipBase, base);
    p.setColor(QPalette::ToolTipText, text);
    p.setColor(QPalette::Text, text);
    p.setColor(QPalette::Button, button);
    p.setColor(QPalette::ButtonText, text);
    p.setColor(QPalette::BrightText, Qt::red);
    p.setColor(QPalette::Link, highlight);
    p.setColor(QPalette::Highlight, highlight);
    p.setColor(QPalette::HighlightedText, Qt::black);
    p.setColor(QPalette::Disabled, QPalette::Text, disabled);
    p.setColor(QPalette::Disabled, QPalette::WindowText, disabled);
    p.setColor(QPalette::Disabled, QPalette::ButtonText, disabled);
    return p;
}

} // namespace

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    m_store = new DataStore(this);
    m_settings = new Settings(this);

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
    m_addressBar->setPlaceholderText(tr("Search or enter a URL"));
    m_addressBar->setClearButtonEnabled(true);
    toolbar->addWidget(m_addressBar);

    m_bookmarkButton = new QToolButton(toolbar);
    m_bookmarkButton->setText(QStringLiteral("\u2606"));  // hollow star
    m_bookmarkButton->setToolTip(tr("Bookmark this page"));
    toolbar->addWidget(m_bookmarkButton);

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
    connect(m_bookmarkButton, &QToolButton::clicked, this, &MainWindow::toggleBookmark);

    connect(m_newTabButton, &QToolButton::clicked, this, &MainWindow::openNewTab);

    connect(m_tabBar, &QTabBar::currentChanged, this, &MainWindow::onCurrentTabChanged);
    connect(m_tabBar, &QTabBar::tabCloseRequested, this, &MainWindow::closeTab);

    auto* newTabShortcut = new QShortcut(QKeySequence(QStringLiteral("Ctrl+T")), this);
    connect(newTabShortcut, &QShortcut::activated, this, &MainWindow::openNewTab);
    auto* closeTabShortcut = new QShortcut(QKeySequence(QStringLiteral("Ctrl+W")), this);
    connect(closeTabShortcut, &QShortcut::activated, this, [this]() {
        closeTab(m_tabBar->currentIndex());
    });

    m_bookmarksMenu = menuBar()->addMenu(tr("Bookmarks"));
    m_historyMenu = menuBar()->addMenu(tr("History"));
    connect(m_store, &DataStore::bookmarksChanged, this, &MainWindow::rebuildBookmarksMenu);
    connect(m_store, &DataStore::historyChanged, this, &MainWindow::rebuildHistoryMenu);
    rebuildBookmarksMenu();
    rebuildHistoryMenu();

    auto* settingsMenu = menuBar()->addMenu(tr("Settings"));
    settingsMenu->addAction(tr("Preferences..."), this, &MainWindow::openSettings);
    connect(m_settings, &Settings::changed, this, &MainWindow::applyTheme);

    m_assistant = new Assistant(m_settings, this);
    m_assistantDock = new QDockWidget(tr("Assistant"), this);
    m_assistantDock->setWidget(new AssistantPanel(m_assistant, this));
    addDockWidget(Qt::RightDockWidgetArea, m_assistantDock);
    m_assistantDock->hide();

    auto* viewMenu = menuBar()->addMenu(tr("View"));
    viewMenu->addAction(m_assistantDock->toggleViewAction());

    openNewTab();
    updateNavigationState();
    applyTheme();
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
        m_store->recordVisit(url.toString(), browser->title());
        if (browser == currentBrowser()) {
            m_addressBar->setText(url.toString());
            updateBookmarkButton();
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
    browser->navigate(QUrl(m_settings->homepage()));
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
    auto* b = currentBrowser();
    if (!b) {
        return;
    }
    const QString text = m_addressBar->text().trimmed();
    if (text.isEmpty()) {
        return;
    }
    if (looksLikeUrl(text)) {
        b->navigate(QUrl::fromUserInput(text));
    } else {
        b->navigate(QUrl(m_settings->searchUrl(text)));
    }
}

void MainWindow::toggleBookmark() {
    auto* b = currentBrowser();
    if (!b) {
        return;
    }
    const QString url = b->url().toString();
    if (m_store->isBookmarked(url)) {
        m_store->removeBookmark(url);
    } else {
        m_store->addBookmark(url, b->title());
    }
    updateBookmarkButton();
}

void MainWindow::clearHistory() {
    m_store->clearHistory();
}

void MainWindow::rebuildBookmarksMenu() {
    m_bookmarksMenu->clear();
    m_bookmarksMenu->addAction(tr("Bookmark This Page"), this, &MainWindow::toggleBookmark);
    m_bookmarksMenu->addSeparator();

    const auto list = m_store->bookmarks();
    if (list.isEmpty()) {
        m_bookmarksMenu->addAction(tr("(No bookmarks)"))->setEnabled(false);
    }
    for (const Bookmark& b : list) {
        const QString label = b.title.isEmpty() ? b.url : b.title;
        m_bookmarksMenu->addAction(label, this, [this, url = b.url]() {
            if (auto* w = currentBrowser()) {
                w->navigate(QUrl(url));
            }
        });
    }
}

void MainWindow::rebuildHistoryMenu() {
    m_historyMenu->clear();
    m_historyMenu->addAction(tr("Clear History"), this, &MainWindow::clearHistory);
    m_historyMenu->addSeparator();

    const auto list = m_store->recentHistory();
    if (list.isEmpty()) {
        m_historyMenu->addAction(tr("(No history)"))->setEnabled(false);
    }
    for (const HistoryEntry& h : list) {
        const QString label = h.title.isEmpty() ? h.url : h.title;
        m_historyMenu->addAction(label, this, [this, url = h.url]() {
            if (auto* w = currentBrowser()) {
                w->navigate(QUrl(url));
            }
        });
    }
}

void MainWindow::openSettings() {
    SettingsDialog dialog(m_settings, this);
    dialog.exec();
}

void MainWindow::updateNavigationState() {
    const auto* b = currentBrowser();
    m_backButton->setEnabled(b && b->canGoBack());
    m_forwardButton->setEnabled(b && b->canGoForward());
    updateBookmarkButton();
}

void MainWindow::updateBookmarkButton() {
    const auto* b = currentBrowser();
    const bool marked = b && m_store->isBookmarked(b->url().toString());
    m_bookmarkButton->setText(marked ? QStringLiteral("\u2605")   // filled star
                                     : QStringLiteral("\u2606")); // hollow star
    m_bookmarkButton->setToolTip(marked ? tr("Remove bookmark") : tr("Bookmark this page"));
}

void MainWindow::applyTheme() {
    const Theme theme = m_settings->theme();
    const bool dark = theme == Theme::Dark ||
                      (theme == Theme::System &&
                       QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark);
    if (dark) {
        qApp->setPalette(darkPalette());
    } else {
        qApp->setPalette(qApp->style()->standardPalette());
    }
}
