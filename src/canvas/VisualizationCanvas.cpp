#include "VisualizationCanvas.h"
#include "NodeItem.h"
#include "EdgeItem.h"

#include <QWheelEvent>
#include <QMouseEvent>
#include <QScrollBar>
#include <QGraphicsSceneMouseEvent>

VisualizationCanvas::VisualizationCanvas(QWidget* parent)
    : QGraphicsView(parent)
{
    m_scene = new QGraphicsScene(this);
    m_scene->setSceneRect(-2000, -2000, 4000, 4000);
    setScene(m_scene);

    // 渲染质量
    setRenderHint(QPainter::Antialiasing);
    setRenderHint(QPainter::SmoothPixmapTransform);

    // 视图设置
    setDragMode(QGraphicsView::ScrollHandDrag);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setViewportUpdateMode(QGraphicsView::SmartViewportUpdate);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    // 背景
    setBackgroundBrush(QColor(248, 249, 250));

    // 允许接受悬停事件
    setMouseTracking(true);
}

void VisualizationCanvas::clearAll() {
    m_nodes.clear();
    m_edges.clear();
    m_scene->clear();
}

// ========== 节点管理 ==========

NodeItem* VisualizationCanvas::addNode(NodeId id, const QString& label,
                                        const QPointF& pos) {
    // 如果已存在，直接返回
    if (auto* existing = findNode(id))
        return existing;

    auto* item = new NodeItem(id, label);
    item->setPos(pos);
    m_scene->addItem(item);
    m_nodes[id] = item;
    return item;
}

void VisualizationCanvas::removeNode(NodeId id) {
    auto it = m_nodes.find(id);
    if (it == m_nodes.end()) return;

    // 移除关联的边
    QList<QPair<NodeId, NodeId>> edgesToRemove;
    for (auto eit = m_edges.begin(); eit != m_edges.end(); ++eit) {
        if (eit.key().first == id || eit.key().second == id) {
            edgesToRemove.append(eit.key());
        }
    }
    for (const auto& key : edgesToRemove) {
        m_scene->removeItem(m_edges[key]);
        delete m_edges[key];
        m_edges.remove(key);
    }

    m_scene->removeItem(it.value());
    delete it.value();
    m_nodes.erase(it);
}

NodeItem* VisualizationCanvas::findNode(NodeId id) const {
    auto it = m_nodes.find(id);
    return it != m_nodes.end() ? it.value() : nullptr;
}

bool VisualizationCanvas::hasNode(NodeId id) const {
    return m_nodes.contains(id);
}

// ========== 边管理 ==========

EdgeItem* VisualizationCanvas::addEdge(NodeId fromId, NodeId toId,
                                        const QString& label, bool directed) {
    auto key = qMakePair(fromId, toId);
    if (m_edges.contains(key))
        return m_edges[key];

    auto* from = findNode(fromId);
    auto* to = findNode(toId);
    if (!from || !to) return nullptr;

    auto* item = new EdgeItem(from, to, label, directed);
    m_scene->addItem(item);
    m_edges[key] = item;
    return item;
}

void VisualizationCanvas::removeEdge(NodeId fromId, NodeId toId) {
    auto key = qMakePair(fromId, toId);
    auto it = m_edges.find(key);
    if (it == m_edges.end()) return;

    m_scene->removeItem(it.value());
    delete it.value();
    m_edges.erase(it);
}

EdgeItem* VisualizationCanvas::findEdge(NodeId fromId, NodeId toId) const {
    auto it = m_edges.find(qMakePair(fromId, toId));
    return it != m_edges.end() ? it.value() : nullptr;
}

// ========== 高亮 ==========

void VisualizationCanvas::highlightNode(NodeId id, const QColor& color) {
    if (auto* node = findNode(id))
        node->setHighlighted(color);
}

void VisualizationCanvas::unhighlightNode(NodeId id) {
    if (auto* node = findNode(id))
        node->clearHighlight();
}

void VisualizationCanvas::unhighlightAllNodes() {
    for (auto* node : m_nodes)
        node->clearHighlight();
    for (auto* edge : m_edges)
        edge->clearHighlight();
}

void VisualizationCanvas::highlightEdge(NodeId fromId, NodeId toId,
                                         const QColor& color) {
    if (auto* edge = findEdge(fromId, toId))
        edge->setHighlighted(color);
}

void VisualizationCanvas::unhighlightEdge(NodeId fromId, NodeId toId) {
    if (auto* edge = findEdge(fromId, toId))
        edge->clearHighlight();
}

// ========== 临时标签 ==========

void VisualizationCanvas::setNodeLabel(NodeId id, const QString& label) {
    if (auto* node = findNode(id))
        node->setTempLabel(label);
}

void VisualizationCanvas::clearNodeLabel(NodeId id) {
    if (auto* node = findNode(id))
        node->clearTempLabel();
}

// ========== 视图控制 ==========

void VisualizationCanvas::resetView() {
    resetTransform();
}

void VisualizationCanvas::fitToScreen() {
    resetView();
    QRectF bounds;
    for (auto* item : m_scene->items()) {
        if (auto* node = dynamic_cast<NodeItem*>(item)) {
            bounds = bounds.united(
                QRectF(node->pos() - QPointF(50, 50),
                       node->pos() + QPointF(50, 50)));
        }
    }
    if (bounds.isValid())
        fitInView(bounds, Qt::KeepAspectRatio);
}

// ========== 事件 ==========

void VisualizationCanvas::wheelEvent(QWheelEvent* event) {
    qreal scaleFactor = 1.15;
    if (event->angleDelta().y() > 0) {
        scale(scaleFactor, scaleFactor);
    } else {
        scale(1.0 / scaleFactor, 1.0 / scaleFactor);
    }
}

void VisualizationCanvas::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::MiddleButton) {
        resetView();
        return;
    }

    // 检测是否点击了节点
    QGraphicsItem* item = itemAt(event->pos());
    if (auto* node = dynamic_cast<NodeItem*>(item)) {
        emit nodeClicked(node->nodeId());
    }

    QGraphicsView::mousePressEvent(event);
}
