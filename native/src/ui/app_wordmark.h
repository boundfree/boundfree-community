#pragma once

#include "ui/paper_palette.h"

#include <QImage>
#include <QLabel>
#include <QPainter>
#include <QtMath>

namespace bf {

class AppWordmark final : public QLabel {
public:
    enum class Placement { MenuBar, Welcome };

    AppWordmark(const QString& text, Placement placement, QWidget* parent)
        : QLabel(text, parent), mask_(QStringLiteral(":/branding/wordmark_mask.png")),
          inkWidth_(placement == Placement::MenuBar ? 144 : 220) {
        const bool inMenu = placement == Placement::MenuBar;
        setObjectName(inMenu ? "boundFreeWordmark" : "brandLogo");
        setTextFormat(Qt::PlainText);
        if (inMenu) setContentsMargins(8, 13, 34, 5);
        setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        setDarkTheme(false);
    }

    QSize sizeHint() const override {
        const auto insets = contentsMargins();
        // Reserve space for the ascenders and the full width of the lettering.
        return QSize(inkWidth_ + insets.left() + insets.right(),
                     qCeil(inkHeight()) + insets.top() + insets.bottom());
    }
    QSize minimumSizeHint() const override { return sizeHint(); }

    void setDarkTheme(bool dark) {
        const QColor ink = dark ? QColor(Qt::white) : paperPalette(false).accent;
        if (ink == ink_) return;
        ink_ = ink;
        tinted_ = QImage(mask_.size(), QImage::Format_ARGB32_Premultiplied);
        tinted_.fill(ink);
        fitted_ = {};
        if (!tinted_.isNull()) {
            QPainter tint(&tinted_);
            tint.setCompositionMode(QPainter::CompositionMode_DestinationIn);
            tint.drawImage(0, 0, mask_);
        }
        update();
    }

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        if (tinted_.isNull()) {
            painter.setPen(ink_);
            painter.drawText(contentsRect(), Qt::AlignRight | Qt::AlignVCenter, text());
            return;
        }
        const qreal scale = painter.device()->devicePixelRatioF();
        const QSize pixels(qRound(inkWidth_ * scale), qRound(inkHeight() * scale));
        if (fitted_.size() != pixels || !qFuzzyCompare(fitted_.devicePixelRatio(), scale)) {
            // Downsample the full-resolution mask before painting for smooth thin strokes.
            fitted_ = tinted_.scaled(pixels, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
            fitted_.setDevicePixelRatio(scale);
        }
        const QSizeF ink = fitted_.deviceIndependentSize();
        const QRectF content(contentsRect());
        const auto alignToPixel = [scale](qreal position) { return qRound(position * scale) / scale; };
        painter.drawImage(QPointF(alignToPixel(content.right() - ink.width()),
                                  alignToPixel(content.center().y() - ink.height() / 2)), fitted_);
    }

private:
    qreal inkHeight() const {
        return inkWidth_ * (mask_.isNull() ? 0.21 : qreal(mask_.height()) / mask_.width());
    }

    QImage mask_, tinted_, fitted_;
    QColor ink_;
    const int inkWidth_;
};
}  // namespace bf
