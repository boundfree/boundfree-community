#pragma once

#include "ui/paper_palette.h"

#include <QIcon>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <array>

namespace bf {

enum class PaperIcon { Previous, Next, Play, Pause, Grip, Folder };

inline QIcon drawPaperIcon(PaperIcon icon, const QColor& stroke, const QColor& disabledStroke) {
    QIcon result;
    for (const auto mode : {QIcon::Normal, QIcon::Disabled}) {
        for (const int scale : {1, 2, 3}) {
            QPixmap image(20 * scale, 20 * scale);
            image.setDevicePixelRatio(scale);
            image.fill(Qt::transparent);
            QPainter ink(&image);
            ink.setRenderHint(QPainter::Antialiasing);
            const QColor color = mode == QIcon::Disabled ? disabledStroke : stroke;
            ink.setPen(QPen(color, 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            QPainterPath line;
            switch (icon) {
            case PaperIcon::Previous:
                ink.translate(20, 0);
                ink.scale(-1, 1);
                [[fallthrough]];
            case PaperIcon::Next:
                line.moveTo(3, 11);
                line.cubicTo(7, 9, 12, 9, 16, 10);
                line.moveTo(11.3, 5);
                line.quadTo(13.6, 7.2, 16.7, 10);
                line.quadTo(13.1, 12.3, 11, 15.1);
                break;
            case PaperIcon::Play:
                line.moveTo(6, 4);
                line.quadTo(10.1, 6.1, 15.1, 10);
                line.quadTo(10, 13.8, 6, 16);
                line.quadTo(6.4, 10, 6, 4);
                break;
            case PaperIcon::Pause:
                line.moveTo(7, 4.5);
                line.quadTo(6.4, 9, 7, 15.5);
                line.moveTo(13, 4.8);
                line.quadTo(12.6, 11, 12.8, 15.2);
                break;
            case PaperIcon::Grip:
                line.moveTo(3, 8);
                line.quadTo(9, 6.9, 17, 8);
                line.moveTo(4, 12);
                line.quadTo(10, 11.1, 16, 12.1);
                break;
            case PaperIcon::Folder:
                line.moveTo(3, 15.6);
                line.quadTo(2.8, 10.3, 3.1, 5.2);
                line.quadTo(6, 4.8, 8.5, 5.4);
                line.lineTo(10.3, 7.3);
                line.quadTo(13.8, 7, 17, 7.5);
                line.quadTo(17.7, 11.9, 16.7, 15.9);
                line.quadTo(9.8, 16.4, 3, 15.6);
                break;
            }
            ink.drawPath(line);
            ink.end();
            result.addPixmap(image, mode);
        }
    }
    return result;
}

inline QIcon paperIcon(PaperIcon icon, bool dark = false) {
    static const auto icons = [] {
        constexpr auto count = static_cast<int>(PaperIcon::Folder) + 1;
        std::array<std::array<QIcon, count>, 2> variants;
        for (int theme = 0; theme < 2; ++theme) {
            const auto paper = paperPalette(theme == 1);
            for (int index = 0; index < count; ++index) {
                const auto kind = static_cast<PaperIcon>(index);
                const bool onAccent = kind == PaperIcon::Play || kind == PaperIcon::Pause || kind == PaperIcon::Folder;
                variants[theme][index] = drawPaperIcon(kind, onAccent ? paper.onAccent : paper.accent, paper.disabled);
            }
        }
        return variants;
    }();
    return icons[dark][static_cast<int>(icon)];
}

} // namespace bf
