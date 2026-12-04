#pragma once

#include <QMainWindow>

class QDockWidget;
class QLineEdit;
class QMenu;
class QStackedWidget;
class QTabBar;
class QToolButton;

class Assistant;
class BrowserWidget;
class DataStore;
class Settings;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void openNewTab();
    void closeTab(int index);
    void onCurrentTabChanged(int index);
    void navigateToAddress();
    void toggleBookmark();
    void clearHistory();
    void rebuildBookmarksMenu();
    void rebuildHistoryMenu();
    void openSettings();

private:
    BrowserWidget* createBrowserWidget();
    BrowserWidget* currentBrowser() const;
    void connectBrowser(BrowserWidget* browser);
    void updateNavigationState();
    void updateBookmarkButton();
    void applyTheme();

    DataStore* m_store = nullptr;
    Settings* m_settings = nullptr;
    Assistant* m_assistant = nullptr;
    QDockWidget* m_assistantDock = nullptr;
    QTabBar* m_tabBar = nullptr;
    QToolButton* m_newTabButton = nullptr;
    QStackedWidget* m_stack = nullptr;
    QLineEdit* m_addressBar = nullptr;
    QToolButton* m_backButton = nullptr;
    QToolButton* m_forwardButton = nullptr;
    QToolButton* m_reloadButton = nullptr;
    QToolButton* m_bookmarkButton = nullptr;
    QMenu* m_bookmarksMenu = nullptr;
    QMenu* m_historyMenu = nullptr;
};
