# 数据结构可视化程序 (DataVisualizer)

## 项目概述
Qt6 + C++ 数据结构可视化程序，支持逐步调试风格的可视化。

## 目录结构

```
src/
├── main.cpp                          # 入口
├── MainWindow.h/cpp                  # 主窗口
├── DataStructureManager.h/cpp        # 数据结构管理器
│
├── trace/
│   ├── ITraceCollector.h             # 追踪接口 (你写算法时调用)
│   ├── TraceRecorder.h/cpp           # 记录追踪事件
│   └── AnimationPlayer.h/cpp         # 播放录制好的动画
│
├── canvas/
│   ├── VisualizationCanvas.h/cpp     # 可视化画布 (QGraphicsView)
│   ├── NodeItem.h/cpp                # 节点图形项 (渐变+阴影)
│   └── EdgeItem.h/cpp                # 边图形项 (有向箭头+高亮)
│
├── renderers/
│   ├── IRenderer.h                   # 渲染器接口
│   ├── TreeRenderer.h/cpp            # 树形结构渲染器
│   ├── LinearRenderer.h/cpp          # 线性结构渲染器
│   ├── GraphRenderer.h/cpp           # 图结构渲染器
│   └── RendererFactory.h/cpp         # 渲染器工厂
│
├── adapters/
│   ├── ITreeAdapter.h                # 树适配器接口 (你实现)
│   ├── ILinearAdapter.h              # 线性适配器接口
│   └── IGraphAdapter.h               # 图适配器接口
│
├── panels/
│   ├── ControlPanel.h/cpp            # 控制面板 (选择DS+操作按钮)
│   ├── StepHistoryPanel.h/cpp        # 步骤历史面板
│   ├── CodeHighlightPanel.h/cpp      # 伪代码高亮面板
│   └── InfoPanel.h/cpp               # 信息面板 (状态+日志)
│
├── snapshot/
│   └── SnapshotManager.h/cpp         # JSON 保存/加载
│
├── themes/
│   └── ThemeManager.h/cpp            # 主题管理
│
└── user/
    └── example/
        ├── BST.h                     # BST 示例 (你的参考模板)
        └── BST.cpp
```

## 核心架构

### 数据流
```
用户点击 "Insert 5"
  → ControlPanel 发射 operationRequested 信号
  → MainWindow 创建 TraceRecorder
  → IDataStructure::executeOperation("Insert", "5", recorder)
    → 你的算法运行，调用 recorder 的方法
  → TraceRecorder 获得 AnimationStep 列表
  → 重新布局画布 (反映新的 DS 状态)
  → AnimationPlayer 按顺序播放每个步骤
    → 每步高亮节点/边/代码行/更新状态
  → 播放完毕
```

### 如何添加你自己的数据结构
1. 创建类继承 `IDataStructure` 和对应的适配器接口 (如 `ITreeAdapter`)
2. 实现算法方法，方法签名需接收 `ITraceCollector&` 参数
3. 在算法中调用 `tc.highlightNode()` / `tc.step()` / `tc.setStatus()` 等来控制动画
4. 在 `MainWindow::registerDataStructures()` 中注册

### 追踪 API 速查
| 方法 | 作用 |
|------|------|
| `highlightNode(id, color)` | 高亮节点 |
| `unhighlightNode(id)` | 取消高亮 |
| `unhighlightAll()` | 取消所有高亮 |
| `highlightEdge(from, to, color)` | 高亮边 |
| `highlightCodeLine(n)` | 高亮伪代码第 n 行 |
| `setStatus(text)` | 设置状态文字 |
| `appendLog(text)` | 追加日志 |
| `step()` | 标记一步结束 (播放器在此暂停) |

### 构建
```bash
# 使用 build.bat 一键构建
./build.bat

# 或手动操作
cd build
cmake .. -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH=D:/workapp/qt/6.5.3/mingw_64
mingw32-make -j
```
