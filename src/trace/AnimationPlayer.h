#pragma once

#include "TraceRecorder.h"
#include <QObject>
#include <QTimer>

class VisualizationCanvas;
class CodeHighlightPanel;
class InfoPanel;
class StepHistoryPanel;

/// 动画播放器 —— 顺序播放 TraceRecorder 记录的步骤
class AnimationPlayer : public QObject {
    Q_OBJECT
public:
    explicit AnimationPlayer(QObject* parent = nullptr);

    /// 开始播放录制的步骤
    void play(const QVector<AnimationStep>& steps);

    /// 停止播放
    void stop();

    bool isPlaying() const { return m_playing; }
    int currentStep() const { return m_currentStep; }
    int totalSteps() const { return m_steps.size(); }

    /// 设置需要更新的 UI 组件
    void setCanvas(VisualizationCanvas* canvas) { m_canvas = canvas; }
    void setCodePanel(CodeHighlightPanel* panel) { m_codePanel = panel; }
    void setInfoPanel(InfoPanel* panel) { m_infoPanel = panel; }
    void setHistoryPanel(StepHistoryPanel* panel) { m_historyPanel = panel; }

signals:
    /// 步骤更新时发射 (当前步骤序号, 总步骤数)
    void stepChanged(int stepIndex, int totalSteps);
    /// 全部播放完毕
    void finished();

private slots:
    void advanceStep();

private:
    void applyEvent(const AnimationEvent& event);

    QTimer m_timer;
    QVector<AnimationStep> m_steps;
    int m_currentStep = -1;
    bool m_playing = false;

    VisualizationCanvas* m_canvas = nullptr;
    CodeHighlightPanel* m_codePanel = nullptr;
    InfoPanel* m_infoPanel = nullptr;
    StepHistoryPanel* m_historyPanel = nullptr;
};
