#pragma once

#include "../trace/ITraceCollector.h"
#include <QString>

class VisualizationCanvas;

/// 渲染器接口 —— 每种数据结构类型对应一个渲染器
class IRenderer {
public:
    virtual ~IRenderer() = default;

    /// 渲染器类型名称
    virtual QString typeName() const = 0;

    /// 在画布上布局并绘制当前数据结构状态
    virtual void layout(VisualizationCanvas* canvas) = 0;

    /// 清空画布
    virtual void clear(VisualizationCanvas* canvas) = 0;

    /// 所属分类: "Tree", "Linear", "Graph"
    virtual QString category() const = 0;
};
