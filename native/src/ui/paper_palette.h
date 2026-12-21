#pragma once

#include <QColor>

namespace bf {

struct PaperPalette {
    QColor canvas;
    QColor card;
    QColor ink;
    QColor muted;
    QColor disabled;
    QColor border;
    QColor accent;
    QColor tinted;
    QColor plotGrid;
    QColor onAccent;
};

inline PaperPalette paperPalette(bool dark) {
    if (dark)
        return {QColor("#241E29"), QColor("#2E2735"), QColor("#F5EDF6"), QColor("#C8BBCB"),
                QColor("#9D8EA2"), QColor("#57485F"), QColor("#DC93ED"), QColor("#42344A"),
                QColor("#69596E"), QColor("#24132A")};
    return {QColor("#EFEAF3"), QColor("#FCFAFD"), QColor("#30263A"), QColor("#61526A"),
            QColor("#817287"), QColor("#D8CEDF"), QColor("#660874"), QColor("#E9E0EF"),
            QColor("#DED4E5"), QColor("#FFFFFF")};
}

} // namespace bf
