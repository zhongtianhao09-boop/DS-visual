#include "NodeItem.h"
#include <QFontMetrics>
#include <QLinearGradient>
#include <QGraphicsScene>
#include <QGraphicsDropShadowEffect>
#include <QCursor>

qreal NodeItem::s_radius = 22.0;

NodeItem::NodeItem(NodeId id, const QString& label)
    : m_id(id)
    , m_label(label)
    , m_baseColor(100, 149, 237) // cornflower blue
{
    // 启用悬停和选中
    setAcceptHoverEvents(true);
    setCursor(QCursor(Qt::PointingHandCursor));

    // 阴影效果
    auto* shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(12);
    shadow->setOffset(2, 2);
    shadow->setColor(QColor(0, 0, 0, 80));
    setGraphicsEffect(shadow);
}

QRectF NodeItem::boundingRect() const {
    qreal r = s_radius;
    qreal extra = 4; // 留给阴影和描边的空间
    return QRectF(-r - extra, -r - extra, 2 * r + 2 * extra, 2 * r + 2 * extra);
}

void NodeItem::paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) {
    painter->setRenderHint(QPainter::Antialiasing);

    qreal r = s_radius;
    QRectF circleRect(-r, -r, 2 * r, 2 * r);

    // 渐变填充
    QColor fillColor = m_highlighted ? m_highlightColor : m_baseColor;
    QLinearGradient gradient(-r, -r, r, r);
    gradient.setColorAt(0, fillColor.lighter(130));
    gradient.setColorAt(1, fillColor);
    painter->setBrush(gradient);

    // 描边
    QPen pen;
    if (m_highlighted) {
        pen.setColor(m_highlightColor.darker(150));
        pen.setWidth(3);
    } else {
        pen.setColor(fillColor.darker(150));
        pen.setWidth(2);
    }
    painter->setPen(pen);

    // 绘制圆形
    painter->drawEllipse(circleRect);

    // 绘制主标签
    painter->setPen(Qt::white);
    QFont font = painter->font();
    font.setBold(true);
    font.setPointSize(10);
    painter->setFont(font);
    painter->drawText(circleRect, Qt::AlignCenter, m_label);

    // 绘制临时标签 (在圆下方)
    if (!m_tempLabel.isEmpty()) {
        painter->setPen(QColor(50, 50, 50));
        QFont tmpFont = painter->font();
        tmpFont.setBold(false);
        tmpFont.setPointSize(8);
        painter->setFont(tmpFont);
        QRectF tmpRect(-r, r + 2, 2 * r, 16);
        painter->drawText(tmpRect, Qt::AlignCenter, m_tempLabel);
    }
}

void NodeItem::setLabel(const QString& label) {
    m_label = label;
    update();
}

void NodeItem::setHighlighted(const QColor& color) {
    m_highlighted = true;
    m_highlightColor = color;
    update();
}

void NodeItem::clearHighlight() {
    m_highlighted = false;
    update();
}

void NodeItem::setTempLabel(const QString& text) {
    m_tempLabel = text;
    update();
}

void NodeItem::clearTempLabel() {
    m_tempLabel.clear();
    update();
}
