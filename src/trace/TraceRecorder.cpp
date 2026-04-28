#include "TraceRecorder.h"

void TraceRecorder::addEvent(const AnimationEvent& event) {
    auto* step = currentStep();
    if (step)
        step->events.append(event);
}

AnimationStep* TraceRecorder::currentStep() {
    if (m_steps.isEmpty()) {
        m_steps.append(AnimationStep{});
        m_steps.last().description = "开始";
    }
    return &m_steps.last();
}

void TraceRecorder::clear() {
    m_steps.clear();
}

// ========== ITraceCollector implementation ==========

void TraceRecorder::highlightNode(NodeId nodeId, const QColor& color) {
    addEvent({AnimationEvent::HighlightNode, nodeId, 0, color, {}});
}

void TraceRecorder::unhighlightNode(NodeId nodeId) {
    addEvent({AnimationEvent::UnhighlightNode, nodeId, 0, {}, {}});
}

void TraceRecorder::unhighlightAll() {
    addEvent({AnimationEvent::UnhighlightAll, 0, 0, {}, {}});
}

void TraceRecorder::highlightEdge(NodeId fromId, NodeId toId, const QColor& color) {
    addEvent({AnimationEvent::HighlightEdge, fromId, toId, color, {}});
}

void TraceRecorder::unhighlightEdge(NodeId fromId, NodeId toId) {
    addEvent({AnimationEvent::UnhighlightEdge, fromId, toId, {}, {}});
}

void TraceRecorder::setNodeLabel(NodeId nodeId, const QString& label) {
    addEvent({AnimationEvent::SetNodeLabel, nodeId, 0, {}, label});
}

void TraceRecorder::clearNodeLabel(NodeId nodeId) {
    addEvent({AnimationEvent::ClearNodeLabel, nodeId, 0, {}, {}});
}

void TraceRecorder::highlightCodeLine(int lineNumber) {
    addEvent({AnimationEvent::ShowCodeLine, 0, 0, {}, QString::number(lineNumber)});
}

void TraceRecorder::setStatus(const QString& text) {
    addEvent({AnimationEvent::SetStatus, 0, 0, {}, text});
}

void TraceRecorder::appendLog(const QString& text) {
    addEvent({AnimationEvent::AppendLog, 0, 0, {}, text});
}

void TraceRecorder::step() {
    // 如果当前步骤没有事件，不在描述中做特殊标记
    if (!m_steps.isEmpty()) {
        auto& last = m_steps.last();
        if (last.events.size() == 1) {
            // 尝试从事件生成描述
            const auto& e = last.events.first();
            switch (e.type) {
            case AnimationEvent::SetStatus:
                last.description = e.text;
                break;
            case AnimationEvent::ShowCodeLine:
                last.description = QString("执行第 %1 行").arg(e.text);
                break;
            default:
                break;
            }
        }
    }
    // 创建新的步骤
    m_steps.append(AnimationStep{});
}
