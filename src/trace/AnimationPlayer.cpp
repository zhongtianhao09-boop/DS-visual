#include "AnimationPlayer.h"
#include "../canvas/VisualizationCanvas.h"
#include "../panels/CodeHighlightPanel.h"
#include "../panels/InfoPanel.h"
#include "../panels/StepHistoryPanel.h"

AnimationPlayer::AnimationPlayer(QObject* parent)
    : QObject(parent)
{
    m_timer.setInterval(600); // 每步 600ms，可以调整
    connect(&m_timer, &QTimer::timeout, this, &AnimationPlayer::advanceStep);
}

void AnimationPlayer::play(const QVector<AnimationStep>& steps) {
    stop();
    m_steps = steps;
    m_currentStep = -1;

    if (m_steps.isEmpty()) {
        emit finished();
        return;
    }

    // 清除旧高亮
    if (m_canvas) m_canvas->unhighlightAllNodes();

    m_playing = true;
    m_timer.start();
}

void AnimationPlayer::stop() {
    m_timer.stop();
    m_playing = false;
    m_currentStep = -1;
}

void AnimationPlayer::advanceStep() {
    m_currentStep++;

    if (m_currentStep >= m_steps.size()) {
        stop();
        emit finished();
        return;
    }

    const auto& step = m_steps[m_currentStep];

    // 高亮历史面板中的对应步骤
    if (m_historyPanel)
        m_historyPanel->highlightStep(m_currentStep);

    // 应用本步的所有事件
    for (const auto& event : step.events) {
        applyEvent(event);
    }

    emit stepChanged(m_currentStep, m_steps.size());
}

void AnimationPlayer::applyEvent(const AnimationEvent& event) {
    if (!m_canvas) return;

    switch (event.type) {
    case AnimationEvent::HighlightNode:
        m_canvas->highlightNode(event.nodeId1, event.color);
        break;
    case AnimationEvent::UnhighlightNode:
        m_canvas->unhighlightNode(event.nodeId1);
        break;
    case AnimationEvent::UnhighlightAll:
        m_canvas->unhighlightAllNodes();
        break;
    case AnimationEvent::HighlightEdge:
        m_canvas->highlightEdge(event.nodeId1, event.nodeId2, event.color);
        break;
    case AnimationEvent::UnhighlightEdge:
        m_canvas->unhighlightEdge(event.nodeId1, event.nodeId2);
        break;
    case AnimationEvent::SetNodeLabel:
        m_canvas->setNodeLabel(event.nodeId1, event.text);
        break;
    case AnimationEvent::ClearNodeLabel:
        m_canvas->clearNodeLabel(event.nodeId1);
        break;
    case AnimationEvent::ShowCodeLine:
        if (m_codePanel)
            m_codePanel->highlightLine(event.text.toInt());
        break;
    case AnimationEvent::SetStatus:
        if (m_infoPanel)
            m_infoPanel->setStatus(event.text);
        break;
    case AnimationEvent::AppendLog:
        if (m_infoPanel)
            m_infoPanel->appendLog(event.text);
        break;
    }
}
