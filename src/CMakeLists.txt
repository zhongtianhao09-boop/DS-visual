set(SOURCES
    main.cpp

    # Core
    DataStructureManager.cpp

    # Trace / Animation
    trace/TraceRecorder.cpp
    trace/AnimationPlayer.cpp

    # Canvas
    canvas/VisualizationCanvas.cpp
    canvas/NodeItem.cpp
    canvas/EdgeItem.cpp

    # Renderers
    renderers/TreeRenderer.cpp
    renderers/LinearRenderer.cpp
    renderers/GraphRenderer.cpp
    renderers/RendererFactory.cpp

    # Panels
    panels/ControlPanel.cpp
    panels/StepHistoryPanel.cpp
    panels/CodeHighlightPanel.cpp
    panels/InfoPanel.cpp

    # Snapshot
    snapshot/SnapshotManager.cpp

    # Themes
    themes/ThemeManager.cpp

    # MainWindow
    MainWindow.cpp

    # User examples
    user/example/BST.cpp
)

qt_add_executable(DataVisualizer ${SOURCES}
    ${CMAKE_SOURCE_DIR}/resources/resources.qrc
)

target_include_directories(DataVisualizer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(DataVisualizer PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)
