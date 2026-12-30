#include "ui/floating_parameter_panel.h"

#include "ui/paper_icons.h"

#include <QApplication>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>
#include <algorithm>

namespace bf {
FloatingParameterPanel::FloatingParameterPanel(QWidget* host, QWidget* dock, QWidget* content)
    : QFrame(host), dock_(dock), grip_(new QToolButton(this)), returnButton_(new QToolButton(dock)) {
    setObjectName("eegParameterPanel");
    setAttribute(Qt::WA_StyledBackground);

    grip_->setObjectName("eegParameterGrip");
    grip_->setCursor(Qt::SizeAllCursor);
    grip_->setFocusPolicy(Qt::StrongFocus);
    grip_->setIcon(paperIcon(PaperIcon::Grip));
    grip_->setFixedHeight(20);
    grip_->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    grip_->installEventFilter(this);
    returnButton_->setObjectName("eegReturnParameters");
    auto* dockLayout = new QVBoxLayout(dock_);
    dockLayout->addWidget(returnButton_, 0, Qt::AlignCenter);
    returnButton_->hide();
    connect(returnButton_, &QToolButton::clicked, this, [this] {
        floatingPosition_.reset();
        place();
    });
    host->installEventFilter(this);
    dock_->installEventFilter(this);
    dock_->parentWidget()->installEventFilter(this);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 2, 4, 4);
    layout->setSpacing(0);
    layout->addWidget(grip_);
    layout->addWidget(content, 1);
}

void FloatingParameterPanel::setDarkTheme(bool dark) {
    grip_->setIcon(paperIcon(PaperIcon::Grip, dark));
}

void FloatingParameterPanel::setMoveInstructions(const QString& text, const QString& returnText) {
    returnButton_->setText(returnText);
    grip_->setToolTip(text);
    grip_->setAccessibleName(text);
}

bool FloatingParameterPanel::event(QEvent* event) {
    const bool handled = QFrame::event(event);
    if (event->type() == QEvent::LayoutRequest || event->type() == QEvent::Show
        || event->type() == QEvent::Hide || event->type() == QEvent::PaletteChange) {
        schedulePlacement();
    }
    return handled;
}

bool FloatingParameterPanel::eventFilter(QObject* watched, QEvent* event) {
    if (watched != grip_) {
        if (event->type() == QEvent::Move || event->type() == QEvent::Resize) schedulePlacement();
        return QFrame::eventFilter(watched, event);
    }

    switch (event->type()) {
    case QEvent::MouseButtonPress: {
        const auto* mouse = static_cast<QMouseEvent*>(event);
        if (mouse->button() != Qt::LeftButton) break;
        dragging_ = true;
        dragOffset_ = mapFromGlobal(mouse->globalPosition().toPoint());
        grip_->setFocus(Qt::MouseFocusReason);
        grip_->setCursor(Qt::ClosedHandCursor);
        return true;
    }
    case QEvent::MouseMove: {
        if (!dragging_) break;
        const auto* mouse = static_cast<QMouseEvent*>(event);
        if (!(mouse->buttons() & Qt::LeftButton)) break;
        const auto position = parentWidget()->mapFromGlobal(mouse->globalPosition().toPoint());
        if (!floatingPosition_ && (position - dragOffset_ - pos()).manhattanLength() < QApplication::startDragDistance())
            return true;
        moveCard(position - dragOffset_);
        return true;
    }
    case QEvent::MouseButtonRelease: {
        if (!dragging_ || static_cast<QMouseEvent*>(event)->button() != Qt::LeftButton) break;
        dragging_ = false;
        grip_->setCursor(Qt::SizeAllCursor);
        const auto release = static_cast<QMouseEvent*>(event)->globalPosition().toPoint();
        if (floatingPosition_ && dock_->rect().contains(dock_->mapFromGlobal(release))) {
            floatingPosition_.reset();
            place();
        }
        return true;
    }
    case QEvent::UngrabMouse:
        dragging_ = false;
        grip_->setCursor(Qt::SizeAllCursor);
        break;
    case QEvent::MouseButtonDblClick:
        if (static_cast<QMouseEvent*>(event)->button() != Qt::LeftButton) break;
        floatingPosition_.reset();
        place();
        return true;
    case QEvent::KeyPress: {
        const auto* key = static_cast<QKeyEvent*>(event);
        switch (key->key()) {
        case Qt::Key_Home: floatingPosition_.reset(); place(); return true;
        case Qt::Key_Left: moveCard(pos() + QPoint(-20, 0)); return true;
        case Qt::Key_Right: moveCard(pos() + QPoint(20, 0)); return true;
        case Qt::Key_Up: moveCard(pos() + QPoint(0, -20)); return true;
        case Qt::Key_Down: moveCard(pos() + QPoint(0, 20)); return true;
        }
        break;
    }
    default:
        break;
    }
    return QFrame::eventFilter(watched, event);
}

void FloatingParameterPanel::schedulePlacement() {
    if (placementScheduled_) return;
    placementScheduled_ = true;
    QTimer::singleShot(0, this, [this] {
        placementScheduled_ = false;
        place();
    });
}

void FloatingParameterPanel::place() {
    dock_->setVisible(!isHidden());
    returnButton_->setVisible(floatingPosition_.has_value());
    if (isHidden()) return;
    if (floatingPosition_) {
        resize(floatingSize_.boundedTo(parentWidget()->size()));
        move(boundedPosition(*floatingPosition_));
    } else {
        setGeometry(QRect(dock_->mapTo(parentWidget(), QPoint()), dock_->size()));
    }
    raise();
}

void FloatingParameterPanel::moveCard(const QPoint& position) {
    if (!floatingPosition_) floatingSize_ = size();
    floatingPosition_ = boundedPosition(position);
    place();
}

QPoint FloatingParameterPanel::boundedPosition(const QPoint& position) const {
    return {std::clamp(position.x(), 0, std::max(0, parentWidget()->width() - width())),
            std::clamp(position.y(), 0, std::max(0, parentWidget()->height() - height()))};
}

} // namespace bf
