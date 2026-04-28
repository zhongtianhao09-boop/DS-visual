/* ============================================================
 *  数据结构管理器 —— 注册、选择、执行操作
 *
 *  你在这里注册你的数据结构实现，然后框架通过这个
 *  管理器来调度事件。
 * ============================================================ */

#pragma once

#include <QObject>
#include <QMap>
#include <memory>

class ITraceCollector;
class IRenderer;
class VisualizationCanvas;

/// 数据结构基类 —— 你的 DS 需要继承此接口
class IDataStructure {
public:
    virtual ~IDataStructure() = default;

    /// 名称 (如 "BST", "AVL", "Graph")
    virtual QString name() const = 0;

    /// 分类: "Tree", "Linear", "Graph"
    virtual QString category() const = 0;

    /// 可用操作列表 (如 {"Insert", "Delete", "Search"})
    virtual QStringList operations() const = 0;

    /// 执行操作（由框架调用）
    virtual void executeOperation(const QString& operation,
                                  const QString& value,
                                  ITraceCollector& tc) = 0;

    /// 重置数据结构到初始状态
    virtual void reset() = 0;

    // ========== 以下三个指针返回，供渲染器使用 ==========

    virtual class ITreeAdapter* asTreeAdapter() { return nullptr; }
    virtual class ILinearAdapter* asLinearAdapter() { return nullptr; }
    virtual class IGraphAdapter* asGraphAdapter() { return nullptr; }
};

/// 数据结构管理器
class DataStructureManager : public QObject {
    Q_OBJECT
public:
    explicit DataStructureManager(QObject* parent = nullptr);

    /// 注册一个数据结构
    void registerDS(std::shared_ptr<IDataStructure> ds);

    /// 选择当前使用的数据结构
    bool select(const QString& name);

    /// 获取当前 DS
    IDataStructure* current() const { return m_current; }

    /// 获取当前 DS 的适配器指针
    ITreeAdapter* currentTreeAdapter() const;
    ILinearAdapter* currentLinearAdapter() const;
    IGraphAdapter* currentGraphAdapter() const;

    /// 获取所有已注册 DS 的名称
    QStringList availableNames() const;

    /// 获取当前 DS 的渲染器
    IRenderer* createRenderer() const;

signals:
    void currentChanged(const QString& name);

private:
    QMap<QString, std::shared_ptr<IDataStructure>> m_dsMap;
    IDataStructure* m_current = nullptr;
};
