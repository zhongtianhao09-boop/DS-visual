#pragma once

#include "ITraceCollector.h"
#include <QVector>

/// 一个动画事件 (单次原子操作)
struct AnimationEvent {
    enum Type {
        HighlightNode,
        UnhighlightNode,
        UnhighlightAll,
        HighlightEdge,
        UnhighlightEdge,
        SetNodeLabel,
        ClearNodeLabel,
        ShowCodeLine,
        SetStatus,
        AppendLog,
    };

    Type type;
    NodeId nodeId1 = 0;
    NodeId nodeId2 = 0;
    QColor color;
    QString text;
};

/// 一个动画步骤 —— 包含多个同时发生的事件
struct AnimationStep {
    QVector<AnimationEvent> events;
    QString description;   // 步骤描述 (显示在历史面板)
};

/// 追踪记录器 —— ITraceCollector 的实现，记录所有事件
class TraceRecorder : public ITraceCollector {
public:
    // ITraceCollector interface
    void highlightNode(NodeId nodeId, const QColor& color) override;
    void unhighlightNode(NodeId nodeId) override;
    void unhighlightAll() override;
    void highlightEdge(NodeId fromId, NodeId toId, const QColor& color) override;
    void unhighlightEdge(NodeId fromId, NodeId toId) override;
    void setNodeLabel(NodeId nodeId, const QString& label) override;
    void clearNodeLabel(NodeId nodeId) override;
    void highlightCodeLine(int lineNumber) override;
    void setStatus(const QString& text) override;
    void appendLog(const QString& text) override;
    void step() override;

    // Access
    const QVector<AnimationStep>& steps() const { return m_steps; }
    void clear();

private:
    void addEvent(const AnimationEvent& event);
    AnimationStep* currentStep();

    QVector<AnimationStep> m_steps;
};
