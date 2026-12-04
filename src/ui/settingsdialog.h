#pragma once

#include <QDialog>

class QComboBox;
class QLineEdit;
class Settings;

class SettingsDialog : public QDialog {
    Q_OBJECT

public:
    explicit SettingsDialog(Settings* settings, QWidget* parent = nullptr);

private slots:
    void accept() override;

private:
    Settings* m_settings;
    QLineEdit* m_homepageEdit;
    QComboBox* m_engineCombo;
    QComboBox* m_themeCombo;
    QLineEdit* m_baseUrlEdit;
    QLineEdit* m_modelEdit;
    QLineEdit* m_apiKeyEdit;
};
