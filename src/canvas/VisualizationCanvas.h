#pragma once

#include "../trace/ITraceCollector.h"
#include <QGraphicsView>
#include <QMap>
#include <QPair>

class NodeItem;
class EdgeItem;

/// 可视化画布 —— 使用 QGraphicsView/QGraphicsScene 渲染
class VisualizationCanvas : public QGraphicsView {
    Q_OBJECT
public:
    explicit VisualizationCanvas(QWidget* parent = nullptr);

    void clearAll();

    // ---- 节点管理 ----
    NodeItem* addNode(NodeId id, const QString& label, const QPointF& pos);
    void removeNode(NodeId id);
    NodeItem* findNode(NodeId id) const;
    bool hasNode(NodeId id) const;

    // ---- 边管理 ----
    EdgeItem* addEdge(NodeId fromId, NodeId toId, const QString& label = {},
                      bool directed = true);
    void removeEdge(NodeId fromId, NodeId toId);
    EdgeItem* findEdge(NodeId fromId, NodeId toId) const;

    // ---- 高亮 ----
    void highlightNode(NodeId id, const QColor& color);
    void unhighlightNode(NodeId id);
    void unhighlightAllNodes();

    void highlightEdge(NodeId fromId, NodeId toId, const QColor& color);
    void unhighlightEdge(NodeId fromId, NodeId toId);

    // ---- 临时标签 ----
    void setNodeLabel(NodeId id, const QString& label);
    void clearNodeLabel(NodeId id);

    // ---- 视图 ----
    void resetView();
    void fitToScreen();

signals:
    void nodeClicked(NodeId id);

protected:
    void wheelEvent(QWheelEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

private:
    QGraphicsScene* m_scene;
    QMap<NodeId, NodeItem*> m_nodes;
    QMap<QPair<NodeId, NodeId>, EdgeItem*> m_edges;

    QPointF m_lastMousePos;
};
