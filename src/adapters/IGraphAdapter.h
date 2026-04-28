#pragma once

#include "../trace/ITraceCollector.h"
#include <QVector>
#include <QColor>
#include <QPointF>

class IGraphAdapter {
public:
    struct NodeInfo {
        NodeId id;
        QString label;
        QPointF fixedPos;      // 固定位置 (仅当 hasFixedPos 时为 true)
        bool hasFixedPos = false;
        QColor fillColor;
        bool hasCustomColor = false;
    };

    struct EdgeInfo {
        NodeId fromId;
        NodeId toId;
        QString label;          // 如权重 "5"
        bool directed = true;
    };

    virtual ~IGraphAdapter() = default;

    virtual QVector<NodeInfo> getNodes() const = 0;
    virtual QVector<EdgeInfo> getEdges() const = 0;
};
