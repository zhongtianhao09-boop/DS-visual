#pragma once

#include "IRenderer.h"
#include "../adapters/ILinearAdapter.h"

/// 线性结构的渲染器 —— 水平排列元素
class LinearRenderer : public IRenderer {
public:
    explicit LinearRenderer(ILinearAdapter* adapter);

    QString typeName() const override { return "LinearRenderer"; }
    QString category() const override { return "Linear"; }
    void layout(VisualizationCanvas* canvas) override;
    void clear(VisualizationCanvas* canvas) override;

private:
    ILinearAdapter* m_adapter;
};
