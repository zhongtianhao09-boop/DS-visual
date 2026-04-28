#include "TreeRenderer.h"
#include "../canvas/VisualizationCanvas.h"
#include "../canvas/NodeItem.h"
#include "../canvas/EdgeItem.h"
#include <functional>
#include <QMap>

TreeRenderer::TreeRenderer(ITreeAdapter* adapter)
    : m_adapter(adapter)
{
}

void TreeRenderer::setSpacing(qreal hSpace, qreal vSpace) {
    m_hSpacing = hSpace;
    m_vSpacing = vSpace;
}

void TreeRenderer::clear(VisualizationCanvas* canvas) {
    canvas->clearAll();
}

/// 简单而可靠的递归树布局算法:
///   1. 中序遍历分配 X 坐标 (每个节点一个单位)
///   2. 深度决定 Y 坐标
///   3. 居中父节点于子节点之上
void TreeRenderer::layout(VisualizationCanvas* canvas) {
    if (!m_adapter) return;
    canvas->clearAll();

    NodeId rootId = m_adapter->getRootId();
    if (rootId == 0) return;

    // Step 1: 计算所有节点的深度和序号
    QMap<NodeId, int> order;   // 中序遍历序号 (用于 X)
    QMap<NodeId, int> depth;   // 深度 (用于 Y)
    int counter = 0;

    // 中序遍历
    std::function<void(NodeId, int)> inorder = [&](NodeId id, int d) {
        if (id == 0) return;
        auto info = m_adapter->getNodeInfo(id);
        inorder(info.leftChildId, d + 1);
        order[id] = counter++;
        depth[id] = d;
        inorder(info.rightChildId, d + 1);
    };
    inorder(rootId, 0);

    // Step 2: 创建所有节点
    qreal nodeDiameter = NodeItem::radius() * 2;
    for (auto id : order.keys()) {
        qreal x = order[id] * (nodeDiameter + m_hSpacing);
        qreal y = depth[id] * (nodeDiameter + m_vSpacing);
        auto info = m_adapter->getNodeInfo(id);
        canvas->addNode(id, info.label, QPointF(x, y));
    }

    // Step 3: 居中父节点（将每个父节点移动到子节点中间）
    // 使用后序遍历: 先处理子节点再处理父节点
    std::function<void(NodeId)> centerParent = [&](NodeId id) {
        if (id == 0) return;
        auto info = m_adapter->getNodeInfo(id);
        centerParent(info.leftChildId);
        centerParent(info.rightChildId);

        auto* node = canvas->findNode(id);
        if (!node) return;

        auto* leftChild = canvas->findNode(info.leftChildId);
        auto* rightChild = canvas->findNode(info.rightChildId);

        if (leftChild && rightChild) {
            qreal midX = (leftChild->pos().x() + rightChild->pos().x()) / 2.0;
            node->setPos(QPointF(midX, node->pos().y()));
        } else if (leftChild) {
            qreal midX = leftChild->pos().x() + (nodeDiameter + m_hSpacing) / 2.0;
            node->setPos(QPointF(midX, node->pos().y()));
        } else if (rightChild) {
            qreal midX = rightChild->pos().x() - (nodeDiameter + m_hSpacing) / 2.0;
            node->setPos(QPointF(midX, node->pos().y()));
        }
    };
    centerParent(rootId);

    // Step 4: 整体居中（找到最左和最右的节点）
    qreal minX = 1e9, maxX = -1e9;
    for (auto id : order.keys()) {
        auto* node = canvas->findNode(id);
        if (node) {
            minX = qMin(minX, node->pos().x());
            maxX = qMax(maxX, node->pos().x());
        }
    }
    // 偏移使整体居中于原点
    qreal offsetX = -(minX + maxX) / 2.0;
    for (auto id : order.keys()) {
        auto* node = canvas->findNode(id);
        if (node) {
            node->setPos(node->pos() + QPointF(offsetX, 0));
        }
    }

    // Step 5: 添加边
    std::function<void(NodeId)> addEdges = [&](NodeId id) {
        if (id == 0) return;
        auto info = m_adapter->getNodeInfo(id);
        if (info.leftChildId != 0) {
            canvas->addEdge(id, info.leftChildId, {}, false);
            addEdges(info.leftChildId);
        }
        if (info.rightChildId != 0) {
            canvas->addEdge(id, info.rightChildId, {}, false);
            addEdges(info.rightChildId);
        }
    };
    addEdges(rootId);

    canvas->fitToScreen();
}
