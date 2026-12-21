#pragma once

#include "ui/main_window.h"

#include <QApplication>
#include <QDir>
#include <QEventLoop>
#include <QGlyphRun>
#include <QImage>
#include <QKeySequence>
#include <QLabel>
#include <QListWidget>
#include <QMenuBar>
#include <QPushButton>
#include <QTextBrowser>
#include <QTextLayout>
#include <iostream>

inline int smokeHelpCenter(int argc, char** argv, const bf::VersionInfo& version, const QString& repoRoot) {
    QApplication app(argc, argv);
    bf::I18nService i18n(repoRoot);
    const auto fail = [](const char* step) {
        std::cerr << "smoke-ui-help-center-failed " << step << '\n';
        return 1;
    };
    QString error;
    if (!i18n.loadLocale("zh_CN", &error)) return fail("locale");
    bf::MainWindow window(version, &i18n, repoRoot);
    window.resize(950, 650);
    window.show();
    app.processEvents();
    auto* menu = window.findChild<QMenu*>("eegHelpMenu");
    auto* guide = window.findChild<QAction*>("eegHelpGuide");
    auto* about = window.findChild<QAction*>("eegHelpAbout");
    if (version.productName != QStringLiteral("BoundFree-EEG/ECoG")
        || window.windowTitle().contains(version.productName) == false) return fail("product_name");
    if (!menu || !guide || !about || guide->shortcuts() != QKeySequence::keyBindings(QKeySequence::HelpContents))
        return fail("menu_actions");
    const auto menus = window.menuBar()->actions();
    if (menus.size() < 2 || menus.last() != menu->menuAction() ||
        menus.at(menus.size() - 2)->text() != i18n.text("app.menu.theme")) return fail("menu_order");
    auto* tools = window.findChild<QMenu*>("toolsMenu");
    const auto toolsIndex = tools ? menus.indexOf(tools->menuAction()) : -1;
    if (toolsIndex < 0 || toolsIndex + 1 >= menus.size()
        || menus.at(toolsIndex + 1)->text() != i18n.text("app.menu.language")) return fail("tools_menu_order");

    auto* wordmark = qobject_cast<QLabel*>(window.menuBar()->cornerWidget(Qt::TopRightCorner));
    if (!wordmark || !wordmark->isVisibleTo(&window) || wordmark->text() != "BoundFree" ||
        !wordmark->pixmap().isNull())
        return fail("wordmark_light");
    auto* welcome = window.findChild<QLabel*>("brandLogo");
    if (!welcome || !welcome->isVisibleTo(&window) || welcome->text() != "BoundFree" ||
        !welcome->pixmap().isNull()) return fail("welcome_wordmark");
    const auto paintedBounds = [](const QImage& mark, const QColor& ink) {
        QRect bounds;
        for (int y = 0; y < mark.height(); ++y)
            for (int x = 0; x < mark.width(); ++x)
                if (mark.pixelColor(x, y) == ink) bounds |= QRect(x, y, 1, 1);
        return bounds;
    };
    const auto wordmarkPaints = [&](const QColor& ink) {
        const auto mark = wordmark->grab().toImage();
        const auto bounds = paintedBounds(mark, ink);
        const qreal scale = mark.devicePixelRatio();
        const qreal width = bounds.width() / scale;
        const qreal topGap = bounds.top() / scale;
        const qreal bottomGap = (mark.height() - bounds.bottom() - 1) / scale;
        return width >= 132 && width <= 145 && bounds.height() / scale >= 21 &&
            topGap >= 12 && bottomGap >= 4 && topGap - bottomGap >= 5 &&
            (mark.width() - bounds.right() - 1) / scale >= 32;
    };
    const auto welcomePaints = [&](const QColor& ink) {
        const auto mark = welcome->grab().toImage();
        const auto bounds = paintedBounds(mark, ink);
        const qreal scale = mark.devicePixelRatio();
        return bounds.width() / scale >= 205 && bounds.height() / scale >= 35;
    };
    if (!wordmarkPaints(QColor("#660874")) || !welcomePaints(QColor("#660874")))
        return fail("wordmark_light_paint");
    const auto screenshots = qEnvironmentVariable("BF_LAYOUT_SCREENSHOT_DIR");
    const auto screenshotMenu = [&](const QString& name) {
        if (!screenshots.isEmpty() && QDir().mkpath(screenshots))
            window.menuBar()->grab().save(QDir(screenshots).filePath(name));
    };
    const auto screenshotWelcome = [&](const QString& name) {
        if (!screenshots.isEmpty() && QDir().mkpath(screenshots))
            window.grab().save(QDir(screenshots).filePath(name));
    };
    screenshotMenu("wordmark-light.png");
    screenshotWelcome("welcome-light.png");
    const QImage iconImage(QStringLiteral(":/branding/app_icon.png"));
    const auto midpoint = iconImage.width() / 2;
    const bool isBubble = !iconImage.isNull() && iconImage.pixelColor(midpoint, midpoint).alpha() == 0 &&
        iconImage.pixelColor(midpoint, iconImage.height() / 6) == QColor("#660874");
    if (!isBubble) return fail("bubble_icon");
    for (auto* action : menus) {
        if (window.menuBar()->actionGeometry(action).intersects(wordmark->geometry()))
            return fail("wordmark_over_menu");
    }

    guide->trigger();
    auto* dialog = window.findChild<QDialog*>("eegHelpCenter");
    if (!dialog || !dialog->isVisible()) return fail("guide_open_without_data");
    auto* pages = dialog->findChild<QTabWidget*>("eegHelpPages");
    auto* topics = dialog->findChild<QListWidget*>("eegHelpTopics");
    auto* article = dialog->findChild<QTextBrowser*>("eegHelpArticle");
    auto* details = dialog->findChild<QTextBrowser*>("eegHelpAboutText");
    auto* close = dialog->findChild<QPushButton*>("eegHelpClose");
    if (!pages || !topics || !article || !details || !close || topics->count() != 9 || pages->currentIndex() != 0)
        return fail("guide_widgets");
    const QStringList bodies{"files", "waveform", "channels", "analysis", "markers", "device", "export", "video", "interface"};
    const auto screenshotDir = qEnvironmentVariable("BF_LAYOUT_SCREENSHOT_DIR");
    const auto screenshot = [&](const QString& name) {
        if (screenshotDir.isEmpty() || !QDir().mkpath(screenshotDir)) return;
        app.processEvents();
        dialog->grab().save(QDir(screenshotDir).filePath(name + ".png"));
    };
    for (const QString& locale : {QString("zh_CN"), QString("en_US"), QString("ja_JP"), QString("zh_TW"), QString("pseudo")}) {
        if (!i18n.loadLocale(locale, &error)) return fail("change_locale");
        app.processEvents();
        if (!window.menuBar()->font().bold()) return fail("menu_bar_weight");
        const bool localizedLatin = locale != QStringLiteral("en_US");
        for (auto* widget : {static_cast<QWidget*>(window.menuBar()), static_cast<QWidget*>(menu),
                             static_cast<QWidget*>(close), static_cast<QWidget*>(article)}) {
            widget->ensurePolished();
            QTextLayout text(QStringLiteral("EEG"), widget->font());
            text.beginLayout();
            text.createLine().setLineWidth(100);
            text.endLayout();
            const auto glyphs = text.glyphRuns();
            if (glyphs.isEmpty() || (glyphs.front().rawFont().familyName() == QStringLiteral("Sriracha")) != localizedLatin) {
                std::cerr << locale.toStdString() << ' ' << widget->metaObject()->className() << ' '
                          << widget->font().family().toStdString() << '\n';
                return fail("localized_latin_font");
            }
        }
        if (menu->title() != i18n.text("app.menu.help") || guide->text() != i18n.text("app.help.guide") ||
            about->text() != i18n.text("app.help.about") || pages->tabText(0) != guide->text() ||
            pages->tabText(1) != about->text() || dialog->windowTitle() != menu->title()
            || close->text() != i18n.text("app.help.close"))
            return fail("menu_or_tab_translation");
        guide->trigger();
        for (int row = 0; row < topics->count(); ++row) {
            topics->setCurrentRow(row);
            const auto key = QString("app.help.body.%1").arg(bodies[row]);
            const auto body = i18n.text(key).split('\n', Qt::SkipEmptyParts);
            if (body.isEmpty() || body.front() == key || !article->toPlainText().contains(body.front()) ||
                !article->toPlainText().startsWith(topics->currentItem()->text())) return fail("guide_translation");
        }
        if (locale == "zh_CN") {
            topics->setCurrentRow(7);
            if (!article->toPlainText().contains("+2") || !article->toPlainText().contains("−2"))
                return fail("video_offset");
            screenshot("help-guide-video-zh_CN");
        }
        topics->setCurrentRow(6);
        if (locale == "zh_CN") screenshot("help-guide-zh_CN");
        about->trigger();
        if (pages->currentIndex() != 1 || !details->toPlainText().contains(version.version) ||
            !details->toPlainText().contains(i18n.text("app.help.description")) ||
            !details->toPlainText().contains(i18n.text("app.help.feedback_hint")) ||
            !details->toPlainText().contains("979782334@qq.com") ||
            !details->toHtml().contains("href=\"mailto:") ||
            !details->toHtml().contains("https://github.com/boundfree/boundfree-community/issues"))
            return fail("about_contact_or_translation");
        if (locale == "zh_CN" || locale == "en_US") {
            if (!details->toPlainText().contains("ECoG") || details->toPlainText().contains("LFP"))
                return fail("about_signal_types");
            screenshot("help-about-" + locale);
        }
    }
    guide->trigger();
    if (topics->currentRow() != 6 || pages->currentIndex() != 0) return fail("keeps_selected_topic");
    close->click();
    if (dialog->isVisible() || !window.isVisible()) return fail("close_help");
    about->trigger();
    if (!dialog->isVisible() || window.findChildren<QDialog*>("eegHelpCenter").size() != 1)
        return fail("reuse_help");
    if (!i18n.loadLocale("en_US", &error)) return fail("locale");
    const auto paintedBackground = [details] {
        const QImage image = details->viewport()->grab().toImage();
        return image.pixelColor(image.width() / 2, image.height() - 8);
    };
    const QColor lightBackground = paintedBackground();
    for (auto* action : window.findChildren<QAction*>())
        if (action->text() == i18n.text("app.theme.dark")) { action->trigger(); break; }
    app.processEvents();
    if (qGray(paintedBackground().rgb()) >= qGray(lightBackground.rgb())) return fail("help_theme");
    if (!window.menuBar()->font().bold()) return fail("menu_bar_dark_weight");
    if (!wordmarkPaints(QColor("#ffffff")) || !welcomePaints(QColor("#ffffff")))
        return fail("wordmark_dark");
    screenshotMenu("wordmark-dark.png");
    screenshot("help-about-dark");
    close->click();
    app.processEvents();
    screenshotWelcome("welcome-dark.png");
    std::cout << "smoke-ui-help-center-ok locales=5 topics=9 version=true contact=true order=true\n";
    return 0;
}
