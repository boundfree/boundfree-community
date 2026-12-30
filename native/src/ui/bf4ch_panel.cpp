#include "ui/bf4ch_panel.h"
#include "ui/fluent_controls.h"
#include "acquisition/transport/bf4ch_ble.h"
#include <QBluetoothAddress>
#include <QBluetoothUuid>
#include <QCheckBox>
#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>

namespace bf {
using acquisition::bf4ch::Mode;

Bf4chPanel::Bf4chPanel(AcquisitionController* controller, I18nService* i18n, QWidget* parent)
    : QFrame(parent), controller_(controller), i18n_(i18n), scanner_(new Bf4chScanner(this)) {
    setFrameShape(QFrame::StyledPanel);
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(10, 8, 10, 8);
    layout->setSpacing(8);
    auto* header = new QHBoxLayout;
    auto* labels = new QVBoxLayout;
    title_ = new QLabel(this);
    auto font = title_->font();
    font.setBold(true);
    font.setPointSizeF(font.pointSizeF() + 1);
    title_->setFont(font);
    message_ = new QLabel(this);
    message_->setObjectName("bf4chMessage");
    message_->setTextFormat(Qt::PlainText);
    message_->setWordWrap(true);
    message_->setProperty("deviceMuted", true);
    labels->addWidget(title_);
    labels->addWidget(message_);
    header->addLayout(labels, 1);
    search_ = new ActionButton(this);
    search_->setObjectName("bf4chSearch");
    search_->setProperty("devicePrimary", true);
    header->addWidget(search_);
    layout->addLayout(header);

    picker_ = new QWidget(this);
    auto* row = new QHBoxLayout(picker_);
    row->setContentsMargins(0, 0, 0, 0);
    devices_ = new ChoiceBox(picker_);
    devices_->setObjectName("bf4chDevices");
    connect_ = new ActionButton(picker_);
    connect_->setObjectName("bf4chConnect");
    connect_->setProperty("devicePrimary", true);
    row->addWidget(devices_, 1);
    row->addWidget(connect_);
    layout->addWidget(picker_);

    tests_ = new QWidget(this);
    auto* tests = new QVBoxLayout(tests_);
    tests->setContentsMargins(0, 0, 0, 0);
    auto* options = new QHBoxLayout;
    modeLabel_ = new QLabel(tests_);
    mode_ = new ChoiceBox(tests_);
    mode_->setObjectName("bf4chMode");
    modeLabel_->setBuddy(mode_);
    mode_->addItem({}, int(Mode::Short));
    mode_->addItem({}, int(Mode::Square));
    start_ = new ActionButton(tests_);
    start_->setObjectName("bf4chStart");
    start_->setProperty("devicePrimary", true);
    options->addWidget(modeLabel_);
    options->addWidget(mode_, 1);
    options->addWidget(start_);
    safety_ = new QLabel(tests_);
    safety_->setWordWrap(true);
    confirmed_ = new CheckOption(tests_);
    confirmed_->setObjectName("bf4chConfirmed");
    tests->addWidget(safety_);
    tests->addWidget(confirmed_);
    tests->addLayout(options);
    layout->addWidget(tests_);

    connect(search_, &QPushButton::clicked, this, [this] {
        if (scanning_) return scanner_->stop();
        if (controller_->hasActiveTasks()) return;
        devices_->clear();
        scanError_.clear();
        scanning_ = searched_ = true;
        updateControls();
        scanner_->start();
    });
    connect(scanner_, &Bf4chScanner::found, this, [this](const QBluetoothDeviceInfo& info) {
        const auto id = info.address().isNull() ? info.deviceUuid().toString() : info.address().toString();
        int row = devices_->findData(id, Qt::UserRole + 1);
        const QString label = info.name() + "   ·   " + id + (info.rssi() ?
            QStringLiteral("   ·   %1 dBm").arg(info.rssi()) : QString());
        if (row < 0) {
            row = devices_->count();
            devices_->addItem(label, QVariant::fromValue(info));
            devices_->setItemData(row, id, Qt::UserRole + 1);
        } else {
            devices_->setItemText(row, label);
            devices_->setItemData(row, QVariant::fromValue(info));
        }
        updateControls();
    });
    connect(scanner_, &Bf4chScanner::finished, this, [this](const QString& error) {
        scanning_ = false;
        scanError_ = error == "ble_scan_canceled" ? QString() : error;
        searched_ = error != "ble_scan_canceled";
        updateControls();
    });
    connect(connect_, &QPushButton::clicked, this, [this] {
        if (selected_ && controller_->snapshot().connection == DeviceConnectionState::Connecting)
            return controller_->disconnectDevice();
        const auto info = devices_->currentData().value<QBluetoothDeviceInfo>();
        if (!info.isValid() || !connectRequested || controller_->hasActiveTasks()) return;
        scanner_->stop();
        connectRequested(info);
    });
    connect(confirmed_, &QCheckBox::toggled, this, [this] { updateControls(); });
    connect(start_, &QPushButton::clicked, this, [this] {
        if (!confirmed_->isChecked() || !testRequested || controller_->hasActiveTasks()) return;
        confirmed_->setChecked(false);
        testRequested(Mode(mode_->currentData().toInt()));
    });
    retranslateUi();
}

void Bf4chPanel::hideEvent(QHideEvent* event) {
    scanner_->stop();
    confirmed_->setChecked(false);
    QFrame::hideEvent(event);
}

void Bf4chPanel::retranslateUi() {
    title_->setText(i18n_->text("app.device.ble_title"));
    devices_->setAccessibleName(i18n_->text("app.device.ble_title"));
    modeLabel_->setText(i18n_->text("app.device.ble_mode"));
    mode_->setItemText(0, i18n_->text("app.device.ble_short"));
    mode_->setItemText(1, i18n_->text("app.device.ble_square"));
    start_->setText(i18n_->text("app.device.ble_start"));
    safety_->setText(i18n_->text("app.device.ble_safety"));
    confirmed_->setText(i18n_->text("app.device.ble_confirm"));
    updateControls();
}

QString Bf4chPanel::modeName() const { return mode_->currentText(); }

void Bf4chPanel::updateControls() {
    refresh(controller_->snapshot(), selected_);
}

void Bf4chPanel::refresh(const AcquisitionViewSnapshot& v, bool selected) {
    selected_ = selected;
    const bool connected = v.connection == DeviceConnectionState::Connected;
    const bool linking = selected && v.connection == DeviceConnectionState::Connecting;
    const bool busy = controller_->hasActiveTasks();
    const bool idle = selected && connected && !busy;
    if (!idle) confirmed_->setChecked(false);
    search_->setVisible(!linking && !(selected && connected));
    search_->setText(i18n_->text(scanning_ ? "app.device.ble_cancel" : "app.device.ble_search"));
    search_->setEnabled(scanning_ || (!busy && !connected));
    connect_->setText(i18n_->text(linking ? "app.device.cancel_connection" : "app.device.ble_connect"));
    picker_->setVisible(linking || (!connected && devices_->count()));
    devices_->setEnabled(!busy);
    connect_->setEnabled(linking || (!busy && !connected && devices_->currentIndex() >= 0));
    tests_->setVisible(idle);
    start_->setEnabled(idle && confirmed_->isChecked());
    QString message;
    if (selected && connected) {
        message = v.deviceName + QStringLiteral("   ·   v4   ·   %1 V   ·   500 SPS   ·   12×").arg(v.batteryMillivolts / 1000., 0, 'f', 2);
    } else if (linking) message = i18n_->text("app.device.connecting");
    else if (connected) message = i18n_->text("app.device.ble_disconnect_first");
    else if (scanning_) message = i18n_->text("app.device.ble_scanning");
    else if (!scanError_.isEmpty()) message = i18n_->text("app.device.ble_scan_error", {{"reason", scanError_}});
    else if (selected && !v.error.code.isEmpty()) {
        const QString key = QStringLiteral("error.") + v.error.code;
        message = i18n_->text(key, v.error.params);
    }
    else if (searched_ && !devices_->count()) message = i18n_->text("app.device.ble_empty");
    else message = i18n_->text("app.device.ble_intro");
    message_->setText(message);
}
} // namespace bf
