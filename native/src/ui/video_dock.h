#pragma once

#include <QDockWidget>

class QLabel;
class QMainWindow;
class QSizeGrip;
class QToolButton;

namespace bf {
class I18nService;
class VideoPanel;

class VideoDock final : public QDockWidget {
public:
    VideoDock(VideoPanel* panel, I18nService* i18n, QMainWindow* host);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void retranslateUi();

    I18nService* i18n_;
    QLabel* titleLabel_;
    QToolButton* dockButton_;
    QToolButton* closeButton_;
    QSizeGrip* sizeGrip_;
    bool showWithHost_ = false;
};
}  // namespace bf
