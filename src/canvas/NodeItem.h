#pragma once

#include "../trace/ITraceCollector.h"
#include <QGraphicsItem>
#include <QPainter>
#include <QGraphicsDropShadowEffect>

/// 画布上的节点图形项 —— 带渐变填充和阴影
class NodeItem : public QGraphicsItem {
public:
    enum { Type = QGraphicsItem::UserType + 1 };
    int type() const override { return Type; }

    NodeItem(NodeId id, const QString& label);

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;

    NodeId nodeId() const { return m_id; }

    // ---- 标签 ----
    QString label() const { return m_label; }
    void setLabel(const QString& label);

    // ---- 高亮 ----
    void setHighlighted(const QColor& color = QColor(255, 200, 0, 180));
    void clearHighlight();
    bool isHighlighted() const { return m_highlighted; }

    // ---- 临时标签 (算法运行时显示，如 "dist=5") ----
    void setTempLabel(const QString& text);
    void clearTempLabel();

    // ---- 尺寸 ----
    static qreal radius() { return s_radius; }
    static void setRadius(qreal r) { s_radius = r; }

private:
    NodeId m_id;
    QString m_label;
    QString m_tempLabel;
    bool m_highlighted = false;
    QColor m_highlightColor;
    QColor m_baseColor;

    static qreal s_radius;
};
