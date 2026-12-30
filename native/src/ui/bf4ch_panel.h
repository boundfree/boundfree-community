#pragma once

#include "acquisition/control/acquisition_controller.h"
#include "i18n/i18n_service.h"
#include <QFrame>

class QComboBox;
class QCheckBox;
class QLabel;
class QPushButton;

namespace bf {
class Bf4chScanner;

class Bf4chPanel final : public QFrame {
public:
    Bf4chPanel(AcquisitionController*, I18nService*, QWidget* parent);
    void refresh(const AcquisitionViewSnapshot&, bool selected);
    void retranslateUi();
    QString modeName() const;
    std::function<void(const QBluetoothDeviceInfo&)> connectRequested;
    std::function<void(acquisition::bf4ch::Mode)> testRequested;
protected:
    void hideEvent(QHideEvent*) override;
private:
    void updateControls();
    AcquisitionController* controller_;
    I18nService* i18n_;
    Bf4chScanner* scanner_;
    QLabel *title_, *message_, *safety_, *modeLabel_;
    QPushButton *search_, *connect_, *start_;
    QComboBox *devices_, *mode_;
    QCheckBox* confirmed_;
    QWidget *picker_, *tests_;
    bool selected_ = false, scanning_ = false, searched_ = false;
    QString scanError_;
};
} // namespace bf
