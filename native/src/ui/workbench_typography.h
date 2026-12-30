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

    // Fluent's popup list mirrors the combo's font on FontChange. Styling the
    // list independently can recursively reset that font during locale changes.
    const QString style = locale == QStringLiteral("en_US")
        ? QString() : QStringLiteral(
            "QLabel, QAbstractButton, QComboBox, QAbstractSpinBox, QLineEdit, "
            "QTextEdit, QPlainTextEdit, QMenuBar, QMenu, QTabBar, QGroupBox, "
            "QStatusBar, QListWidget, QTableView, QTreeView, QHeaderView "
            "{ font-family: \"%1\"; }").arg(family);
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
