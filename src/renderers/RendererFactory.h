#pragma once

#include "IRenderer.h"
#include <memory>

class ITreeAdapter;
class ILinearAdapter;
class IGraphAdapter;

/// 渲染器工厂 —— 根据适配器类型创建对应的渲染器
class RendererFactory {
public:
    static IRenderer* createForTree(ITreeAdapter* adapter);
    static IRenderer* createForLinear(ILinearAdapter* adapter);
    static IRenderer* createForGraph(IGraphAdapter* adapter);

    /// 根据分类名称创建空渲染器 (动态选择时使用)
    static IRenderer* createForCategory(const QString& category);
};
