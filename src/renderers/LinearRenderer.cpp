#include "LinearRenderer.h"
#include "../canvas/VisualizationCanvas.h"
#include "../canvas/NodeItem.h"
#include "../canvas/EdgeItem.h"

LinearRenderer::LinearRenderer(ILinearAdapter* adapter)
    : m_adapter(adapter)
{
}

void LinearRenderer::clear(VisualizationCanvas* canvas) {
    canvas->clearAll();
}

void LinearRenderer::layout(VisualizationCanvas* canvas) {
    if (!m_adapter) return;
    canvas->clearAll();

    int n = m_adapter->size();
    if (n == 0) return;

    qreal nodeDiameter = NodeItem::radius() * 2;
    qreal spacing = 10;
    qreal startX = -(n - 1) * (nodeDiameter + spacing) / 2.0;
    qreal y = 0;

    NodeId prevId = 0;

    for (int i = 0; i < n; ++i) {
        auto elem = m_adapter->getElement(i);
        QPointF pos(startX + i * (nodeDiameter + spacing), y);

        canvas->addNode(elem.id, elem.label, pos);

        // 添加连接线
        if (i > 0) {
            canvas->addEdge(prevId, elem.id, {}, true);
        }
        prevId = elem.id;
    }

    canvas->fitToScreen();
}
