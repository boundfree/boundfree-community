#pragma once

#include "core/version.h"

#include <QDialog>

class QListWidget;
class QPushButton;
class QTabWidget;
class QTextBrowser;
class QMainWindow;
class QMenu;

namespace bf {
class I18nService;

class HelpCenter final : public QDialog {
    Q_OBJECT

public:
    static QMenu* installMenu(QMainWindow* window, I18nService* i18n, const VersionInfo& version);
    void refreshTheme();

private:
    HelpCenter(I18nService* i18n, const VersionInfo& version, QWidget* parent);
    void showPage(int index);
    void retranslateUi();
    void showTopic(int row);

    I18nService* i18n_;
    VersionInfo version_;
    QTabWidget* tabs_;
    QListWidget* topics_;
    QTextBrowser* article_;
    QTextBrowser* about_;
    QPushButton* close_;
};
}  // namespace bf
