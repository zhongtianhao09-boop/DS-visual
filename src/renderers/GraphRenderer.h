#pragma once

#include "IRenderer.h"
#include "../adapters/IGraphAdapter.h"

/// 图的渲染器 —— 力导向布局
class GraphRenderer : public IRenderer {
public:
    explicit GraphRenderer(IGraphAdapter* adapter);

    QString typeName() const override { return "GraphRenderer"; }
    QString category() const override { return "Graph"; }
    void layout(VisualizationCanvas* canvas) override;
    void clear(VisualizationCanvas* canvas) override;

private:
    IGraphAdapter* m_adapter;
};
