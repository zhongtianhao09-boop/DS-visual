#include "BST.h"

BST::BST() : root(nullptr) {}
BST::~BST() { clearTree(root); }

void BST::clearTree(TreeNode* node) {
    if (!node) return;
    clearTree(node->left);
    clearTree(node->right);
    delete node;
}

// ============================================================
//  重置
// ============================================================

void BST::reset() {
    clearTree(root);
    root = nullptr;
}

// ============================================================
//  操作分发
// ============================================================

void BST::executeOperation(const QString& operation, const QString& value,
                            ITraceCollector& tc) {
    bool ok;
    int val = value.toInt(&ok);
    if (!ok) {
        tc.appendLog("输入无效: " + value + "，请输入整数");
        return;
    }

    if (operation == "Insert") {
        insert(val, tc);
    } else if (operation == "Search") {
        search(val, tc);
    } else if (operation == "Delete") {
        remove(val, tc);
    }
}

// ============================================================
//  插入 (带追踪)
// ============================================================

void BST::insert(int val, ITraceCollector& tc) {
    tc.highlightCodeLine(1);
    tc.setStatus("开始插入: " + QString::number(val));
    tc.step();

    root = insertRec(root, val, tc);
}

TreeNode* BST::insertRec(TreeNode* node, int val, ITraceCollector& tc) {
    if (!node) {
        tc.highlightCodeLine(2);
        tc.setStatus("创建新节点: " + QString::number(val));
        tc.step();
        return new TreeNode(val);
    }

    // 高亮当前节点
    tc.highlightNode(nodeId(node), QColor(255, 200, 0, 180));
    tc.highlightCodeLine(3);
    tc.setStatus("比较 " + QString::number(val) + " 和当前节点 " + QString::number(node->val));
    tc.step();

    if (val < node->val) {
        tc.highlightCodeLine(4);
        tc.setStatus("向左走");
        tc.step();
        tc.unhighlightNode(nodeId(node));
        node->left = insertRec(node->left, val, tc);
    } else if (val > node->val) {
        tc.highlightCodeLine(5);
        tc.setStatus("向右走");
        tc.step();
        tc.unhighlightNode(nodeId(node));
        node->right = insertRec(node->right, val, tc);
    } else {
        tc.setStatus("值已存在: " + QString::number(val));
        tc.appendLog("重复值，跳过插入");
        tc.unhighlightNode(nodeId(node));
        tc.step();
    }

    return node;
}

// ============================================================
//  查找 (带追踪)
// ============================================================

bool BST::search(int val, ITraceCollector& tc) {
    tc.highlightCodeLine(6);
    tc.setStatus("开始查找: " + QString::number(val));
    tc.step();

    TreeNode* result = searchRec(root, val, tc);
    if (result) {
        tc.highlightNode(nodeId(result), QColor(0, 200, 100, 200));
        tc.setStatus("找到节点: " + QString::number(val));
        tc.appendLog("查找成功");
    } else {
        tc.setStatus("未找到: " + QString::number(val));
        tc.appendLog("查找失败");
    }
    tc.step();

    // 清除高亮
    tc.unhighlightAll();
    return result != nullptr;
}

TreeNode* BST::searchRec(TreeNode* node, int val, ITraceCollector& tc) {
    if (!node) return nullptr;

    tc.highlightNode(nodeId(node), QColor(255, 200, 0, 180));
    tc.highlightCodeLine(7);
    tc.setStatus("比较 " + QString::number(val) + " 和 " + QString::number(node->val));
    tc.step();

    if (val == node->val) {
        return node;
    }

    tc.unhighlightNode(nodeId(node));

    if (val < node->val) {
        tc.setStatus("向左走");
        tc.step();
        return searchRec(node->left, val, tc);
    } else {
        tc.setStatus("向右走");
        tc.step();
        return searchRec(node->right, val, tc);
    }
}

// ============================================================
//  删除 (带追踪)
// ============================================================

void BST::remove(int val, ITraceCollector& tc) {
    tc.highlightCodeLine(8);
    tc.setStatus("开始删除: " + QString::number(val));
    tc.step();

    root = removeRec(root, val, tc);
}

TreeNode* BST::removeRec(TreeNode* node, int val, ITraceCollector& tc) {
    if (!node) {
        tc.setStatus("未找到要删除的值: " + QString::number(val));
        tc.appendLog("删除失败：值不存在");
        tc.step();
        return nullptr;
    }

    tc.highlightNode(nodeId(node), QColor(255, 100, 100, 200));
    tc.highlightCodeLine(9);
    tc.setStatus("比较 " + QString::number(val) + " 和 " + QString::number(node->val));
    tc.step();

    if (val < node->val) {
        tc.unhighlightNode(nodeId(node));
        tc.setStatus("向左走");
        tc.step();
        node->left = removeRec(node->left, val, tc);
    } else if (val > node->val) {
        tc.unhighlightNode(nodeId(node));
        tc.setStatus("向右走");
        tc.step();
        node->right = removeRec(node->right, val, tc);
    } else {
        // 找到要删除的节点
        tc.highlightCodeLine(10);
        tc.setStatus("找到要删除的节点: " + QString::number(node->val));
        tc.step();

        if (!node->left && !node->right) {
            // 叶子节点
            tc.setStatus("删除叶子节点");
            tc.appendLog("删除无子节点");
            tc.step();
            delete node;
            return nullptr;
        }

        if (!node->left) {
            // 只有右子节点
            tc.setStatus("用右子节点替换");
            tc.appendLog("删除仅有右子节点的节点");
            tc.step();
            TreeNode* temp = node->right;
            delete node;
            return temp;
        }

        if (!node->right) {
            // 只有左子节点
            tc.setStatus("用左子节点替换");
            tc.appendLog("删除仅有左子节点的节点");
            tc.step();
            TreeNode* temp = node->left;
            delete node;
            return temp;
        }

        // 有两个子节点: 用右子树的最小值替换
        tc.highlightCodeLine(11);
        tc.setStatus("找到右子树的最小值");
        tc.step();
        TreeNode* successor = minValueNode(node->right);
        node->val = successor->val;
        tc.setStatus("替换为: " + QString::number(successor->val));
        tc.step();
        node->right = removeRec(node->right, successor->val, tc);
    }

    return node;
}

TreeNode* BST::minValueNode(TreeNode* node) {
    TreeNode* current = node;
    while (current && current->left)
        current = current->left;
    return current;
}

// ============================================================
//  ITreeAdapter 实现
// ============================================================

NodeId BST::getRootId() const {
    return nodeId(root);
}

ITreeAdapter::NodeInfo BST::getNodeInfo(NodeId id) const {
    // 需要把 ID 转回指针 —— 这里简单遍历查找
    // 在实际应用中，可以用 std::map 缓存映射关系
    // 但由于指针就是 ID，我们直接搜索
    TreeNode* target = reinterpret_cast<TreeNode*>(static_cast<quintptr>(id));

    // 验证目标是否在树中 (遍历检查)
    // 简化: 构建 NodeInfo
    if (target) {
        return makeInfo(target);
    }
    return {};
}

ITreeAdapter::NodeInfo BST::makeInfo(TreeNode* n) {
    NodeInfo info;
    info.id = nodeId(n);
    info.label = QString::number(n->val);
    info.leftChildId = n->left ? nodeId(n->left) : 0;
    info.rightChildId = n->right ? nodeId(n->right) : 0;
    return info;
}

QVector<NodeId> BST::getAllNodeIds() const {
    QVector<NodeId> ids;
    collectIds(root, ids);
    return ids;
}

void BST::collectIds(TreeNode* node, QVector<NodeId>& ids) const {
    if (!node) return;
    ids.append(nodeId(node));
    collectIds(node->left, ids);
    collectIds(node->right, ids);
}
