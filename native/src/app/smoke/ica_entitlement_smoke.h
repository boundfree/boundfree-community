#pragma once

#include "ui/main_window.h"

#include <QApplication>
#include <QElapsedTimer>
#include <QFile>
#include <QSettings>
#include <QTemporaryDir>
#include <QThread>
#include <iostream>

inline int smokeIcaEntitlement(int argc, char** argv, const bf::VersionInfo& version,
    const QString& repoRoot, const QString& filteredLicense, const QString& icaLicense) {
    QApplication app(argc, argv);
    QTemporaryDir preferences;
    if (!preferences.isValid()) return 1;
    qputenv("APPDATA", preferences.path().toUtf8());
    qputenv("XDG_DATA_HOME", preferences.path().toUtf8());
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, preferences.path());

    bf::I18nService i18n(repoRoot);
    QString error;
    if (!i18n.loadLocale("en_US", &error)) return 1;
    bf::MainWindow window(version, &i18n, repoRoot);
    window.show();
    const auto fail = [](const char* reason) {
        std::cerr << "smoke-ui-ica-entitlement-failed " << reason << '\n';
        return 1;
    };
    auto* entry = window.findChild<QAction*>("eegOpenSeparation");
    auto* license = window.findChild<bf::ExportController*>(QString(), Qt::FindDirectChildrenOnly);
    if (!entry || entry->isEnabled() || !license) return fail("initial_state");
    const auto activate = [license](const QString& path) {
        QFile key(path);
        return key.open(QIODevice::ReadOnly) && license->activatePro(QString::fromUtf8(key.readAll())).ok();
    };
    if (!activate(filteredLicense) || !license->canExportFiltered() || entry->isEnabled())
        return fail("export_only_entitlement");
    if (!activate(icaLicense) || license->canExportFiltered() || !entry->isEnabled())
        return fail("ica_only_entitlement");
    entry->trigger();
    auto* ica = window.findChild<QMainWindow*>("eegIcaWindow");
    if (!ica || !ica->isVisible()) return fail("workspace_not_open");
    auto* teaching = ica->findChild<QAction*>("openTeachingRecording");
    auto* source = ica->findChild<QTableWidget*>("separationChannels");
    auto* components = ica->findChild<QTableWidget*>("separationComponents");
    auto* start = ica->findChild<QPushButton*>("separationMainAction");
    if (!teaching || !source || !components || !start) return fail("workspace_controls");
    const auto waitFor = [&app](auto condition) {
        QElapsedTimer time;
        time.start();
        while (!condition() && time.elapsed() < 30000) {
            app.processEvents();
            QThread::msleep(5);
        }
        return condition();
    };
    teaching->trigger();
    if (!waitFor([&] { return source->rowCount() == 5 && start->isEnabled(); }))
        return fail("teaching_source");
    start->click();
    if (!waitFor([&] { return components->rowCount() == 3; })) return fail("ica_fit");
    if (!activate(filteredLicense) || entry->isEnabled() || ica->isVisible() || components->rowCount() != 0)
        return fail("entitlement_removed");
    std::cout << "smoke-ui-ica-entitlement-ok independent=true teaching_fit=true relock=true\n";
    return 0;
}
