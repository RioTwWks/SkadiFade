#pragma once

#include <QMainWindow>

class QLineEdit;
class QStackedWidget;
class QTabBar;
class QToolButton;

class BrowserWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void openNewTab();
    void closeTab(int index);
    void onCurrentTabChanged(int index);
    void navigateToAddress();

private:
    BrowserWidget* createBrowserWidget();
    BrowserWidget* currentBrowser() const;
    void connectBrowser(BrowserWidget* browser);
    void updateNavigationState();

    QTabBar* m_tabBar = nullptr;
    QToolButton* m_newTabButton = nullptr;
    QStackedWidget* m_stack = nullptr;
    QLineEdit* m_addressBar = nullptr;
    QToolButton* m_backButton = nullptr;
    QToolButton* m_forwardButton = nullptr;
    QToolButton* m_reloadButton = nullptr;
};
