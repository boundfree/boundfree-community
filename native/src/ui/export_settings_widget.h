#pragma once

#include <QString>
#include <QWidget>

class QComboBox;
class QLabel;
class QRadioButton;
class QShowEvent;

namespace bf {
class ExportController;
class I18nService;

class ExportSettingsWidget final : public QWidget {
    Q_OBJECT
public:
    ExportSettingsWidget(I18nService* i18n, ExportController* controller, QWidget* parent);
    bool filteredSelected() const;
    QString chooseOutputPath(QWidget* parent) const;
    void refreshEntitlement();
    void activatePro(QWidget* parent);

signals:
    void filteredSelectionChanged(bool filtered);

protected:
    void showEvent(QShowEvent* event) override;

private:
    void retranslateUi();
    I18nService* i18n_;
    ExportController* controller_;
    QLabel* formatLabel_;
    QLabel* dataLabel_;
    QComboBox* format_;
    QRadioButton* raw_;
    QRadioButton* filtered_;
};
}  // namespace bf
