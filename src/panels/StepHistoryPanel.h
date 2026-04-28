#pragma once

#include <QWidget>

class QListWidget;

/// 步骤历史面板 —— 显示已执行的操作步骤列表
class StepHistoryPanel : public QWidget {
    Q_OBJECT
public:
    explicit StepHistoryPanel(QWidget* parent = nullptr);

    void addStep(const QString& description);
    void highlightStep(int index);
    void clear();

private:
    QListWidget* m_list;
};
