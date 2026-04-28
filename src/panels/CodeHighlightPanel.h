#pragma once

#include <QWidget>

class QTextEdit;

/// 伪代码高亮面板 —— 显示并高亮当前执行的伪代码行
class CodeHighlightPanel : public QWidget {
    Q_OBJECT
public:
    explicit CodeHighlightPanel(QWidget* parent = nullptr);

    /// 设置伪代码内容 (每行一个字符串)
    void setCode(const QStringList& codeLines);

    /// 高亮指定行 (从 1 开始)
    void highlightLine(int lineNumber);

    /// 清除高亮
    void clearHighlight();

private:
    void updateDisplay();

    QTextEdit* m_codeEdit;
    QStringList m_codeLines;
    int m_highlightedLine = -1;
};
