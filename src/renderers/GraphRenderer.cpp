#include "GraphRenderer.h"
#include "../canvas/VisualizationCanvas.h"
#include "../canvas/NodeItem.h"
#include "../canvas/EdgeItem.h"
#include <QtMath>
#include <QMap>
#include <QRandomGenerator>

GraphRenderer::GraphRenderer(IGraphAdapter* adapter)
    : m_adapter(adapter)
{
}

void GraphRenderer::clear(VisualizationCanvas* canvas) {
    canvas->clearAll();
}

void GraphRenderer::layout(VisualizationCanvas* canvas) {
    if (!m_adapter) return;
    canvas->clearAll();

    auto nodes = m_adapter->getNodes();
    auto edges = m_adapter->getEdges();

    if (nodes.isEmpty()) return;

    // ---- Step 1: 确定节点位置 ----
    // 如果有固定位置就用固定位置，否则用简单的圆环布局
    bool allFixed = true;
    for (const auto& n : nodes) {
        if (!n.hasFixedPos) { allFixed = false; break; }
    }

    if (!allFixed) {
        // 圆环布局
        int n = nodes.size();
        qreal radius = qMax(120.0, n * 25.0);
        for (int i = 0; i < n; ++i) {
            qreal angle = 2.0 * M_PI * i / n - M_PI / 2.0;
            qreal x = radius * std::cos(angle);
            qreal y = radius * std::sin(angle);
            const_cast<IGraphAdapter::NodeInfo&>(nodes[i]).fixedPos = QPointF(x, y);
        }
    }

    // ---- Step 2: 创建节点 ----
    for (const auto& n : nodes) {
        canvas->addNode(n.id, n.label, n.fixedPos);
    }

    // ---- Step 3: 添加边 ----
    for (const auto& e : edges) {
        canvas->addEdge(e.fromId, e.toId, e.label, e.directed);
    }

    canvas->fitToScreen();
}
