#include "RendererFactory.h"
#include "TreeRenderer.h"
#include "LinearRenderer.h"
#include "GraphRenderer.h"

IRenderer* RendererFactory::createForTree(ITreeAdapter* adapter) {
    return new TreeRenderer(adapter);
}

IRenderer* RendererFactory::createForLinear(ILinearAdapter* adapter) {
    return new LinearRenderer(adapter);
}

IRenderer* RendererFactory::createForGraph(IGraphAdapter* adapter) {
    return new GraphRenderer(adapter);
}

IRenderer* RendererFactory::createForCategory(const QString& category) {
    // 返回一个无适配器的渲染器（用于初始化占位）
    if (category == "Tree")
        return new TreeRenderer(nullptr);
    if (category == "Linear")
        return new LinearRenderer(nullptr);
    if (category == "Graph")
        return new GraphRenderer(nullptr);
    return nullptr;
}
