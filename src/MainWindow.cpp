#include "MainWindow.h"
#include "DataStructureManager.h"

#include "canvas/VisualizationCanvas.h"

#include "panels/ControlPanel.h"
#include "panels/StepHistoryPanel.h"
#include "panels/CodeHighlightPanel.h"
#include "panels/InfoPanel.h"

#include "trace/TraceRecorder.h"
#include "trace/AnimationPlayer.h"

#include "renderers/IRenderer.h"
#include "renderers/RendererFactory.h"

#include "snapshot/SnapshotManager.h"
#include "themes/ThemeManager.h"

#include "user/example/BST.h"

#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QSplitter>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStatusBar>
#include <QMessageBox>
#include <QFileDialog>
#include <QLabel>
#include <QFrame>
#include <QApplication>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_renderer(nullptr)
{
    setWindowTitle("数据结构可视化");
    resize(1400, 850);
    setMinimumSize(900, 600);

    // 创建核心组件
    m_player = new AnimationPlayer(this);
    m_recorder = new TraceRecorder();
    m_dsManager = new DataStructureManager(this);

    setupUI();
    setupMenuBar();
    setupConnections();
    registerDataStructures();

    // 默认选择第一个 DS
    auto names = m_dsManager->availableNames();
    if (!names.isEmpty()) {
        m_controlPanel->setDataTypes(names);
        m_dsManager->select(names.first());
        onDataTypeChanged(names.first());
    }

    statusBar()->showMessage("就绪");
}

MainWindow::~MainWindow() {
    delete m_recorder;
    delete m_renderer;
}

// ============================================================
//  UI 搭建
// ============================================================

void MainWindow::setupUI() {
    // ---- 中央组件: 水平分割 ----
    auto* centralWidget = new QWidget();
    auto* mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    auto* mainSplit = new QSplitter(Qt::Horizontal);
    mainSplit->setHandleWidth(1);
    mainSplit->setStyleSheet(
        "QSplitter::handle { background: #dee2e6; }");

    // ===== 左面板 =====
    auto* leftWidget = new QWidget();
    auto* leftLayout = new QVBoxLayout(leftWidget);
    leftLayout->setContentsMargins(0, 0, 0, 0);
    leftLayout->setSpacing(0);

    m_controlPanel = new ControlPanel();
    m_controlPanel->setMinimumWidth(220);
    m_controlPanel->setMaximumWidth(280);

    // 分隔线
    auto* sep = new QFrame();
    sep->setFrameShape(QFrame::HLine);
    sep->setStyleSheet("color: #dee2e6;");

    m_stepHistory = new StepHistoryPanel();

    leftLayout->addWidget(m_controlPanel);
    leftLayout->addWidget(sep);
    leftLayout->addWidget(m_stepHistory, 1);

    mainSplit->addWidget(leftWidget);

    // ===== 中央画布 =====
    m_canvas = new VisualizationCanvas();
    mainSplit->addWidget(m_canvas);

    // ===== 右面板 =====
    auto* rightSplit = new QSplitter(Qt::Vertical);
    rightSplit->setHandleWidth(1);
    rightSplit->setStyleSheet(
        "QSplitter::handle { background: #dee2e6; }");

    m_codePanel = new CodeHighlightPanel();
    m_codePanel->setMinimumWidth(280);
    m_codePanel->setMaximumWidth(400);

    m_infoPanel = new InfoPanel();

    rightSplit->addWidget(m_codePanel);
    rightSplit->addWidget(m_infoPanel);

    // 设置右面板比例
    rightSplit->setStretchFactor(0, 2);
    rightSplit->setStretchFactor(1, 1);

    mainSplit->addWidget(rightSplit);

    // 设置主分割比例 (左:中:右 = 1:3:1)
    mainSplit->setStretchFactor(0, 1);
    mainSplit->setStretchFactor(1, 4);
    mainSplit->setStretchFactor(2, 1);

    mainLayout->addWidget(mainSplit);
    setCentralWidget(centralWidget);

    // 设置动画播放器的 UI 引用
    m_player->setCanvas(m_canvas);
    m_player->setCodePanel(m_codePanel);
    m_player->setInfoPanel(m_infoPanel);
    m_player->setHistoryPanel(m_stepHistory);
}

// ============================================================
//  菜单栏
// ============================================================

void MainWindow::setupMenuBar() {
    // ---- 文件 ----
    auto* fileMenu = menuBar()->addMenu("文件(&F)");

    auto* saveAction = fileMenu->addAction("保存(&S)");
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainWindow::onSave);

    auto* loadAction = fileMenu->addAction("加载(&L)");
    loadAction->setShortcut(QKeySequence::Open);
    connect(loadAction, &QAction::triggered, this, &MainWindow::onLoad);

    fileMenu->addSeparator();

    auto* exitAction = fileMenu->addAction("退出(&Q)");
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    // ---- 视图 ----
    auto* viewMenu = menuBar()->addMenu("视图(&V)");

    auto* resetAction = viewMenu->addAction("重置缩放");
    connect(resetAction, &QAction::triggered, m_canvas, &VisualizationCanvas::resetView);

    auto* fitAction = viewMenu->addAction("适应屏幕");
    connect(fitAction, &QAction::triggered, m_canvas, &VisualizationCanvas::fitToScreen);

    auto* resetDSAction = viewMenu->addAction("重置数据结构");
    connect(resetDSAction, &QAction::triggered, this, &MainWindow::onReset);

    // ---- 帮助 ----
    auto* helpMenu = menuBar()->addMenu("帮助(&H)");

    auto* aboutAction = helpMenu->addAction("关于");
    connect(aboutAction, &QAction::triggered, this, &MainWindow::onAbout);
}

// ============================================================
//  信号连接
// ============================================================

void MainWindow::setupConnections() {
    connect(m_controlPanel, &ControlPanel::dataTypeChanged,
            this, &MainWindow::onDataTypeChanged);
    connect(m_controlPanel, &ControlPanel::operationRequested,
            this, &MainWindow::onOperationRequested);
    connect(m_canvas, &VisualizationCanvas::nodeClicked,
            this, &MainWindow::onNodeClicked);
    connect(m_player, &AnimationPlayer::finished,
            this, &MainWindow::onAnimationFinished);
}

// ============================================================
//  注册数据结构 (你在这里添加你的 DS)
// ============================================================

void MainWindow::registerDataStructures() {
    // ============================================================
    //  示例: 注册 BST
    //  你在这里添加你的数据结构:
    //
    //    m_dsManager->registerDS(std::make_shared<MyAVLTree>());
    //    m_dsManager->registerDS(std::make_shared<MyGraph>());
    //    m_dsManager->registerDS(std::make_shared<MyLinkedList>());
    // ============================================================

    m_dsManager->registerDS(std::make_shared<BST>());

    // --- 在此添加你的 DS ---
}

// ============================================================
//  切换数据结构
// ============================================================

void MainWindow::onDataTypeChanged(const QString& type) {
    if (!m_dsManager->select(type)) {
        statusBar()->showMessage("选择数据结构失败: " + type);
        return;
    }

    // 删除旧渲染器
    delete m_renderer;
    m_renderer = nullptr;

    // 创建新渲染器
    m_renderer = m_dsManager->createRenderer();

    // 清空面板
    m_stepHistory->clear();
    m_infoPanel->clear();
    m_codePanel->clearHighlight();

    // 重置 DS 并刷新画布
    auto* ds = m_dsManager->current();
    if (ds) {
        ds->reset();
        // 设置伪代码 (如果 DS 有提供)
        // 当前框架未强制要求 DS 提供伪代码，留作后续扩展
    }

    refreshCanvas();
    statusBar()->showMessage("切换到: " + type);
}

// ============================================================
//  执行操作
// ============================================================

void MainWindow::onOperationRequested(const QString& operation, const QString& value) {
    if (m_player->isPlaying()) {
        statusBar()->showMessage("动画播放中，请等待...");
        return;
    }

    if (!m_dsManager->current()) {
        statusBar()->showMessage("请先选择一个数据结构");
        return;
    }

    executeOperation(operation, value);
}

void MainWindow::executeOperation(const QString& operation, const QString& value) {
    auto* ds = m_dsManager->current();
    if (!ds) return;

    // 清空状态
    m_recorder->clear();
    m_infoPanel->clear();
    m_codePanel->clearHighlight();

    // 记录当前步骤到历史
    m_stepHistory->addStep(QString("%1 %2").arg(operation, value));

    // 执行用户的操作 (算法代码内部会调用 m_recorder 的追踪方法)
    ds->executeOperation(operation, value, *m_recorder);

    // 重新布局画布 (数据结构已改变)
    refreshCanvas();

    // 获取录制的步骤并播放动画
    auto steps = m_recorder->steps();
    if (!steps.isEmpty()) {
        m_player->play(steps);
        statusBar()->showMessage(
            QString("正在播放 %1 步动画...").arg(steps.size()));
    } else {
        statusBar()->showMessage("操作完成 (无动画步骤)");
    }

    m_controlPanel->clearInput();
}

// ============================================================
//  刷新画布
// ============================================================

void MainWindow::refreshCanvas() {
    if (m_renderer) {
        m_renderer->layout(m_canvas);
    }
}

// ============================================================
//  回调
// ============================================================

void MainWindow::onNodeClicked(qint64 nodeId) {
    statusBar()->showMessage(QString("点击节点: %1").arg(nodeId));
}

void MainWindow::onAnimationFinished() {
    statusBar()->showMessage("动画播放完毕");
}

// ============================================================
//  菜单操作
// ============================================================

void MainWindow::onSave() {
    QString filePath = QFileDialog::getSaveFileName(
        this, "保存状态", {}, "JSON文件 (*.json)");
    if (filePath.isEmpty()) return;

    QString dsType = m_dsManager->current()
                         ? m_dsManager->current()->name()
                         : "unknown";

    if (SnapshotManager::saveToFile(filePath, m_canvas, dsType)) {
        statusBar()->showMessage("状态已保存: " + filePath);
    } else {
        statusBar()->showMessage("保存失败!");
    }
}

void MainWindow::onLoad() {
    if (m_player->isPlaying()) return;

    QString filePath = QFileDialog::getOpenFileName(
        this, "加载状态", {}, "JSON文件 (*.json)");
    if (filePath.isEmpty()) return;

    QString dsType;
    if (SnapshotManager::loadFromFile(filePath, m_canvas, dsType)) {
        statusBar()->showMessage("状态已加载: " + filePath);
    } else {
        statusBar()->showMessage("加载失败!");
    }
}

void MainWindow::onReset() {
    if (m_player->isPlaying()) {
        m_player->stop();
    }

    auto* ds = m_dsManager->current();
    if (ds) {
        ds->reset();
    }

    m_stepHistory->clear();
    m_infoPanel->clear();
    m_codePanel->clearHighlight();
    m_canvas->unhighlightAllNodes();

    refreshCanvas();
    statusBar()->showMessage("已重置");
}

void MainWindow::onAbout() {
    QMessageBox::about(this, "关于",
        "数据结构可视化程序 v1.0\n\n"
        "基于 Qt6 和 C++ 实现\n"
        "支持逐步调试风格的算法可视化");
}
