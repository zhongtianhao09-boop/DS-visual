#pragma once

#include <QMainWindow>

class VisualizationCanvas;
class ControlPanel;
class StepHistoryPanel;
class CodeHighlightPanel;
class InfoPanel;
class AnimationPlayer;
class TraceRecorder;
class IRenderer;
class DataStructureManager;

/// 主窗口 —— 整合所有 UI 组件和调度逻辑
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onDataTypeChanged(const QString& type);
    void onOperationRequested(const QString& operation, const QString& value);
    void onNodeClicked(qint64 nodeId);
    void onAnimationFinished();

    void onSave();
    void onLoad();
    void onReset();
    void onAbout();

private:
    void setupUI();
    void setupMenuBar();
    void setupConnections();
    void registerDataStructures();

    void executeOperation(const QString& operation, const QString& value);
    void refreshCanvas();

    // UI 组件
    VisualizationCanvas* m_canvas;
    ControlPanel* m_controlPanel;
    StepHistoryPanel* m_stepHistory;
    CodeHighlightPanel* m_codePanel;
    InfoPanel* m_infoPanel;

    // 动画
    AnimationPlayer* m_player;
    TraceRecorder* m_recorder;

    // 数据结构
    DataStructureManager* m_dsManager;
    IRenderer* m_renderer = nullptr;
};
