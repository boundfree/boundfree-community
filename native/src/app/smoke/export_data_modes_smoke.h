#pragma once

#include "controller/export_controller.h"
#include "render/signal_processor.h"
#include <QCoreApplication>
#include <QDir>
#include <QTimer>
#include <iostream>
#include <functional>

inline int smokeExportDataModes(int argc, char** argv, const bf::VersionInfo& version,
                               const QString& repoRoot, const QString& source, const QString& directory) {
    QCoreApplication app(argc, argv);
    bf::SidecarClient metadata(repoRoot);
    const auto hello = metadata.startAndHello(version, 5000);
    const auto opened = hello.ok ? metadata.openFile(source, 30000) : bf::SidecarOpenResult{};
    if (!opened.ok) return 1;
    const auto samples = metadata.getSlice(opened.handle, 0, 8, 30000);
    metadata.stop();
    if (!samples.ok) return 1;
    bf::ExportController controller(repoRoot, version);
    const QDir output(directory);
    if (!QDir().mkpath(directory)) return 1;
    const bool licensed = controller.canExportFiltered();
    const QStringList modes = licensed ? QStringList{"raw", "filtered", "car", "bipolar"} : QStringList{"raw"};
    const QStringList suffixes{"csv", "h5", "edf"};
    int current = 0, ticks = 0, exitCode = 1;
    QTimer activity;
    activity.setInterval(1);
    QObject::connect(&activity, &QTimer::timeout, [&]() { ++ticks; });
    bf::WaveformSlice raw;
    raw.fs = opened.fs;
    raw.t1 = 8;
    raw.channelNames = opened.chNames;
    raw.data = samples.data;
    bf::ProcessingViewState filters;
    filters.globalBandpassEnabled = true;
    filters.bandpassLow = 1;
    filters.bandpassHigh = 35;
    const auto processed = bf::signalWindowRange(bf::applyProcessingToSlice(raw, filters), 2, 6);
    const auto blocked = output.filePath("processed-cache.h5");
    if (!licensed) {
        int denied = 0;
        const auto connection = QObject::connect(&controller, &bf::ExportController::failed, &app,
            [&](const bf::AppError& error) { if (error.code == "export.pro_required") ++denied; });
        if (controller.exportAsync(source, 2, 6, 8, output.filePath("processed-file.h5"), {},
                                   bf::ExportProcessingOptions{})
            || controller.exportSignalAsync(processed, blocked, {}, {{"processed", false}})
            || denied != 2 || controller.isBusy()) return 1;
        QObject::disconnect(connection);
    }
    const int fileExports = modes.size() * suffixes.size();
    std::function<void()> next;
    next = [&]() {
        if (current == fileExports + (licensed ? 1 : 0)) {
            std::cout << "export-data-modes-ok outputs=" << fileExports << " ticks=" << ticks
                      << " pro=" << (licensed ? "active" : "locked") << '\n';
            exitCode = ticks > 0 ? 0 : 1;
            app.quit();
            return;
        }
        if (current == fileExports) {
            if (!controller.exportSignalAsync(processed, blocked, {{2.5, "stim"}})) app.quit();
            return;
        }
        const int mode = current / suffixes.size();
        std::optional<bf::ExportProcessingOptions> options;
        if (mode) {
            options = bf::ExportProcessingOptions{};
            options->contextStart = 0;
            options->contextEnd = 8;
            if (mode == 1) {
                options->state.notchEnabled = true;
                options->state.globalBandpassEnabled = true;
                options->state.bandpassLow = 1;
                options->state.bandpassHigh = 35;
                options->state.setChannelBandpass(1, {false, 1, 35});
            } else {
                options->state.referenceMode = mode == 2 ? bf::dsp::ReferenceMode::Car : bf::dsp::ReferenceMode::Bipolar;
            }
        }
        const QString path = output.filePath(modes[mode] + "." + suffixes[current % suffixes.size()]);
        if (!controller.exportAsync(source, 2, 6, 8, path, {{2.5, "stim"}, {1.0, "outside"}}, options)) {
            std::cerr << "export-data-modes-failed start_rejected\n";
            app.quit();
        }
        // Subsequent edits must not change the in-flight processing snapshot.
        if (options) options->state.referenceMode = bf::dsp::ReferenceMode::Raw;
    };
    QObject::connect(&controller, &bf::ExportController::completed, &app, [&](const bf::SidecarExportResult& result) {
        const int expectedChannels = current < fileExports && current / suffixes.size() == 3
            ? std::max(1, opened.nChannels - 1) : opened.nChannels;
        if (result.nChannels != expectedChannels || result.nSamples != static_cast<int>(4 * opened.fs) || result.markerCount != 1) {
            std::cerr << "export-data-modes-failed metadata\n";
            app.quit();
            return;
        }
        ++current;
        QTimer::singleShot(0, &app, next);
    });
    QObject::connect(&controller, &bf::ExportController::failed, &app, [&](const bf::AppError& error) {
        std::cerr << "export-data-modes-failed " << error.code.toStdString() << '\n';
        app.quit();
    });
    activity.start();
    QTimer::singleShot(0, &app, next);
    QTimer::singleShot(180000, &app, [&]() { std::cerr << "export-data-modes-failed timeout\n"; app.quit(); });
    app.exec();
    return exitCode;
}
