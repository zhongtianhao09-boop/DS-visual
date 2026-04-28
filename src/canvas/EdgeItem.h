#pragma once

#include "../trace/ITraceCollector.h"
#include <QGraphicsItem>
#include <QPainter>

class NodeItem;

/// 画布上的边图形项 —— 支持有向箭头和高亮
class EdgeItem : public QGraphicsItem {
public:
    enum { Type = QGraphicsItem::UserType + 2 };
    int type() const override { return Type; }

    EdgeItem(NodeItem* from, NodeItem* to, const QString& label = {},
             bool directed = true);

    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;

    NodeId fromId() const;
    NodeId toId() const;

    void setHighlighted(const QColor& color = QColor(255, 80, 80, 200));
    void clearHighlight();
    bool isHighlighted() const { return m_highlighted; }

    void setLabel(const QString& label) { m_label = label; update(); }

    /// 更新起点终点 (节点移动后调用)
    void updatePosition();

private:
    NodeItem* m_from;
    NodeItem* m_to;
    QString m_label;
    bool m_highlighted = false;
    QColor m_highlightColor;
    bool m_directed = true;

    mutable QRectF m_boundingRect; // 缓存的边界矩形
};
