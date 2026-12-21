#pragma once

#include <QApplication>
#include <QFontDatabase>
#include <QWidget>

namespace bf {

inline void applyWorkbenchTypography(const QString& locale) {
    static const QString family = [] {
        const int id = QFontDatabase::addApplicationFont(QStringLiteral(":/branding/Sriracha-Regular.ttf"));
        return QFontDatabase::applicationFontFamilies(id).value(0);
    }();
    if (family.isEmpty()) return;

    // The application rule reaches native widgets, Fluent widgets with explicit
    // fonts, and dialogs. Qt supplies fallback glyphs for the CJK characters.
    const QString style = locale == QStringLiteral("en_US")
        ? QString() : QStringLiteral("QWidget { font-family: \"%1\"; }").arg(family);
    if (qApp->styleSheet() == style) return;
    qApp->setStyleSheet(style);
    if (!style.isEmpty()) return;

    // Controls created inside a styled dialog can keep its inherited family
    // when Qt removes the rule. Restore the workbench family on those controls.
    const auto defaultFamily = QFontDatabase::hasFamily(QStringLiteral("Inter"))
        ? QStringLiteral("Inter") : QApplication::font().family();
    for (auto* widget : QApplication::allWidgets()) {
        auto font = widget->font();
        if (font.family() != family) continue;
        font.setFamily(defaultFamily);
        widget->setFont(font);
    }
}

} // namespace bf
