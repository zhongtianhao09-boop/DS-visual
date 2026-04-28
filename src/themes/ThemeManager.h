#pragma once

#include <QColor>
#include <QString>

/// 主题配色定义
struct Theme {
    QString name;

    // Canvas
    QColor canvasBackground{248, 249, 250};

    // Nodes
    QColor nodeFill{100, 149, 237};     // cornflower blue
    QColor nodeBorder{50, 100, 200};
    QColor nodeText{Qt::white};
    qreal nodeBorderWidth = 2.0;
    qreal nodeRadius = 22.0;

    // Edges
    QColor edgeColor{100, 100, 100, 180};
    qreal edgeWidth = 1.5;

    // Highlights
    QColor nodeHighlight{255, 200, 0, 180};
    QColor edgeHighlight{255, 80, 80, 200};
    QColor codeHighlight{255, 212, 59};

    // Panels
    QColor panelBackground{Qt::white};
    QColor panelText{33, 37, 41};
    QColor panelBorder{222, 226, 230};

    // ---- 预设 ----
    static Theme light() {
        return Theme{};
    }

    static Theme dark() {
        Theme t;
        t.name = "Dark";
        t.canvasBackground = {30, 30, 30};
        t.nodeFill = {70, 130, 220};
        t.nodeBorder = {50, 100, 200};
        t.nodeText = Qt::white;
        t.edgeColor = {180, 180, 180, 180};
        t.nodeHighlight = {255, 200, 0, 180};
        t.edgeHighlight = {255, 100, 100, 200};
        t.codeHighlight = {200, 160, 0};
        t.panelBackground = {45, 45, 45};
        t.panelText = {220, 220, 220};
        t.panelBorder = {80, 80, 80};
        return t;
    }
};

/// 主题管理器 (全局单例)
class ThemeManager {
public:
    static const Theme& current();
    static void setCurrent(const Theme& theme);

private:
    static Theme s_theme;
};
