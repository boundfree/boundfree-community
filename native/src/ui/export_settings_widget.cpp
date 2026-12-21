#include "ui/export_settings_widget.h"

#include "controller/export_controller.h"
#include "i18n/i18n_service.h"
#include "license/machine_id.h"
#include "ui/fluent_controls.h"

#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QRadioButton>
#include <QTimer>

namespace bf {
namespace {
struct ExportFormat {
    const char* name;
    const char* suffix;
    const char* filter;
};
constexpr ExportFormat formats[] = {
    {"EDF", "edf", "EDF (*.edf)"},
    {"HDF5", "h5", "HDF5 (*.h5 *.hdf5)"},
    {"CSV", "csv", "CSV (*.csv)"},
};
}  // namespace

ExportSettingsWidget::ExportSettingsWidget(I18nService* i18n, ExportController* controller, QWidget* parent)
    : QWidget(parent), i18n_(i18n), controller_(controller), formatLabel_(new QLabel(this)),
      dataLabel_(new QLabel(this)), format_(new ChoiceBox(this)), raw_(new QRadioButton(this)),
      filtered_(new QRadioButton(this)) {
    setObjectName("signalExportSettings");
    format_->setObjectName("signalExportFormat");
    raw_->setObjectName("signalExportRaw");
    filtered_->setObjectName("signalExportFiltered");
    for (const auto& format : formats) format_->addItem(QString::fromLatin1(format.name));
    formatLabel_->setBuddy(format_);
    dataLabel_->setBuddy(raw_);
    auto* form = new QFormLayout(this);
    form->setContentsMargins(12, 4, 12, 4);
    form->setRowWrapPolicy(QFormLayout::WrapAllRows);
    form->addRow(formatLabel_, format_);
    auto* choices = new QVBoxLayout;
    choices->setContentsMargins(0, 0, 0, 0);
    choices->setSpacing(2);
    choices->addWidget(raw_);
    choices->addWidget(filtered_);
    form->addRow(dataLabel_, choices);
    raw_->setChecked(true);
    connect(filtered_, &QRadioButton::toggled, this, &ExportSettingsWidget::filteredSelectionChanged);
    connect(i18n_, &I18nService::languageChanged, this, &ExportSettingsWidget::retranslateUi);
    auto* timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [this] { if (isVisible()) refreshEntitlement(); });
    timer->start(60000);
    refreshEntitlement();
}

void ExportSettingsWidget::showEvent(QShowEvent* event) {
    QWidget::showEvent(event);
    refreshEntitlement();
}

void ExportSettingsWidget::refreshEntitlement() {
    const bool allowed = controller_->canExportFiltered();
    if (!allowed) raw_->setChecked(true);
    filtered_->setEnabled(allowed);
    retranslateUi();
}

void ExportSettingsWidget::retranslateUi() {
    formatLabel_->setText(i18n_->text("app.export.format"));
    dataLabel_->setText(i18n_->text("app.export.data"));
    raw_->setText(i18n_->text("app.export.raw"));
    const auto pro = i18n_->text("error.export.pro_required");
    const auto filtered = i18n_->text("app.export.filtered");
    filtered_->setText(filtered_->isEnabled() ? filtered
        : i18n_->text("app.pro.locked_feature", {{"feature", filtered}}));
    filtered_->setAccessibleDescription(filtered_->isEnabled() ? QString() : pro);
}

bool ExportSettingsWidget::filteredSelected() const { return filtered_->isChecked(); }

QString ExportSettingsWidget::chooseOutputPath(QWidget* parent) const {
    if (format_->currentIndex() < 0) return {};
    const auto& format = formats[format_->currentIndex()];
    const auto title = i18n_->text("app.export.title");
    QFileDialog dialog(parent, title);
    dialog.setAcceptMode(QFileDialog::AcceptSave);
    dialog.setFileMode(QFileDialog::AnyFile);
    dialog.setNameFilter(QString::fromLatin1(format.filter));
    dialog.setDefaultSuffix(QString::fromLatin1(format.suffix));
    while (dialog.exec() == QDialog::Accepted) {
        const QString path = dialog.selectedFiles().value(0);
        if (path.isEmpty()) return {};
        const auto suffix = QFileInfo(path).suffix().toLower();
        if (suffix == QLatin1String(format.suffix)
            || (QLatin1String(format.suffix) == QLatin1String("h5") && suffix == QLatin1String("hdf5")))
            return path;
        QMessageBox::warning(parent, title, i18n_->text("app.export.format_mismatch",
                                                       {{"format", QString::fromLatin1(format.name)}}));
    }
    return {};
}

void ExportSettingsWidget::activatePro(QWidget* parent) {
    const auto title = i18n_->text("app.pro.activate");
    if (!controller_->isProConfigured()) {
        QMessageBox::information(parent, title, i18n_->text("app.pro.unconfigured"));
        return;
    }
    QDialog dialog(parent);
    dialog.setWindowTitle(title);
    dialog.setMinimumWidth(420);
    auto* form = new QFormLayout(&dialog);
    auto* machine = new QLineEdit(currentMachineId(), &dialog);
    machine->setReadOnly(true);
    form->addRow(i18n_->text("app.activation.machine_id_label"), machine);
    auto* key = new QPlainTextEdit(&dialog);
    key->setObjectName("proOfflineKey");
    key->setPlaceholderText(i18n_->text("app.activation.paste_placeholder"));
    key->setMaximumHeight(110);
    form->addRow(i18n_->text("app.activation.offline_license_label"), key);
    auto* status = new QLabel(&dialog);
    status->setTextFormat(Qt::PlainText);
    status->setWordWrap(true);
    form->addRow(status);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Cancel, &dialog);
    auto* activate = buttons->addButton(i18n_->text("app.activation.activate_btn"), QDialogButtonBox::AcceptRole);
    activate->setObjectName("proActivateButton");
    buttons->button(QDialogButtonBox::Cancel)->setText(i18n_->text("app.record.cancel"));
    form->addRow(buttons);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, [&] {
        const auto text = key->toPlainText().trimmed();
        if (text.isEmpty()) {
            status->setText(i18n_->text("app.activation.empty_license"));
            return;
        }
        const auto result = controller_->activatePro(text);
        if (result.ok()) {
            refreshEntitlement();
            dialog.accept();
            return;
        }
        if (result.status == LicenseStatus::WrongMachine) {
            status->setText(i18n_->text("app.activation.wrong_machine"));
        } else {
            status->setText(i18n_->text(QString("error.%1").arg(result.error.code), result.error.params));
        }
    });
    if (dialog.exec() == QDialog::Accepted) QMessageBox::information(parent, title, i18n_->text("app.pro.activated"));
}
}  // namespace bf
