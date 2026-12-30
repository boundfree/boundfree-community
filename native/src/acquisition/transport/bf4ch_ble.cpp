#include "bf4ch_ble.h"

#include <QBluetoothAddress>
#include <QBluetoothDeviceDiscoveryAgent>
#include <QBluetoothUuid>
#include <QLowEnergyController>
#include <QLowEnergyDescriptor>
#include <QLowEnergyService>
#include <QThread>

#ifdef Q_OS_WIN
#include <qt_windows.h>
#include <objbase.h>
#endif

namespace bf {
namespace {

using Agent = QBluetoothDeviceDiscoveryAgent;
using Controller = QLowEnergyController;
using Service = QLowEnergyService;
using Characteristic = QLowEnergyCharacteristic;

const QBluetoothUuid kService(QStringLiteral("b0f40001-5c1e-4a7d-9e21-ad51299c4585"));
const QBluetoothUuid kControl(QStringLiteral("b0f40002-5c1e-4a7d-9e21-ad51299c4585"));
const QBluetoothUuid kStatus(QStringLiteral("b0f40003-5c1e-4a7d-9e21-ad51299c4585"));
const QBluetoothUuid kData(QStringLiteral("b0f40004-5c1e-4a7d-9e21-ad51299c4585"));

bool prepareBluetoothThread()
{
#ifdef Q_OS_WIN
    // Qt 6.8 的 WinRT 扫描后端只为主线程初始化 COM。工作线程的 COM
    // 生命周期需覆盖异步回调和 deleteLater 延迟释放的蓝牙对象。
    if (!QThread::isMainThread()) {
        struct Apartment {
            HRESULT result = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
            ~Apartment() { if (SUCCEEDED(result)) CoUninitialize(); }
        };
        thread_local Apartment apartment;
        return SUCCEEDED(apartment.result) || apartment.result == RPC_E_CHANGED_MODE;
    }
#endif
    return true;
}

QString scanError(Agent::Error error)
{
    switch (error) {
    case Agent::PoweredOffError: return QStringLiteral("ble_powered_off");
    case Agent::InvalidBluetoothAdapterError: return QStringLiteral("ble_no_adapter");
    case Agent::MissingPermissionsError: return QStringLiteral("ble_permission_denied");
    case Agent::LocationServiceTurnedOffError: return QStringLiteral("ble_location_off");
    case Agent::UnsupportedPlatformError:
    case Agent::UnsupportedDiscoveryMethod: return QStringLiteral("ble_unsupported");
    default: return QStringLiteral("ble_scan_failed");
    }
}

QString controllerError(Controller::Error error)
{
    switch (error) {
    case Controller::InvalidBluetoothAdapterError: return QStringLiteral("ble_no_adapter");
    case Controller::MissingPermissionsError:
    case Controller::AuthorizationError: return QStringLiteral("ble_permission_denied");
    case Controller::RemoteHostClosedError: return QStringLiteral("ble_disconnected");
    case Controller::UnknownRemoteDeviceError: return QStringLiteral("ble_device_not_found");
    case Controller::ConnectionError: return QStringLiteral("ble_connect_failed");
    default: return QStringLiteral("ble_controller_error");
    }
}

QString serviceError(Service::ServiceError error)
{
    switch (error) {
    case Service::DescriptorWriteError: return QStringLiteral("ble_subscribe_failed");
    case Service::CharacteristicReadError: return QStringLiteral("ble_read_failed");
    case Service::CharacteristicWriteError: return QStringLiteral("ble_write_failed");
    default: return QStringLiteral("ble_service_error");
    }
}

}  // namespace

Bf4chScanner::Bf4chScanner(QObject* parent) : QObject(parent) {}

void Bf4chScanner::start()
{
    if (agent_) return;
    if (!prepareBluetoothThread()) {
        emit finished(QStringLiteral("ble_com_init_failed"));
        return;
    }

    auto* agent = new Agent(this);
    agent_ = agent;
    // 固件把设备名放在扫描响应中，首次发现时可能只有地址和服务 UUID。
    const auto report = [this, agent](QBluetoothDeviceInfo info) {
        if (agent != agent_) return;
        if (!info.name().startsWith(QStringLiteral("BF4CH-"))) {
            if (!info.serviceUuids().contains(kService) || info.address().isNull()) return;
            // 名称尚未收到时，按固件的 MAC 末两字节规则展示候选设备。
            info.setName(QStringLiteral("BF4CH-") + info.address().toString().remove(':').right(4));
        }
        emit found(info);
    };
    connect(agent, &Agent::deviceDiscovered, this, report);
    connect(agent, &Agent::deviceUpdated, this, report);
    connect(agent, &Agent::finished, this, [this, agent] {
        if (agent == agent_) finish({});
    });
    connect(agent, &Agent::canceled, this, [this, agent] {
        if (agent == agent_) finish(QStringLiteral("ble_scan_canceled"));
    });
    connect(agent, &Agent::errorOccurred, this, [this, agent](Agent::Error error) {
        if (agent == agent_) finish(scanError(error));
    });
    agent->setLowEnergyDiscoveryTimeout(5000);
    agent->start(Agent::LowEnergyMethod);
}

void Bf4chScanner::stop()
{
    if (agent_) finish(QStringLiteral("ble_scan_canceled"));
}

void Bf4chScanner::finish(QString error)
{
    auto* agent = agent_;
    agent_ = nullptr;
    agent->disconnect(this);
    if (agent->isActive()) agent->stop();
    agent->deleteLater();
    emit finished(error);
}

Bf4chBle::Bf4chBle(QObject* parent) : QObject(parent) {}

Bf4chBle::~Bf4chBle()
{
    teardown();
}

void Bf4chBle::open(QBluetoothDeviceInfo info)
{
    if (controller_) return;
    if (!prepareBluetoothThread()) {
        emit failed(QStringLiteral("ble_com_init_failed"));
        return;
    }

    auto* controller = Controller::createCentral(info, this);
    controller_ = controller;
    connect(controller, &Controller::connected, this, [this, controller] {
        if (controller == controller_) controller->discoverServices();
    });
    connect(controller, &Controller::discoveryFinished, this, [this, controller] {
        if (controller == controller_) discoverCharacteristics();
    });
    // 让后端先完成断链及服务失效处理，再清理本次连接。
    connect(controller, &Controller::disconnected, this, [this, controller] {
        if (controller == controller_) fail(QStringLiteral("ble_disconnected"));
    }, Qt::QueuedConnection);
    connect(controller, &Controller::errorOccurred, this, [this, controller](Controller::Error error) {
        if (controller == controller_) fail(controllerError(error));
    }, Qt::QueuedConnection);
    controller->connectToDevice();
}

void Bf4chBle::discoverCharacteristics()
{
    auto* service = controller_->createServiceObject(kService, controller_);
    if (!service) {
        fail(QStringLiteral("ble_service_missing"));
        return;
    }
    service_ = service;
    connect(service, &Service::errorOccurred, this, [this, service](Service::ServiceError error) {
        if (service == service_) fail(serviceError(error));
    }, Qt::QueuedConnection);
    connect(service, &Service::characteristicChanged, this,
            [this, service](const Characteristic& characteristic, const QByteArray& value) {
        if (service != service_ || phase_ != Phase::Ready) return;
        if (characteristic == status_) emit status(value, false);
        else if (characteristic == data_) emit data(value);
    });
    connect(service, &Service::characteristicRead, this,
            [this, service](const Characteristic& characteristic, const QByteArray& value) {
        if (service == service_ && phase_ == Phase::Ready && characteristic == status_)
            emit status(value, true);
    });
    connect(service, &Service::descriptorWritten, this,
            [this, service](const QLowEnergyDescriptor& descriptor, const QByteArray& value) {
        if (service != service_) return;
        const bool first = phase_ == Phase::SubscribeStatus;
        if (!first && phase_ != Phase::SubscribeData) return;
        // 两个 CCCD 的 UUID 都是 0x2902，必须比对具体描述符。
        const auto& expected = first ? status_ : data_;
        if (descriptor != expected.clientCharacteristicConfiguration()) return;
        if (value != Characteristic::CCCDEnableNotification) {
            fail(QStringLiteral("ble_subscribe_failed"));
            return;
        }
        if (first) {
            phase_ = Phase::SubscribeData;
            service->writeDescriptor(data_.clientCharacteristicConfiguration(),
                                     Characteristic::CCCDEnableNotification);
        } else {
            phase_ = Phase::Ready;
            emit ready();
        }
    });
    const auto onState = [this, service](Service::ServiceState state) {
        if (service != service_) return;
        if (state == Service::InvalidService) fail(QStringLiteral("ble_disconnected"));
        else if (state == Service::RemoteServiceDiscovered && phase_ == Phase::Discovering)
            subscribe();
    };
    connect(service, &Service::stateChanged, this, onState, Qt::QueuedConnection);
    if (service->state() == Service::RemoteService)
        service->discoverDetails(Service::SkipValueDiscovery);
    else
        onState(service->state());
}

void Bf4chBle::subscribe()
{
    control_ = service_->characteristic(kControl);
    status_ = service_->characteristic(kStatus);
    data_ = service_->characteristic(kData);
    if (!control_.isValid() || !status_.isValid() || !data_.isValid()) {
        fail(QStringLiteral("ble_characteristic_missing"));
        return;
    }
    if (!control_.properties().testFlag(Characteristic::Write) ||
        !status_.properties().testFlag(Characteristic::Read) ||
        !status_.properties().testFlag(Characteristic::Notify) ||
        !data_.properties().testFlag(Characteristic::Notify)) {
        fail(QStringLiteral("ble_characteristic_properties"));
        return;
    }
    const auto statusCccd = status_.clientCharacteristicConfiguration();
    if (!statusCccd.isValid() || !data_.clientCharacteristicConfiguration().isValid()) {
        fail(QStringLiteral("ble_cccd_missing"));
        return;
    }
    phase_ = Phase::SubscribeStatus;
    service_->writeDescriptor(statusCccd, Characteristic::CCCDEnableNotification);
}

void Bf4chBle::write(QByteArray command)
{
    if (!controller_) return;
    if (phase_ != Phase::Ready) {
        fail(QStringLiteral("ble_not_ready"));
        return;
    }
    service_->writeCharacteristic(control_, command, Service::WriteWithResponse);
}

void Bf4chBle::readStatus()
{
    if (!controller_) return;
    if (phase_ != Phase::Ready) {
        fail(QStringLiteral("ble_not_ready"));
        return;
    }
    service_->readCharacteristic(status_);
}

void Bf4chBle::close()
{
    teardown();
}

void Bf4chBle::fail(QString reason)
{
    teardown();
    emit failed(reason);
}

void Bf4chBle::teardown()
{
    if (!controller_) return;
    // WinRT 的 disconnectFromDevice 可同步发出 disconnected 和服务失效信号。
    auto* controller = controller_;
    controller_ = nullptr;
    controller->disconnect(this);
    if (service_) service_->disconnect(this);
    service_ = nullptr;
    phase_ = Phase::Discovering;
    control_ = {};
    status_ = {};
    data_ = {};
    controller->disconnectFromDevice();
    controller->deleteLater();
}

}  // namespace bf
