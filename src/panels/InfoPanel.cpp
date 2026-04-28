#include "InfoPanel.h"
#include <QTextBrowser>
#include <QLabel>
#include <QVBoxLayout>
#include <QScrollBar>

InfoPanel::InfoPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(4);

    auto* title = new QLabel("信息:");
    title->setStyleSheet("font-weight: bold; color: #495057;");
    layout->addWidget(title);

    m_browser = new QTextBrowser();
    m_browser->setStyleSheet(
        "QTextBrowser {"
        "  border: 1px solid #dee2e6;"
        "  border-radius: 4px;"
        "  background: white;"
        "  padding: 8px;"
        "  font-size: 12px;"
        "}"
    );
    layout->addWidget(m_browser);
}

void InfoPanel::setStatus(const QString& status) {
    m_browser->setHtml(
        QString("<p style='color: #1971c2; font-weight: bold; margin: 0;'>"
                "▶ %1</p>").arg(status.toHtmlEscaped())
    );
}

void InfoPanel::appendLog(const QString& log) {
    m_browser->append(
        QString("<p style='color: #495057; margin: 2px 0;'>"
                "• %1</p>").arg(log.toHtmlEscaped())
    );
    // 自动滚动到底部
    m_browser->verticalScrollBar()->setValue(
        m_browser->verticalScrollBar()->maximum()
    );
}

void InfoPanel::clear() {
    m_browser->clear();
}
