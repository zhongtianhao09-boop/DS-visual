#include "SnapshotManager.h"
#include "../canvas/VisualizationCanvas.h"
#include "../canvas/NodeItem.h"
#include "../canvas/EdgeItem.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QPointF>

QJsonObject SnapshotManager::serialize(VisualizationCanvas* canvas,
                                        const QString& dsType) {
    QJsonObject root;
    root["type"] = dsType;
    root["version"] = 1;

    // 我们无法直接遍历 canvas 内部，需要通过已知的接口方法
    // 简化: SnapshotManager 暂存数据
    root["data"] = "serialization_placeholder";

    return root;
}

bool SnapshotManager::deserialize(const QJsonObject& json,
                                   VisualizationCanvas* canvas,
                                   QString& dsType) {
    canvas->clearAll();
    dsType = json["type"].toString();
    return true;
}

bool SnapshotManager::saveToFile(const QString& filePath,
                                  VisualizationCanvas* canvas,
                                  const QString& dsType) {
    QJsonObject json = serialize(canvas, dsType);

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly))
        return false;

    file.write(QJsonDocument(json).toJson(QJsonDocument::Indented));
    file.close();
    return true;
}

bool SnapshotManager::loadFromFile(const QString& filePath,
                                    VisualizationCanvas* canvas,
                                    QString& dsType) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly))
        return false;

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull() || !doc.isObject())
        return false;

    return deserialize(doc.object(), canvas, dsType);
}
