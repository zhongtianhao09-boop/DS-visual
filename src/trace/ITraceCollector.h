/* ============================================================
 *  数据可视化程序 - 核心追踪接口
 *
 *  你在写算法时，通过 ITraceCollector 来控制动画。
 *  每个 step() 调用标记一个动画步的结束。
 *
 *  使用示例 (在你的 BST::insert 中):
 *
 *   void BST::insert(int val, ITraceCollector& tc) {
 *       tc.highlightCodeLine(1);
 *       tc.setStatus("插入 " + QString::number(val));
 *       tc.step();
 *
 *       if (!root) {
 *           root = new TreeNode(val);
 *           tc.highlightCodeLine(2);
 *           tc.step();
 *           return;
 *       }
 *       // ...
 *   }
 * ============================================================ */

#pragma once

#include <QString>
#include <QColor>

/// 节点标识符 —— 用 ptrToId(指针) 转换你的节点指针
using NodeId = qint64;

/// 将任意指针转换为 NodeId
template<typename T>
inline NodeId ptrToId(T* ptr) {
    return static_cast<NodeId>(reinterpret_cast<quintptr>(ptr));
}

/// 追踪收集器接口 —— 你在算法中调用这些方法来驱动可视化
class ITraceCollector {
public:
    virtual ~ITraceCollector() = default;

    // ========== 节点高亮 ==========

    /// 高亮某个节点
    virtual void highlightNode(NodeId nodeId,
                               const QColor& color = QColor(255, 200, 0, 180)) = 0;

    /// 移除某个节点的高亮
    virtual void unhighlightNode(NodeId nodeId) = 0;

    /// 移除所有高亮
    virtual void unhighlightAll() = 0;

    // ========== 边高亮 ==========

    /// 高亮某条边
    virtual void highlightEdge(NodeId fromId, NodeId toId,
                               const QColor& color = QColor(255, 80, 80, 200)) = 0;

    /// 移除某条边的高亮
    virtual void unhighlightEdge(NodeId fromId, NodeId toId) = 0;

    // ========== 节点临时标签 ==========

    /// 设置临时标签 (例如 Dijkstra 中的 "dist=5")
    virtual void setNodeLabel(NodeId nodeId, const QString& label) = 0;

    /// 清除临时标签
    virtual void clearNodeLabel(NodeId nodeId) = 0;

    // ========== 代码高亮与状态 ==========

    /// 高亮伪代码的某一行 (从 1 开始)
    virtual void highlightCodeLine(int lineNumber) = 0;

    /// 设置状态栏文本
    virtual void setStatus(const QString& text) = 0;

    /// 追加日志信息
    virtual void appendLog(const QString& text) = 0;

    // ========== 步骤控制 ==========

    /// 标记一个动画步骤的结束。
    /// 播放器会在这里暂停，让用户看到当前状态。
    virtual void step() = 0;
};
