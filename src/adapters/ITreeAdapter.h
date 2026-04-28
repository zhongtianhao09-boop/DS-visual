/* ============================================================
 *  树形数据结构适配器接口
 *
 *  你的树形数据结构需要实现这个接口，以便渲染器
 *  能够遍历并绘制它。
 *
 *  使用示例 (在你的 BST 类中):
 *
 *   class BST : public ITreeAdapter {
 *       // ... 你的算法实现
 *
 *       // ITreeAdapter:
 *       NodeId getRootId() const override;
 *       NodeInfo getNodeInfo(NodeId id) const override;
 *       QVector<NodeId> getAllNodeIds() const override;
 *   };
 * ============================================================ */

#pragma once

#include "../trace/ITraceCollector.h"
#include <QVector>

class ITreeAdapter {
public:
    struct NodeInfo {
        NodeId id;
        QString label;           // 显示文本 (如 "5")
        NodeId leftChildId = 0;  // 左孩子 ID, 0 表示无
        NodeId rightChildId = 0; // 右孩子 ID, 0 表示无
        QColor fillColor;        // 节点填充色 (默认自动)
        bool hasCustomColor = false;
    };

    virtual ~ITreeAdapter() = default;

    /// 返回根节点 ID
    virtual NodeId getRootId() const = 0;

    /// 返回指定节点的信息
    virtual NodeInfo getNodeInfo(NodeId id) const = 0;

    /// 返回所有节点 ID 列表
    virtual QVector<NodeId> getAllNodeIds() const = 0;
};
