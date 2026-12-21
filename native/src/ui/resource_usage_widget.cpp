#include "ui/resource_usage_widget.h"

#include "i18n/i18n_service.h"

#include <QColor>
#include <QFile>
#include <QVariant>
#include <QGridLayout>
#include <QLabel>
#include <QProgressBar>
#include <QTimer>
#include <algorithm>
#include <cmath>

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace bf {

ResourceUsageWidget::ResourceUsageWidget(I18nService* i18n, QWidget* parent)
    : QFrame(parent), i18n_(i18n), cpuLabel_(new QLabel(this)), memoryLabel_(new QLabel(this)),
      cpu_(new QProgressBar(this)), memory_(new QProgressBar(this)), timer_(new QTimer(this)) {
    setObjectName("eegResourceUsage");
    setFrameShape(QFrame::StyledPanel);
    auto* layout = new QGridLayout(this);
    layout->setContentsMargins(5, 2, 5, 2);
    layout->setHorizontalSpacing(5);
    layout->setVerticalSpacing(2);
    layout->addWidget(cpuLabel_, 0, 0);
    layout->addWidget(cpu_, 0, 1);
    layout->addWidget(memoryLabel_, 1, 0);
    layout->addWidget(memory_, 1, 1);
    cpu_->setObjectName("eegCpuUsage");
    memory_->setObjectName("eegMemoryUsage");
    for (auto* bar : {cpu_, memory_}) {
        bar->setRange(0, 100);
        bar->setFixedSize(94, 14);
        bar->setAlignment(Qt::AlignCenter);
        display(bar, std::nullopt);
    }
    timer_->setInterval(1000);
    connect(timer_, &QTimer::timeout, this, &ResourceUsageWidget::refresh);
    connect(i18n_, &I18nService::languageChanged, this, &ResourceUsageWidget::retranslate);
    retranslate();
}

void ResourceUsageWidget::showEvent(QShowEvent* event) {
    QFrame::showEvent(event);
    previous_.reset();
    refresh();
    timer_->start();
}

void ResourceUsageWidget::hideEvent(QHideEvent* event) {
    timer_->stop();
    QFrame::hideEvent(event);
}

void ResourceUsageWidget::retranslate() {
    cpuLabel_->setText(i18n_->text("app.resource.cpu"));
    memoryLabel_->setText(i18n_->text("app.resource.memory"));
    cpu_->setAccessibleName(cpuLabel_->text());
    memory_->setAccessibleName(memoryLabel_->text());
    setToolTip(i18n_->text("app.resource.system_usage"));
}

void ResourceUsageWidget::display(QProgressBar* bar, std::optional<int> percent) const {
    const int value = percent.value_or(0);
    bar->setFormat(percent ? "%p%" : QString::fromUtf8("—"));
    bar->setValue(value);
    const QColor color = value <= 50 ? QColor("#30a56b") : value <= 80 ? QColor("#e38924") : QColor("#dc484b");
    if (bar->property("usageColor").value<QColor>() == color) return;
    bar->setProperty("usageColor", color);
    bar->setStyleSheet(QString("QProgressBar { border: 1px solid palette(mid); border-radius: 3px;"
        " background: palette(base); color: palette(text); }"
        " QProgressBar::chunk { border-radius: 2px; background: %1; }").arg(color.name()));
}

void ResourceUsageWidget::refresh() {
    const auto cpu = sampleCpu();
    std::optional<int> cpuPercent;
    if (cpu && previous_ && cpu->total > previous_->total && cpu->idle >= previous_->idle) {
        const double total = static_cast<double>(cpu->total - previous_->total);
        const double idle = static_cast<double>(cpu->idle - previous_->idle);
        cpuPercent = std::clamp(static_cast<int>(std::lround(100.0 * (1.0 - idle / total))), 0, 100);
    }
    previous_ = cpu;
    display(cpu_, cpuPercent);
    display(memory_, sampleMemory());
}

std::optional<ResourceUsageWidget::CpuTimes> ResourceUsageWidget::sampleCpu() {
#ifdef Q_OS_WIN
    FILETIME idle{}, kernel{}, user{};
    if (!GetSystemTimes(&idle, &kernel, &user)) return std::nullopt;
    const auto ticks = [](const FILETIME& time) {
        return (quint64(time.dwHighDateTime) << 32) | time.dwLowDateTime;
    };
    return CpuTimes{ticks(kernel) + ticks(user), ticks(idle)};
#elif defined(Q_OS_LINUX)
    QFile stat("/proc/stat");
    if (!stat.open(QIODevice::ReadOnly)) return std::nullopt;
    const auto fields = stat.readLine().simplified().split(' ');
    if (fields.size() < 9 || fields[0] != "cpu") return std::nullopt;
    CpuTimes cpu{0, 0};
    for (int i = 1; i <= 8; ++i) {
        bool valid = false;
        const quint64 ticks = fields[i].toULongLong(&valid);
        if (!valid) return std::nullopt;
        cpu.total += ticks;
        if (i == 4 || i == 5) cpu.idle += ticks;
    }
    return cpu;
#else
    return std::nullopt;
#endif
}

std::optional<int> ResourceUsageWidget::sampleMemory() {
#ifdef Q_OS_WIN
    MEMORYSTATUSEX status{};
    status.dwLength = sizeof(status);
    if (!GlobalMemoryStatusEx(&status)) return std::nullopt;
    return static_cast<int>(status.dwMemoryLoad);
#elif defined(Q_OS_LINUX)
    QFile info("/proc/meminfo");
    if (!info.open(QIODevice::ReadOnly)) return std::nullopt;
    quint64 total = 0, available = 0;
    bool haveAvailable = false;
    for (auto line = info.readLine(); !line.isEmpty(); line = info.readLine()) {
        const auto fields = line.simplified().split(' ');
        if (fields.size() < 2) continue;
        if (fields[0] == "MemTotal:") total = fields[1].toULongLong();
        if (fields[0] == "MemAvailable:") available = fields[1].toULongLong(&haveAvailable);
        if (total && haveAvailable) break;
    }
    if (!total || !haveAvailable || available > total) return std::nullopt;
    return static_cast<int>(std::lround(100.0 * (total - available) / total));
#else
    return std::nullopt;
#endif
}

}  // namespace bf
