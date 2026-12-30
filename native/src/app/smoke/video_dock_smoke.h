#pragma once

#include "ui/main_window.h"
#include "ui/video_panel.h"

#include <QApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QMouseEvent>
#include <QTimer>
#include <QToolButton>
#include <iostream>

inline int smokeVideoDock(int argc, char** argv, const bf::VersionInfo& version,
                          const QString& repoRoot, const QString& mediaPath) {
    QApplication app(argc, argv);
    bf::I18nService i18n(repoRoot);
    const auto fail = [](const char* step) {
        std::cerr << "smoke-ui-video-dock-failed " << step << '\n';
        return 1;
    };
    QString error;
    if (!i18n.loadLocale("zh_CN", &error)) return fail("locale");
    bf::MainWindow window(version, &i18n, repoRoot);
    window.resize(1260, 800);
    window.show();
    bf::FileOpenResult source;
    source.session.ok = true;
    source.session.path = "video-dock-eeg.csv";
    source.session.fs = 250;
    source.session.nChannels = 1;
    source.session.nSamples = 2000;
    source.session.duration = 8;
    source.session.chNames = {"EEG"};
    source.waveform.fs = 250;
    source.waveform.t1 = 8;
    source.waveform.channelNames = source.session.chNames;
    source.waveform.data = {std::vector<float>(2000, 0)};
    window.showFileOpenResult(source);
    auto* host = window.findChild<QMainWindow*>("eegSignalDockHost");
    auto* dock = window.findChild<QDockWidget*>("eegVideoPanel");
    auto* toggle = window.findChild<QAction*>("eegToggleVideo");
    if (!host || !dock || !toggle || !toggle->isEnabled() || !dock->isHidden()) return fail("initial_layout");
    auto* button = dock->findChild<QToolButton*>("eegVideoDockButton");
    auto* close = dock->findChild<QToolButton*>("eegVideoCloseButton");
    auto* panel = dock->findChild<bf::VideoPanel*>();
    auto* waveform = host->findChild<bf::WaveformWidget*>();
    auto* title = dock->titleBarWidget();
    if (!button || !close || !panel || !waveform || !title) return fail("widgets");
    const auto settle = [] {
        QEventLoop loop;
        QTimer::singleShot(50, &loop, &QEventLoop::quit);
        loop.exec();
    };
    settle();
    const int hiddenHeight = waveform->height();
    if (!mediaPath.isEmpty()) {
        if (!window.loadVideoForBrowser(mediaPath)) return fail("media_open");
        QElapsedTimer timer;
        timer.start();
        while (panel->videoDurationSeconds() <= 0 && timer.elapsed() < 7000) settle();
        if (panel->videoDurationSeconds() <= 0) return fail("media_duration");
        auto* offset = panel->findChild<QDoubleSpinBox*>();
        if (!offset) return fail("offset_control");
        offset->setValue(-0.10);
        emit panel->offsetApplyRequested();
        panel->syncTo(0.2, true);
        timer.restart();
        while (panel->renderedFrameCount() == 0 && timer.elapsed() < 4000) settle();
        if (!panel->renderedFrameCount()) return fail("media_frame");
        panel->syncTo(0.2, false);
    } else {
        toggle->trigger();
    }
    settle();
    const auto docked = [&] {
        return !dock->isFloating() && !dock->isWindow() && dock->isVisible() && toggle->isChecked()
            && host->dockWidgetArea(dock) == Qt::BottomDockWidgetArea
            && waveform->mapToGlobal(waveform->rect().bottomLeft()).y() < dock->mapToGlobal(QPoint{}).y();
    };
    if (!docked() || waveform->height() >= hiddenHeight) return fail("docked_below_waveform");
    const int dockedHeight = waveform->height();
    const double duration = panel->videoDurationSeconds();
    const auto checkMedia = [&] {
        return mediaPath.isEmpty() || (panel->isLoaded() && panel->videoDurationSeconds() == duration
                                       && panel->offsetSeconds() == -0.10 && panel->renderedFrameCount() > 0);
    };

    const auto mouse = [title](QEvent::Type type, const QPoint& global, Qt::MouseButton button,
                               Qt::MouseButtons buttons) {
        QMouseEvent event(type, QPointF(title->mapFromGlobal(global)), QPointF(global), button, buttons, Qt::NoModifier);
        QApplication::sendEvent(title, &event);
    };
    const auto drag = [&](const QPoint& start, const QPoint& end) {
        mouse(QEvent::MouseButtonPress, start, Qt::LeftButton, Qt::LeftButton);
        mouse(QEvent::MouseMove, start + (end - start) / 2, Qt::NoButton, Qt::LeftButton);
        mouse(QEvent::MouseMove, end, Qt::NoButton, Qt::LeftButton);
        mouse(QEvent::MouseButtonRelease, end, Qt::LeftButton, Qt::NoButton);
        settle();
    };
    const auto grip = [&] { return title->mapToGlobal(QPoint(20, title->height() / 2)); };
    drag(grip(), host->mapToGlobal(QPoint(host->width() - 30, -35)));
    if (!dock->isFloating() || !dock->isWindow() || !dock->isVisible() || !toggle->isChecked()
        || waveform->height() <= dockedHeight || !checkMedia()) return fail("drag_out");
    if (!mediaPath.isEmpty()) {
        const int before = panel->renderedFrameCount();
        panel->syncTo(0.3, true);
        QElapsedTimer timer;
        timer.start();
        while (panel->renderedFrameCount() == before && timer.elapsed() < 4000) settle();
        if (panel->renderedFrameCount() == before) return fail("floating_media_frame");
        panel->syncTo(0.3, false);
    }
    const auto target = host->mapToGlobal(QPoint(host->width() / 2, host->height() - 5));
    drag(grip(), target);
    if (!docked() || !checkMedia()) return fail("drag_back");
    button->click();
    settle();
    if (!dock->isFloating() || !checkMedia()) return fail("pop_out_button");
    const QString directory = qEnvironmentVariable("BF_LAYOUT_SCREENSHOT_DIR");
    if (!directory.isEmpty() && QDir().mkpath(directory))
        dock->grab().save(QDir(directory).filePath("video-floating.png"));
    button->click();
    settle();
    if (!docked() || !checkMedia()) return fail("dock_button");
    if (!directory.isEmpty() && QDir().mkpath(directory))
        window.grab().save(QDir(directory).filePath("video-docked.png"));
    button->click();
    close->click();
    settle();
    if (dock->isVisible() || toggle->isChecked() || !checkMedia()) return fail("close_hides");
    toggle->trigger();
    settle();
    if (!dock->isVisible() || !toggle->isChecked() || !checkMedia()) return fail("view_reopens");
    window.hide();
    settle();
    if (dock->isVisible()) return fail("parent_hides");
    window.show();
    settle();
    if (!dock->isVisible() || !toggle->isChecked() || !dock->isFloating() || !checkMedia())
        return fail("parent_restores");
    std::cout << "smoke-ui-video-dock-ok drag=true buttons=true visibility=true media="
              << (!mediaPath.isEmpty()) << '\n';
    return 0;
}
