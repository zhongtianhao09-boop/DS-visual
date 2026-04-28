#include "StepHistoryPanel.h"
#include <QListWidget>
#include <QLabel>
#include <QVBoxLayout>

StepHistoryPanel::StepHistoryPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(4);

    auto* title = new QLabel("步骤历史:");
    title->setStyleSheet("font-weight: bold; color: #495057;");
    layout->addWidget(title);

    m_list = new QListWidget();
    m_list->setAlternatingRowColors(true);
    m_list->setStyleSheet(
        "QListWidget {"
        "  border: 1px solid #dee2e6;"
        "  border-radius: 4px;"
        "  background: white;"
        "}"
        "QListWidget::item {"
        "  padding: 4px 8px;"
        "  border-bottom: 1px solid #f1f3f5;"
        "}"
        "QListWidget::item:selected {"
        "  background: #d0ebff;"
        "  color: #1971c2;"
        "}"
    );
    layout->addWidget(m_list);
}

void StepHistoryPanel::addStep(const QString& description) {
    m_list->addItem(description);
    m_list->scrollToBottom();
}

void StepHistoryPanel::highlightStep(int index) {
    if (index >= 0 && index < m_list->count()) {
        m_list->setCurrentRow(index);
    }
}

void StepHistoryPanel::clear() {
    m_list->clear();
}
