#include "DataStructureManager.h"
#include "adapters/ITreeAdapter.h"
#include "adapters/ILinearAdapter.h"
#include "adapters/IGraphAdapter.h"
#include "renderers/RendererFactory.h"

DataStructureManager::DataStructureManager(QObject* parent)
    : QObject(parent)
{
}

void DataStructureManager::registerDS(std::shared_ptr<IDataStructure> ds) {
    if (ds)
        m_dsMap[ds->name()] = ds;
}

bool DataStructureManager::select(const QString& name) {
    auto it = m_dsMap.find(name);
    if (it == m_dsMap.end())
        return false;

    m_current = it->get();
    emit currentChanged(name);
    return true;
}

ITreeAdapter* DataStructureManager::currentTreeAdapter() const {
    return m_current ? m_current->asTreeAdapter() : nullptr;
}

ILinearAdapter* DataStructureManager::currentLinearAdapter() const {
    return m_current ? m_current->asLinearAdapter() : nullptr;
}

IGraphAdapter* DataStructureManager::currentGraphAdapter() const {
    return m_current ? m_current->asGraphAdapter() : nullptr;
}

QStringList DataStructureManager::availableNames() const {
    return m_dsMap.keys();
}

IRenderer* DataStructureManager::createRenderer() const {
    if (!m_current) return nullptr;

    const QString& cat = m_current->category();
    if (cat == "Tree") {
        return RendererFactory::createForTree(currentTreeAdapter());
    } else if (cat == "Linear") {
        return RendererFactory::createForLinear(currentLinearAdapter());
    } else if (cat == "Graph") {
        return RendererFactory::createForGraph(currentGraphAdapter());
    }
    return nullptr;
}
