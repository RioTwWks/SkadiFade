#include "ui/settingsdialog.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>

#include "core/settings.h"

SettingsDialog::SettingsDialog(Settings* settings, QWidget* parent)
    : QDialog(parent), m_settings(settings) {
    setWindowTitle(tr("Settings"));

    auto* form = new QFormLayout;

    m_homepageEdit = new QLineEdit(settings->homepage(), this);
    m_homepageEdit->setPlaceholderText(QStringLiteral("about:blank"));
    form->addRow(tr("Homepage:"), m_homepageEdit);

    m_engineCombo = new QComboBox(this);
    m_engineCombo->addItems(Settings::searchEngineNames());
    m_engineCombo->setCurrentIndex(static_cast<int>(settings->searchEngine()));
    form->addRow(tr("Search engine:"), m_engineCombo);

    m_themeCombo = new QComboBox(this);
    m_themeCombo->addItems(Settings::themeNames());
    m_themeCombo->setCurrentIndex(static_cast<int>(settings->theme()));
    form->addRow(tr("Theme:"), m_themeCombo);

    m_baseUrlEdit = new QLineEdit(settings->assistantBaseUrl(), this);
    m_baseUrlEdit->setPlaceholderText(QStringLiteral("https://api.deepseek.com/v1"));
    form->addRow(tr("Assistant base URL:"), m_baseUrlEdit);

    m_modelEdit = new QLineEdit(settings->assistantModel(), this);
    m_modelEdit->setPlaceholderText(QStringLiteral("deepseek-chat"));
    form->addRow(tr("Assistant model:"), m_modelEdit);

    m_apiKeyEdit = new QLineEdit(settings->apiKey(), this);
    m_apiKeyEdit->setEchoMode(QLineEdit::Password);
    m_apiKeyEdit->setPlaceholderText(tr("sk-..."));
    form->addRow(tr("API key:"), m_apiKeyEdit);

    auto* hint = new QLabel(
        tr("The key is overridden by the OPENAI_API_KEY environment variable or a "
           "\".env\" file in the app data directory."), this);
    hint->setWordWrap(true);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &SettingsDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &SettingsDialog::reject);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(hint);
    layout->addWidget(buttons);
}

void SettingsDialog::accept() {
    m_settings->setHomepage(m_homepageEdit->text().trimmed());
    m_settings->setSearchEngine(static_cast<SearchEngine>(m_engineCombo->currentIndex()));
    m_settings->setTheme(static_cast<Theme>(m_themeCombo->currentIndex()));
    m_settings->setAssistantBaseUrl(m_baseUrlEdit->text().trimmed());
    m_settings->setAssistantModel(m_modelEdit->text().trimmed());
    m_settings->setApiKey(m_apiKeyEdit->text().trimmed());
    QDialog::accept();
}
