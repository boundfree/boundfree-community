#pragma once

#include "core/version.h"
#include "render/waveform_slice.h"

#include <QElapsedTimer>
#include <QObject>
#include <QTimer>

#include <functional>
#include <memory>

class QAction;
class QMainWindow;
class QMenu;
class QTemporaryDir;

namespace bf {
class AcquisitionController;
class EegSeparationController;
class EegSeparationWorkspace;
class ExportController;
class I18nService;
class LiveIcaController;
struct AppError;

class IcaWorkspaceLauncher final : public QObject {
public:
    IcaWorkspaceLauncher(QMainWindow* owner, QMenu* menu, I18nService*, QString root,
                         VersionInfo, AcquisitionController*, ExportController*,
                         std::function<WaveformSlice()> browserSource);
    ~IcaWorkspaceLauncher() override;
    void setDarkTheme(bool dark);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    bool authorized() const;
    void refreshEntitlement();
    void open();
    void createWindow();
    void retranslate();
    void refreshDevice();
    void readDevice(const QString& stream);
    void useBrowserSource();
    void writeSnapshot(const WaveformSlice& raw, const QString& name);
    void failSnapshot(const AppError& error);
    void cancelSnapshot();
    bool beginSnapshot();

    QMainWindow* owner_;
    I18nService* i18n_;
    QString root_;
    VersionInfo version_;
    AcquisitionController* acquisition_;
    ExportController* proAccess_;
    std::function<WaveformSlice()> browserSource_;
    QAction *entry_, *chooseFile_ = nullptr, *teaching_ = nullptr, *useBrowser_ = nullptr;
    QMainWindow* window_ = nullptr;
    EegSeparationController* analysis_ = nullptr;
    EegSeparationWorkspace* workspace_ = nullptr;
    ExportController* exporter_ = nullptr;
    LiveIcaController* live_ = nullptr;
    std::unique_ptr<QTemporaryDir> snapshots_;
    QTimer entitlementTimer_, collectTimer_;
    QElapsedTimer collectClock_;
    QString collectStream_, deviceSource_;
    quint64 request_ = quint64(1) << 62, exportRequest_ = 0;
    bool dark_ = false, pending_ = false;
};
}  // namespace bf
