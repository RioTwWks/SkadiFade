#include "ui/settingsdialog.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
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

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &SettingsDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &SettingsDialog::reject);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addWidget(buttons);
}

void SettingsDialog::accept() {
    m_settings->setHomepage(m_homepageEdit->text().trimmed());
    m_settings->setSearchEngine(static_cast<SearchEngine>(m_engineCombo->currentIndex()));
    m_settings->setTheme(static_cast<Theme>(m_themeCombo->currentIndex()));
    QDialog::accept();
}
