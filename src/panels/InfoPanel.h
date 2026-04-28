#pragma once

#include <QWidget>

class QTextBrowser;

/// 信息面板 —— 显示当前状态和日志
class InfoPanel : public QWidget {
    Q_OBJECT
public:
    explicit InfoPanel(QWidget* parent = nullptr);

    void setStatus(const QString& status);
    void appendLog(const QString& log);
    void clear();

private:
    QTextBrowser* m_browser;
};
