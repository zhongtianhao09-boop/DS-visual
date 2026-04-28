#pragma once

#include "../trace/ITraceCollector.h"
#include <QVector>

class ILinearAdapter {
public:
    struct ElementInfo {
        NodeId id;
        QString label;
        int index;
    };

    virtual ~ILinearAdapter() = default;

    virtual int size() const = 0;
    virtual ElementInfo getElement(int index) const = 0;
    virtual QVector<ElementInfo> getAllElements() const = 0;
};
