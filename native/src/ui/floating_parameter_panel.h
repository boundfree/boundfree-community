#pragma once

#include <QFrame>
#include <QPoint>
#include <optional>

class QToolButton;

namespace bf {

class FloatingParameterPanel final : public QFrame {
public:
    FloatingParameterPanel(QWidget* host, QWidget* dock, QWidget* content);
    void setDarkTheme(bool dark);
    void setMoveInstructions(const QString& text, const QString& returnText);

protected:
    bool event(QEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void schedulePlacement();
    void place();
    void moveCard(const QPoint& position);
    QPoint boundedPosition(const QPoint& position) const;

    QWidget* dock_;
    QToolButton* grip_;
    QToolButton* returnButton_;
    std::optional<QPoint> floatingPosition_;
    QSize floatingSize_;
    QPoint dragOffset_;
    bool dragging_ = false;
    bool placementScheduled_ = false;
};

} // namespace bf
