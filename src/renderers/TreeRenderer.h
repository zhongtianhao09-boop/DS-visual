#pragma once

#include "IRenderer.h"
#include "../adapters/ITreeAdapter.h"

/// 树形结构的渲染器 —— 递归布局 + 自动居中
class TreeRenderer : public IRenderer {
public:
    explicit TreeRenderer(ITreeAdapter* adapter);

    QString typeName() const override { return "TreeRenderer"; }
    QString category() const override { return "Tree"; }
    void layout(VisualizationCanvas* canvas) override;
    void clear(VisualizationCanvas* canvas) override;

    /// 设置节点水平间距和垂直间距
    void setSpacing(qreal hSpace, qreal vSpace);

private:
    struct LayoutInfo {
        qreal width;     // 子树占用的宽度
        qreal left;      // 子树左边界相对偏移
    };

    LayoutInfo layoutSubtree(VisualizationCanvas* canvas, NodeId nodeId,
                              qreal x, qreal y, qreal hSpacing, qreal vSpacing);

    ITreeAdapter* m_adapter;
    qreal m_hSpacing = 50;
    qreal m_vSpacing = 70;
};
