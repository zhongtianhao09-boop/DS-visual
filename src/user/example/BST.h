/* ============================================================
 *  BST 示例 —— 展示如何使用 ITraceCollector
 *
 *  这是一个完整的二叉搜索树实现，演示了如何在算法中
 *  调用追踪接口来驱动可视化动画。
 *
 *  你可以把这个文件作为模板来写你自己的数据结构。
 * ============================================================ */

#pragma once

#include "../../DataStructureManager.h"
#include "../../adapters/ITreeAdapter.h"

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

class BST : public IDataStructure, public ITreeAdapter {
public:
    BST();
    ~BST() override;

    // ---- IDataStructure ----
    QString name() const override { return "BST"; }
    QString category() const override { return "Tree"; }
    QStringList operations() const override { return {"Insert", "Delete", "Search"}; }
    void executeOperation(const QString& operation, const QString& value,
                          ITraceCollector& tc) override;
    void reset() override;
    ITreeAdapter* asTreeAdapter() override { return this; }

    // ---- ITreeAdapter ----
    NodeId getRootId() const override;
    NodeInfo getNodeInfo(NodeId id) const override;
    QVector<NodeId> getAllNodeIds() const override;

    // ---- 算法接口 (带追踪) ----
    void insert(int val, ITraceCollector& tc);
    bool search(int val, ITraceCollector& tc);
    void remove(int val, ITraceCollector& tc);

private:
    TreeNode* root;

    TreeNode* insertRec(TreeNode* node, int val, ITraceCollector& tc);
    TreeNode* searchRec(TreeNode* node, int val, ITraceCollector& tc);
    TreeNode* removeRec(TreeNode* node, int val, ITraceCollector& tc);
    TreeNode* minValueNode(TreeNode* node);

    void clearTree(TreeNode* node);

    // 把 TreeNode* 转为 NodeId
    static NodeId nodeId(TreeNode* n) { return ptrToId(n); }
    static NodeInfo makeInfo(TreeNode* n);
    void collectIds(TreeNode* node, QVector<NodeId>& ids) const;
};
