#include "EdgeItem.h"
#include "NodeItem.h"
#include <QtMath>

EdgeItem::EdgeItem(NodeItem* from, NodeItem* to, const QString& label,
                   bool directed)
    : m_from(from)
    , m_to(to)
    , m_label(label)
    , m_directed(directed)
{
    setZValue(-1); // 边在节点下方
    updatePosition();
}

NodeId EdgeItem::fromId() const {
    return m_from ? m_from->nodeId() : 0;
}

NodeId EdgeItem::toId() const {
    return m_to ? m_to->nodeId() : 0;
}

void EdgeItem::updatePosition() {
    if (!m_from || !m_to) return;
    prepareGeometryChange();

    QPointF p1 = m_from->pos();
    QPointF p2 = m_to->pos();
    qreal extra = 20;
    m_boundingRect = QRectF(p1, p2).normalized().adjusted(-extra, -extra, extra, extra);
}

QRectF EdgeItem::boundingRect() const {
    return m_boundingRect;
}

void EdgeItem::paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) {
    if (!m_from || !m_to) return;

    painter->setRenderHint(QPainter::Antialiasing);

    QPointF from = m_from->pos();
    QPointF to = m_to->pos();
    QLineF line(from, to);

    // 计算到节点圆边界的截断点
    qreal r = NodeItem::radius();
    qreal angle = std::atan2(line.dy(), line.dx());
    QPointF fromEdge(from.x() + r * std::cos(angle),
                     from.y() + r * std::sin(angle));
    QPointF toEdge(to.x() - r * std::cos(angle),
                   to.y() - r * std::sin(angle));

    // 设置颜色和宽度
    QColor color = m_highlighted ? m_highlightColor : QColor(100, 100, 100, 180);
    qreal width = m_highlighted ? 3.0 : 1.5;
    QPen pen(color, width);
    painter->setPen(pen);

    // 绘制线段
    painter->drawLine(fromEdge, toEdge);

    // 如果有向，绘制箭头
    if (m_directed) {
        qreal arrowSize = 10.0;
        QPointF arrowP1 = toEdge - QPointF(
            arrowSize * std::cos(angle - M_PI / 6),
            arrowSize * std::sin(angle - M_PI / 6));
        QPointF arrowP2 = toEdge - QPointF(
            arrowSize * std::cos(angle + M_PI / 6),
            arrowSize * std::sin(angle + M_PI / 6));

        QPolygonF arrowHead;
        arrowHead << toEdge << arrowP1 << arrowP2;
        painter->setBrush(color);
        painter->drawPolygon(arrowHead);
    }

    // 绘制标签 (边的中点附近)
    if (!m_label.isEmpty()) {
        QPointF mid = (from + to) / 2;
        QPointF offset(-10 * std::sin(angle), 10 * std::cos(angle));
        mid += offset;

        painter->setPen(QColor(60, 60, 60));
        QFont font = painter->font();
        font.setPointSize(8);
        painter->setFont(font);
        painter->drawText(mid.x() - 10, mid.y() - 8, 20, 16,
                          Qt::AlignCenter, m_label);
    }
}

void EdgeItem::setHighlighted(const QColor& color) {
    m_highlighted = true;
    m_highlightColor = color;
    update();
}

void EdgeItem::clearHighlight() {
    m_highlighted = false;
    update();
}
