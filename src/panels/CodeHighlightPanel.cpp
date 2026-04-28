#include "CodeHighlightPanel.h"
#include <QTextEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QTextBlock>
#include <QTextCharFormat>

CodeHighlightPanel::CodeHighlightPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(4);

    auto* title = new QLabel("伪代码:");
    title->setStyleSheet("font-weight: bold; color: #495057;");
    layout->addWidget(title);

    m_codeEdit = new QTextEdit();
    m_codeEdit->setReadOnly(true);
    m_codeEdit->setStyleSheet(
        "QTextEdit {"
        "  font-family: 'Consolas', 'Courier New', monospace;"
        "  font-size: 12px;"
        "  background: #f8f9fa;"
        "  border: 1px solid #dee2e6;"
        "  border-radius: 4px;"
        "  padding: 8px;"
        "  color: #212529;"
        "}"
    );
    layout->addWidget(m_codeEdit);
}

void CodeHighlightPanel::setCode(const QStringList& codeLines) {
    m_codeLines = codeLines;
    m_highlightedLine = -1;
    updateDisplay();
}

void CodeHighlightPanel::highlightLine(int lineNumber) {
    if (lineNumber < 1 || lineNumber > m_codeLines.size()) return;
    m_highlightedLine = lineNumber;
    updateDisplay();
}

void CodeHighlightPanel::clearHighlight() {
    m_highlightedLine = -1;
    updateDisplay();
}

void CodeHighlightPanel::updateDisplay() {
    if (m_codeLines.isEmpty()) {
        m_codeEdit->setPlainText("(无伪代码)");
        return;
    }

    m_codeEdit->clear();

    for (int i = 0; i < m_codeLines.size(); ++i) {
        int lineNum = i + 1;
        bool highlighted = (lineNum == m_highlightedLine);

        // 行前缀 (行号)
        QString prefix = QString("%1  ").arg(lineNum, 2, 10, QChar(' '));

        // 构建 HTML 行
        QString lineHtml;
        if (highlighted) {
            lineHtml = QString(
                "<div style='background: #ffd43b; padding: 1px 4px; border-radius: 2px;'>"
                "<span style='color: #868e96; font-family: monospace;'>%2</span>"
                "<span style='font-weight: bold;'>%3</span>"
                "</div>"
            ).arg(prefix.toHtmlEscaped(), m_codeLines[i].toHtmlEscaped());
        } else {
            lineHtml = QString(
                "<div>"
                "<span style='color: #868e96; font-family: monospace;'>%1</span>"
                "<span>%2</span>"
                "</div>"
            ).arg(prefix.toHtmlEscaped(), m_codeLines[i].toHtmlEscaped());
        }

        m_codeEdit->insertHtml(lineHtml);
    }
}
