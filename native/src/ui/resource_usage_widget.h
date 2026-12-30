#pragma once

#include <QFrame>
#include <QtGlobal>
#include <optional>

class QLabel;
class QProgressBar;
class QTimer;

namespace bf {

class I18nService;

class ResourceUsageWidget final : public QFrame {
public:
    explicit ResourceUsageWidget(I18nService* i18n, QWidget* parent = nullptr);

protected:
    void showEvent(QShowEvent* event) override;
    void hideEvent(QHideEvent* event) override;

private:
    void refresh();
    void retranslate();
    void display(QProgressBar* bar, std::optional<int> percent) const;

    struct CpuTimes { quint64 total; quint64 idle; };
    static std::optional<CpuTimes> sampleCpu();
    static std::optional<int> sampleMemory();
    std::optional<CpuTimes> previous_;
    I18nService* i18n_;
    QLabel* cpuLabel_;
    QLabel* memoryLabel_;
    QProgressBar* cpu_;
    QProgressBar* memory_;
    QTimer* timer_;
};

}  // namespace bf
