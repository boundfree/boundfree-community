#pragma once

#include <QBluetoothDeviceInfo>
#include <QByteArray>
#include <QLowEnergyCharacteristic>
#include <QObject>
#include <QString>

QT_BEGIN_NAMESPACE
class QBluetoothDeviceDiscoveryAgent;
class QLowEnergyController;
class QLowEnergyService;
QT_END_NAMESPACE

namespace bf {

class Bf4chScanner final : public QObject {
    Q_OBJECT
public:
    explicit Bf4chScanner(QObject* parent = nullptr);

public slots:
    void start();
    void stop();

signals:
    // 同一设备可能多次上报，保留完整信息供 createCentral 使用。
    void found(QBluetoothDeviceInfo info);
    void finished(QString error);

private:
    void finish(QString error);
    QBluetoothDeviceDiscoveryAgent* agent_ = nullptr;
};

// 在所属事件循环线程内创建和调用。每次连接使用独立实例。
class Bf4chBle : public QObject {
    Q_OBJECT
public:
    explicit Bf4chBle(QObject* parent = nullptr);
    ~Bf4chBle() override;

public slots:
    virtual void open(QBluetoothDeviceInfo info);
    virtual void write(QByteArray command);
    virtual void readStatus();
    virtual void close();

signals:
    void ready();
    void status(QByteArray value, bool readResponse);
    void data(QByteArray value);
    void failed(QString reason);

private:
    enum class Phase { Discovering, SubscribeStatus, SubscribeData, Ready };
    void discoverCharacteristics();
    void subscribe();
    void fail(QString reason);
    void teardown();

    QLowEnergyController* controller_ = nullptr;
    QLowEnergyService* service_ = nullptr;
    QLowEnergyCharacteristic control_;
    QLowEnergyCharacteristic status_;
    QLowEnergyCharacteristic data_;
    Phase phase_ = Phase::Discovering;
};

}  // namespace bf
