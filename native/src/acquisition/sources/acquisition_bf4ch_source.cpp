#include "acquisition/sources/acquisition_bf4ch_source.h"
#include "acquisition/control/acquisition_diagnostic_log.h"
#include "acquisition/control/acquisition_view.h"
#include "acquisition/session/acquisition_session.h"
#include "acquisition/transport/bf4ch_ble.h"

#include <QTimer>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <mutex>

namespace bf {
using namespace acquisition;
using bf4ch::Mode;

class AcquisitionBf4chSource::Worker final : public QObject {
public:
    Worker(AcquisitionBf4chSource* source, Factory factory)
        : owner(source), create(std::move(factory)) {
        deadline.setSingleShot(true);
        connect(&deadline, &QTimer::timeout, this, [this] {
            if (finalCount) finish();
            else if (sent && view.acquisition != DeviceAcquisitionState::Stopping) abortTest("timeout");
            else fail("timeout");
        });
        health.setSingleShot(true);
        connect(&health, &QTimer::timeout, this, [this] { abortTest("status_timeout"); });
    }

    void open(const QBluetoothDeviceInfo& info) {
        release();
        const auto revision = view.connectionRevision + 1;
        const auto closed = view.disconnectionCompletion;
        view = {};
        view.connectionRevision = revision;
        view.disconnectionCompletion = closed;
        view.connection = DeviceConnectionState::Connecting;
        view.deviceName = info.name();
        view.sampleRate = 500;
        view.exactRate = {500, 1};
        view.totalChannels = 3;
        log.open("bf4ch.ble", false);
        view.diagnosticLogPath = log.path();
        publish();
        ble = create ? create(this) : new Bf4chBle(this);
        connect(ble, &Bf4chBle::ready, this, [this] {
            subscribed = true;
            ble->readStatus();
        });
        connect(ble, &Bf4chBle::failed, this, [this](const QString& reason) { fail(reason); });
        connect(ble, &Bf4chBle::status, this, [this](const QByteArray& bytes, bool readResponse) {
            if (!subscribed) return;
            // A periodic notification cannot authorize START in place of a fresh read.
            if (!readResponse && (view.connection == DeviceConnectionState::Connecting ||
                (!sent && view.acquisition == DeviceAcquisitionState::Starting))) return;
            auto s = bf4ch::status(reinterpret_cast<const std::uint8_t*>(bytes.constData()), bytes.size());
            if (!s) return abortTest("status");
            onStatus(*s);
        });
        connect(ble, &Bf4chBle::data, this, [this](const QByteArray& bytes) { receive(bytes); });
        deadline.start(20000);
        ble->open(info);
    }

    void start(Mode requested) {
        if (!ble || view.connection != DeviceConnectionState::Connected ||
            view.acquisition != DeviceAcquisitionState::Idle) return;
        if (requested != Mode::Short && requested != Mode::Square) return fail("mode");
        mode = requested;
        view.acquisition = DeviceAcquisitionState::Starting;
        view.traces.clear();
        view.samples = view.missingSamples = view.unknownGaps = 0;
        publish();
        deadline.start(4000);
        ble->readStatus(); // Recheck power, idle state and session immediately before every START.
    }

    void stop() {
        if (!ble || (view.acquisition != DeviceAcquisitionState::Starting &&
                     view.acquisition != DeviceAcquisitionState::Streaming)) return;
        if (!sent) return finish();
        view.acquisition = DeviceAcquisitionState::Stopping;
        publish();
        health.stop();
        deadline.start(4000);
        ble->write(QByteArray(1, char(2)));
    }

    void close(quint64 request) {
        if (ble && sent && view.acquisition != DeviceAcquisitionState::Stopping)
            ble->write(QByteArray(1, char(2)));
        release();
        view.disconnectionCompletion = request;
        view.connection = DeviceConnectionState::Disconnected;
        view.acquisition = DeviceAcquisitionState::Idle;
        view.error = {};
        publish();
    }

    std::mutex mutex;
    AcquisitionViewSnapshot snapshot;
    std::optional<CaptureContext> capture;
    std::atomic_bool pending{false};

private:
    void publish() {
        if (context) {
            const auto stats = context->hub->stats();
            view.samples = stats.accepted_samples;
            view.missingSamples = stats.known_missing_samples;
            view.unknownGaps = stats.unknown_gaps;
            view.traces = buildAcquisitionTraces(context->capture, context->history);
        }
        {
            std::lock_guard lock(mutex);
            snapshot = view;
            capture = context;
        }
        if (!pending.exchange(true))
            QMetaObject::invokeMethod(owner, [this] { pending = false; emit owner->stateChanged(); }, Qt::QueuedConnection);
    }

    void release() {
        deadline.stop();
        health.stop();
        if (ble) {
            ble->disconnect(this);
            ble->close();
            ble->deleteLater();
            ble = nullptr;
        }
        if (context) context->hub->close();
        context.reset();
        session.reset();
        sent = subscribed = false;
        finalCount.reset();
        failure.clear();
        log.close();
    }

    void fail(const QString& reason) {
        log.write("failed", {{"reason", reason}, {"stop_unconfirmed", sent}});
        if (context) context->hub->reportUnknownGap(context->capture.streams.front().key, "bf4ch_interrupted");
        view.error = makeError(sent ? "device.bf4ch_unconfirmed" : "device.bf4ch_failed", {{"reason", reason}});
        view.connection = DeviceConnectionState::Faulted;
        view.acquisition = view.acquisition == DeviceAcquisitionState::Idle ?
            DeviceAcquisitionState::Idle : DeviceAcquisitionState::Faulted;
        ++view.acquisitionCompletion;
        release();
        publish();
    }

    void abortTest(const QString& reason) {
        if (!sent) return fail(reason);
        if (failure.isEmpty()) failure = reason;
        stop();
    }

    void onStatus(const bf4ch::Status& s) {
        if (s.firmware != 4) return abortTest("firmware");
        view.batteryMillivolts = s.millivolts;
        if (sent && s.session != expected) {
            // A queued idle notification may precede the START acknowledgement.
            if (!s.state && s.session == previous && !context) return;
            return fail("session");
        }
        if (sent && !s.state) {
            sent = false;
            health.stop();
            if (s.error || view.acquisition != DeviceAcquisitionState::Stopping)
                return fail(QStringLiteral("board_%1").arg(s.error));
            if (!failure.isEmpty()) return fail(failure);
            // Firmware announces IDLE before flushing the final partial packet.
            finalCount = s.samples;
            if (!context || next >= *finalCount) return finish();
            deadline.start(1200);
            return;
        }
        if (finalCount) return;
        if (s.usb || s.millivolts < 3300) return abortTest(s.usb ? "usb" : "battery");
        if (s.error) return abortTest(QStringLiteral("board_%1").arg(s.error));
        if (view.acquisition != DeviceAcquisitionState::Stopping) health.start(6500);
        if (!sent) {
            if (s.state != 0) return fail("busy");
            if (view.connection == DeviceConnectionState::Connecting) {
                deadline.stop();
                view.connection = DeviceConnectionState::Connected;
                log.write("connected", {{"firmware", 4}});
            } else if (view.acquisition == DeviceAcquisitionState::Starting) {
                previous = s.session;
                expected = quint8(previous + 1);
                next = 0;
                sent = true;
                deadline.start(21000);
                log.write("stream_start_requested", {{"mode", int(mode)}});
                const char command[] = {1, 1, char(mode), 5};
                ble->write(QByteArray(command, sizeof(command)));
                return;
            }
            publish();
            return;
        }
        if (s.mode != int(mode) || s.rate != 1 || s.gain != 5) return abortTest("configuration");
        if (view.acquisition == DeviceAcquisitionState::Stopping) return;
        if (s.state == 3 && !context) {
            if ((s.adsId & 0x1f) != 0x1c || !prepare()) return abortTest("capture");
            deadline.start(3500);
        } else if (s.state != 3 && context) return abortTest("state");
        publish();
    }

    bool prepare() {
        CaptureContext c;
        auto& d = c.device;
        d.device_id.value = d.serial_number = view.deviceName.toStdString();
        d.weak_identity = d.generated_boot_id = true;
        d.boot_id = {newIdentity()};
        d.manufacturer = "BoundFree";
        d.model = "BF4CH";
        d.firmware = "v4";
        d.adapter_version = "bf4ch.ble.1";
        session.emplace(d, SessionId{newIdentity()}, view.connectionRevision);
        auto result = session->prepare({bf4ch::descriptor(mode)});
        if (!result) return false;
        c.capture = *result.value;
        c.capture.metadata = {{"mode", mode == Mode::Short ? "short" : "test"}, {"gain", "12"}};
        if (session->start(c.capture.capture_id)) return false;
        c.hub = std::make_shared<SignalHub>(c.capture, budget);
        auto history = c.hub->addConsumer(ConsumerKind::History, {32 * 1024 * 1024, 6000});
        if (!history) return false;
        c.history = *history.value;
        context = std::move(c);
        return true;
    }

    bool gapTo(std::uint64_t end) {
        if (end == next) return true;
        if (end < next || context->hub->reportGap({context->capture.streams.front().key,
            next, end - next, "bf4ch_missing"})) return false;
        next = end;
        return true;
    }

    void receive(const QByteArray& bytes) {
        if (!context) return;
        const auto received = std::chrono::steady_clock::now();
        const auto pkt = bf4ch::decode(reinterpret_cast<const std::uint8_t*>(bytes.constData()), bytes.size());
        if (!pkt) return abortTest("packet");
        if (pkt->session != expected) return abortTest("data_session");
        const auto& samples = pkt->samples;
        if ((finalCount && pkt->first + samples.size() > *finalCount) || !gapTo(pkt->first))
            return abortTest("index");
        const auto& stream = context->capture.streams.front();
        // Only three simultaneous negative rails indicate a firmware placeholder.
        constexpr std::array<std::int32_t, 3> missing{-8388608, -8388608, -8388608};
        for (std::size_t i = 0; i < samples.size();) {
            const auto first = i;
            if (samples[i] == missing) {
                while (i < samples.size() && samples[i] == missing) ++i;
                if (!gapTo(next + i - first)) return abortTest("gap");
                continue;
            }
            while (i < samples.size() && samples[i] != missing) ++i;
            std::vector<std::int32_t> values;
            values.reserve(3 * (i - first));
            for (int ch = 0; ch < 3; ++ch)
                for (auto j = first; j < i; ++j) values.push_back(samples[j][ch]);
            SampleBlock b;
            b.stream = stream.key;
            b.capture_id = stream.capture_id;
            b.generation = stream.generation;
            b.descriptor_revision = stream.revision;
            b.channel_count = 3;
            b.sample_count = std::uint32_t(i - first);
            b.first_sample_index = next;
            b.clock_id = stream.clock.clock_id;
            b.first_timestamp_ticks = next;
            b.timestamp_estimated = true;
            b.host_received_monotonic_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
                received.time_since_epoch()).count();
            b.host_clock_id = "std::chrono::steady_clock";
            b.quality_flags = std::any_of(values.begin(), values.end(), [](auto raw) {
                return raw == -8388608 || raw == 8388607;
            }) ? 1u : 0u;
            b.storage = SampleStorage::fromInt32(DType::Int24, values, budget);
            if (!b.storage || context->hub->publish(b).status != PublishStatus::Accepted)
                return abortTest("publish");
            log.observe(b, stream);
            next += b.sample_count;
        }
        if (view.acquisition != DeviceAcquisitionState::Stopping) {
            view.acquisition = DeviceAcquisitionState::Streaming;
            deadline.start(3500);
        } else if (finalCount && next == *finalCount) return finish();
        publish();
    }

    void finish() {
        deadline.stop();
        if (context) {
            if (finalCount && !gapTo(*finalCount)) return fail("tail");
            context->hub->close();
            log.flushStatistics();
            session->stop(context->capture.capture_id);
            publish();
            context.reset();
            session.reset();
        }
        finalCount.reset();
        view.acquisition = DeviceAcquisitionState::Idle;
        ++view.acquisitionCompletion;
        health.start(6500);
        publish();
    }

    AcquisitionBf4chSource* owner;
    Factory create;
    Bf4chBle* ble = nullptr;
    QTimer deadline{this}, health{this};
    AcquisitionDiagnosticLog log;
    MemoryBudget budget{256 * 1024 * 1024};
    AcquisitionViewSnapshot view;
    std::optional<AcquisitionSession> session;
    std::optional<CaptureContext> context;
    Mode mode = Mode::Short;
    bool subscribed = false, sent = false;
    quint8 expected = 0, previous = 0;
    std::uint64_t next = 0;
    std::optional<std::uint32_t> finalCount;
    QString failure;
};

AcquisitionBf4chSource::AcquisitionBf4chSource(QObject* parent, Factory factory)
    : AcquisitionSource(parent), worker_(new Worker(this, std::move(factory))) {
    worker_->moveToThread(&thread_);
    connect(&thread_, &QThread::finished, worker_, &QObject::deleteLater);
    thread_.start();
}
AcquisitionBf4chSource::~AcquisitionBf4chSource() {
    QMetaObject::invokeMethod(worker_, [this] { worker_->close(0); }, Qt::BlockingQueuedConnection);
    thread_.quit();
    thread_.wait();
}
AcquisitionViewSnapshot AcquisitionBf4chSource::snapshot() const {
    std::lock_guard lock(worker_->mutex);
    return worker_->snapshot;
}
std::optional<AcquisitionSource::CaptureContext> AcquisitionBf4chSource::captureContext() const {
    std::lock_guard lock(worker_->mutex);
    return worker_->capture;
}
void AcquisitionBf4chSource::open(const QBluetoothDeviceInfo& info) {
    QMetaObject::invokeMethod(worker_, [this, info] { worker_->open(info); });
}
void AcquisitionBf4chSource::startTest(Mode mode) {
    QMetaObject::invokeMethod(worker_, [this, mode] { worker_->start(mode); });
}
void AcquisitionBf4chSource::stopAcquisition() {
    QMetaObject::invokeMethod(worker_, [this] { worker_->stop(); });
}
void AcquisitionBf4chSource::close() {
    QMetaObject::invokeMethod(worker_, [this, request = beginClose()] { worker_->close(request); });
}
} // namespace bf
