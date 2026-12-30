#include "ui/video_dock.h"

#include "i18n/i18n_service.h"
#include "ui/video_panel.h"

#include <QEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QMainWindow>
#include <QScreen>
#include <QSizeGrip>
#include <QSignalBlocker>
#include <QStyle>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>
#include <algorithm>

namespace bf {
VideoDock::VideoDock(VideoPanel* panel, I18nService* i18n, QMainWindow* host)
    : QDockWidget(host), i18n_(i18n), titleLabel_(new QLabel(this)), dockButton_(new QToolButton(this)),
      closeButton_(new QToolButton(this)), sizeGrip_(nullptr) {
    setObjectName("eegVideoPanel");
    setAllowedAreas(Qt::BottomDockWidgetArea);
    setFeatures(DockWidgetMovable | DockWidgetFloatable | DockWidgetClosable);

    auto* titleBar = new QWidget(this);
    titleBar->setObjectName("eegVideoTitleBar");
    titleBar->setCursor(Qt::SizeAllCursor);
    auto* titleLayout = new QHBoxLayout(titleBar);
    titleLayout->setContentsMargins(8, 2, 4, 2);
    titleLayout->setSpacing(4);
    titleLabel_->setAttribute(Qt::WA_TransparentForMouseEvents);
    titleLayout->addWidget(titleLabel_, 1);
    dockButton_->setObjectName("eegVideoDockButton");
    closeButton_->setObjectName("eegVideoCloseButton");
    closeButton_->setIcon(style()->standardIcon(QStyle::SP_TitleBarCloseButton));
    for (auto* button : {dockButton_, closeButton_}) {
        button->setAutoRaise(true);
        button->setCursor(Qt::ArrowCursor);
        titleLayout->addWidget(button);
    }
    // The empty part of the title bar propagates mouse events to QDockWidget.
    setTitleBarWidget(titleBar);

    auto* content = new QWidget(this);
    auto* layout = new QVBoxLayout(content);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(panel, 1);
    sizeGrip_ = new QSizeGrip(content);
    sizeGrip_->setObjectName("eegVideoResizeGrip");
    sizeGrip_->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    layout->addWidget(sizeGrip_, 0, Qt::AlignRight | Qt::AlignBottom);
    sizeGrip_->hide();
    setWidget(content);
    host->addDockWidget(Qt::BottomDockWidgetArea, this);
    hide();
    host->installEventFilter(this);

    connect(dockButton_, &QToolButton::clicked, this, [this] {
        if (isFloating()) {
            setFloating(false);
            return;
        }
        setFloating(true);
        // A docked panel is deliberately short. Give a button-opened window
        // a useful video area when Qt has no larger floating size to restore.
        if (height() >= 320 || !screen()) return;
        const QRect available = screen()->availableGeometry();
        const QSize target = QSize(640, 400).boundedTo(available.size());
        resize(target);
        move(std::clamp(x(), available.left(), available.left() + std::max(0, available.width() - width())),
             std::clamp(y(), available.top(), available.top() + std::max(0, available.height() - height())));
    });
    connect(closeButton_, &QToolButton::clicked, this, &QWidget::close);
    connect(i18n_, &I18nService::languageChanged, this, &VideoDock::retranslateUi);
    connect(this, &QDockWidget::topLevelChanged, this, [this](bool floating) {
        sizeGrip_->setVisible(floating);
        retranslateUi();
    });
    connect(this, &QDockWidget::visibilityChanged, this, [this, host, sized = false](bool visible) mutable {
        if (!visible || sized || isFloating()) return;
        sized = true;
        QTimer::singleShot(0, this, [this, host] {
            if (isVisible() && !isFloating())
                host->resizeDocks({this}, {std::max(160, minimumSizeHint().height())}, Qt::Vertical);
        });
    });
    retranslateUi();
}

bool VideoDock::eventFilter(QObject* watched, QEvent* event) {
    if (watched == parentWidget() && isFloating()) {
        if (event->type() == QEvent::Hide && !isHidden()) {
            // Preserve the user's View-menu preference when the host is hidden.
            showWithHost_ = true;
            const QSignalBlocker blocker(this);
            hide();
        } else if (event->type() == QEvent::Show && showWithHost_) {
            showWithHost_ = false;
            const QSignalBlocker blocker(this);
            show();
        }
    }
    return QDockWidget::eventFilter(watched, event);
}

void VideoDock::retranslateUi() {
    const auto title = i18n_->text("app.video.panel");
    setWindowTitle(title);
    titleLabel_->setText(title);
    const auto move = i18n_->text(isFloating() ? "app.video.dock" : "app.video.undock");
    dockButton_->setText(move);
    dockButton_->setAccessibleName(move);
    closeButton_->setToolTip(i18n_->text("app.video.hide"));
    closeButton_->setAccessibleName(closeButton_->toolTip());
    titleBarWidget()->setToolTip(i18n_->text("app.video.drag_hint"));
}
}  // namespace bf
