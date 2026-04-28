#pragma once

#include <QString>
#include <QJsonObject>
#include <QJsonArray>

class VisualizationCanvas;

/// 快照管理器 —— 将画布状态保存/加载为 JSON 文件
class SnapshotManager {
public:
    /// 保存到文件
    static bool saveToFile(const QString& filePath,
                           VisualizationCanvas* canvas,
                           const QString& dsType);

    /// 从文件加载
    static bool loadFromFile(const QString& filePath,
                             VisualizationCanvas* canvas,
                             QString& dsType);

    /// 序列化为 JSON
    static QJsonObject serialize(VisualizationCanvas* canvas,
                                 const QString& dsType);

    /// 从 JSON 反序列化
    static bool deserialize(const QJsonObject& json,
                            VisualizationCanvas* canvas,
                            QString& dsType);
};
