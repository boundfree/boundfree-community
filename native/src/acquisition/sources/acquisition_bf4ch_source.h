#pragma once

#include "acquisition/adapters/bf4ch_decoder.h"
#include "acquisition/control/acquisition_source.h"
#include <QBluetoothDeviceInfo>
#include <QThread>
#include <functional>

namespace bf {
class Bf4chBle;

class AcquisitionBf4chSource final : public AcquisitionSource {
public:
    using Factory = std::function<Bf4chBle*(QObject*)>;
    explicit AcquisitionBf4chSource(QObject* parent, Factory factory = {});
    ~AcquisitionBf4chSource() override;
    AcquisitionViewSnapshot snapshot() const override;
    std::optional<CaptureContext> captureContext() const override;
    void open(const QBluetoothDeviceInfo&);
    void configure(int) override {}
    void startAcquisition() override {} // Only an explicit bench-mode request is valid.
    void startTest(acquisition::bf4ch::Mode mode);
    void stopAcquisition() override;
    void close() override;
private:
    class Worker;
    Worker* worker_;
    QThread thread_;
};
} // namespace bf
