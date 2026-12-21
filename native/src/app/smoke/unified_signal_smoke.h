#pragma once
#include "ui/main_window.h"
#include "controller/sidecar_slice.h"
#include "dsp/spectral.h"
#include <QApplication>
#include <QEventLoop>
#include <QSettings>
#include <QTemporaryDir>
#include <QTimer>
#include <iostream>
#include <cmath>
namespace bf {
inline int smokeUnifiedSignalTools(int argc,char** argv,const VersionInfo& version,const QString& root){
    QApplication app(argc,argv);QTemporaryDir temp;
    QSettings::setDefaultFormat(QSettings::IniFormat);QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,temp.path());
    QCoreApplication::setOrganizationName("BoundFreeUnifiedSignalTest");QCoreApplication::setApplicationName("workbench");
    qputenv("BF_ACQUISITION_LOG_DIRECTORY",temp.path().toUtf8());
    I18nService i18n(root);QString error;if(!i18n.loadLocale("zh_CN",&error))return 1;
    MainWindow window(version,&i18n,root);window.resize(1280,820);window.show();
    auto* controller=window.findChild<AcquisitionController*>();
    const auto wait=[](int ms){QEventLoop loop;QTimer::singleShot(ms,&loop,&QEventLoop::quit);loop.exec();};
    const auto until=[&](const auto& ready,int timeout=30000){QElapsedTimer timer;timer.start();while(!ready() && timer.elapsed()<timeout)wait(10);return ready();};
    const auto fail=[&](const char* why){std::cerr<<"UNIFIED_SIGNAL_TOOLS FAIL "<<why<<'\n';return 1;};
    window.findChild<QAction*>("deviceManageConnections")->trigger();
    window.findChild<QPushButton*>("deviceSelectSimulator")->click();
    auto* status=window.findChild<QLabel*>("eegAnalysisStatus_0");
    if (!status || !until([&] {
        const auto& raw = window.signalWindow(true);
        return !raw.data.empty() && raw.data.front().size() > 1600 &&
            status->property("analysisState") == "ready";
    })) {
        std::cerr << "samples=" << controller->snapshot().samples << " analysis="
                  << (status ? status->property("analysisState").toString().toStdString() : "missing") << '\n';
        return fail("live_full_samples_and_analysis");
    }
    const auto& full=window.signalWindow(true);
    if(full.displayOnly || full.fs!=250 || full.data.empty() || full.data.front().size()<=1600)return fail("envelope_used_for_analysis");
    for(std::size_t i=1;i<full.sampleTimes.front().size();++i)
        if(std::abs(full.sampleTimes[0][i]-full.sampleTimes[0][i-1]-.004)>1e-7)return fail("raw_sampling_grid");
    auto* mode=window.findChild<QComboBox*>("eegWaveformDataMode");
    if(!mode->isEnabled() || !window.findChild<QWidget*>("eegChannelPanel")->isEnabled() || !window.findChild<QWidget*>("eegAnalysisPanel")->isVisible())return fail("shared_tools_unavailable");
    controller->startRecording(temp.path());
    if(!until([&]{return controller->snapshot().recording.state==CaptureRecordState::Recording;}))return fail("raw_record_start");
    wait(1200);window.findChild<QPushButton*>("deviceFreeze")->click();wait(50);
    const auto frozen=window.signalWindow(true);const auto before=controller->snapshot().samples;
    auto processing=window.processingViewState();processing.notchEnabled=true;processing.globalBandpassEnabled=true;
    window.setProcessingViewStateForBrowser(processing);wait(200);
    if(window.signalWindow(true).data!=frozen.data || controller->snapshot().samples<=before || controller->snapshot().recording.state!=CaptureRecordState::Recording)return fail("processing_mutates_raw_or_stops_acquisition");
    if(window.signalWindow().data==frozen.data)return fail("processing_not_applied");
    auto* tabs=window.findChild<QTabWidget*>("eegAnalysisTabs");
    if (!tabs || tabs->count() != 4) return fail("analysis_and_annotation_tabs");
    for(int i=0;i<3;++i){tabs->setCurrentIndex(i);auto* state=window.findChild<QLabel*>("eegAnalysisStatus_"+QString::number(i));if(!until([&]{return state->property("analysisState")=="ready";}))return fail("analysis_tool_not_ready");}
    controller->stopRecording();
    if(!until([&]{const auto s=controller->snapshot().recording.state;return s==CaptureRecordState::Saved || s==CaptureRecordState::Partial;}))return fail("raw_record_finalize");
    const auto recorded=controller->snapshot().recording;
    if(!recorded.writtenSamples)return fail("raw_record_empty");
    window.findChild<QPushButton*>("deviceFreeze")->click();wait(600);
    SidecarClient sidecar(root);if(!sidecar.startAndHello(version,30000).ok)return fail("sidecar");
    const auto opened=sidecar.openFile(recorded.path,30000);if(!opened.ok)return fail("recorded_source_open");
    const auto slice=sidecar.getSlice(opened.handle,0,opened.duration,30000);if(!slice.ok)return fail("recorded_source_read");
    const auto replay=normalizedSignalWindow(waveformSliceFromSidecar(opened,slice));
    const auto raw=window.signalWindow(true);const auto origin=opened.capture.value("record_start_sample_index").toString().toULongLong();
    const double first=double(origin)/opened.fs;
    const auto comparable=signalWindowRange(raw,first,first+opened.duration);
    if(comparable.data!=replay.data)return fail("recorded_raw_samples_differ_from_adapter_input");
    for(bool causal:{false,true}){
        SignalProcessor one,two;const auto a=one.process(comparable,processing,causal),b=two.process(replay,processing,causal);
        if(a.data.size()!=b.data.size())return fail("cross_source_processing_shape");
        for(std::size_t c=0;c<a.data.size();++c)for(std::size_t i=0;i<a.data[c].size();++i)
            if(std::abs(a.data[c][i]-b.data[c][i])>1e-4)return fail("cross_source_processing_values");
        const auto pa=dsp::computeWelchPsd(std::vector<double>(a.data[0].begin(),a.data[0].end()),a.fs);
        const auto pb=dsp::computeWelchPsd(std::vector<double>(b.data[0].begin(),b.data[0].end()),b.fs);
        if(pa.values!=pb.values)return fail("cross_source_spectrum");
    }
    FileOpenController files(root,version);
    window.setCloseFileHandler([&]{ files.closeSession(); });
    QObject::connect(&files,&FileOpenController::loaded,&window,[&](const auto& value){window.showFileOpenResult(value);});
    QObject::connect(&files,&FileOpenController::failed,&window,[&](const auto& e){error=e.code;});
    window.setOpenFileHandler([&](const QString& p){files.openInitialWindow(p);});
    window.setOpenCaptureHandler([&](const QString& p,const QString& s){files.openInitialWindow(p,10,s);});
    tabs->setCurrentIndex(0);
    window.openPathForBrowser(recorded.path);
    if(!until([&]{return !window.property("deviceWaveformActive").toBool() && window.signalWindow().fs==250 && status->property("analysisState")=="ready";}) || !error.isEmpty())return fail("replay_shared_tools");
    if(!mode->isEnabled() || !window.findChild<QAction*>("fileExportAction")->isEnabled())return fail("replay_tool_policy");
    if(controller->snapshot().acquisition!=DeviceAcquisitionState::Streaming)return fail("file_view_stops_device");
    // Switching to device discards the reader; reopening the same path must
    // establish a fresh file view while acquisition continues in the background.
    window.findChild<QPushButton*>("deviceGlobalStatus")->click();
    if(!until([&]{return window.property("deviceWaveformActive").toBool() && !window.signalWindow(true).sampleTimes.empty();}))return fail("file_to_device_discard");
    window.openPathForBrowser(recorded.path);
    if(!until([&]{return !window.property("deviceWaveformActive").toBool() && window.signalWindow().fs==250 && status->property("analysisState")=="ready";}) || !error.isEmpty())return fail("file_reader_reopen_after_device");
    controller->stopAcquisition();
    if(!until([&]{return !controller->hasActiveTasks();}))return fail("shutdown");
    std::cout<<"UNIFIED_SIGNAL_TOOLS PASS full_samples=true all_analysis_tools=true processing=true raw_record_independent=true cross_source_values=true cross_source_spectra=true\n";
    return 0;
}
}
