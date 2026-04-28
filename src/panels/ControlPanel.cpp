#include "ControlPanel.h"

#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>

ControlPanel::ControlPanel(QWidget* parent)
    : QWidget(parent)
{
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(8, 8, 8, 8);
    mainLayout->setSpacing(6);

    // ---- 数据结构选择 ----
    auto* dsLabel = new QLabel("数据结构:");
    dsLabel->setStyleSheet("font-weight: bold; color: #495057;");
    m_dsCombo = new QComboBox();
    m_dsCombo->setMinimumHeight(28);

    mainLayout->addWidget(dsLabel);
    mainLayout->addWidget(m_dsCombo);

    // ---- 分隔线 ----
    auto* sep1 = new QFrame();
    sep1->setFrameShape(QFrame::HLine);
    sep1->setStyleSheet("color: #dee2e6;");
    mainLayout->addWidget(sep1);

    // ---- 操作按钮 ----
    auto* opLabel = new QLabel("操作:");
    opLabel->setStyleSheet("font-weight: bold; color: #495057;");
    mainLayout->addWidget(opLabel);

    m_inputField = new QLineEdit();
    m_inputField->setPlaceholderText("输入值...");
    m_inputField->setMinimumHeight(28);
    mainLayout->addWidget(m_inputField);

    auto* btnLayout = new QHBoxLayout();

    m_insertBtn = new QPushButton("插入");
    m_deleteBtn = new QPushButton("删除");
    m_searchBtn = new QPushButton("查找");

    // 按钮样式
    const QString btnStyle =
        "QPushButton {"
        "  border-radius: 4px;"
        "  padding: 6px 12px;"
        "  font-weight: bold;"
        "  font-size: 12px;"
        "}";
    m_insertBtn->setStyleSheet(btnStyle +
        "QPushButton { background: #339af0; color: white; }"
        "QPushButton:hover { background: #228be6; }");
    m_deleteBtn->setStyleSheet(btnStyle +
        "QPushButton { background: #fa5252; color: white; }"
        "QPushButton:hover { background: #e03131; }");
    m_searchBtn->setStyleSheet(btnStyle +
        "QPushButton { background: #20c997; color: white; }"
        "QPushButton:hover { background: #12b886; }");

    btnLayout->addWidget(m_insertBtn);
    btnLayout->addWidget(m_deleteBtn);
    btnLayout->addWidget(m_searchBtn);

    mainLayout->addLayout(btnLayout);

    // 弹簧
    mainLayout->addStretch();

    // ---- 信号 ----
    connect(m_insertBtn, &QPushButton::clicked, this, &ControlPanel::onInsertClicked);
    connect(m_deleteBtn, &QPushButton::clicked, this, &ControlPanel::onDeleteClicked);
    connect(m_searchBtn, &QPushButton::clicked, this, &ControlPanel::onSearchClicked);
    connect(m_dsCombo, &QComboBox::currentTextChanged, this, &ControlPanel::dataTypeChanged);
}

QString ControlPanel::selectedDataType() const {
    return m_dsCombo->currentText();
}

void ControlPanel::setDataTypes(const QStringList& types) {
    m_dsCombo->clear();
    m_dsCombo->addItems(types);
}

QString ControlPanel::inputValue() const {
    return m_inputField->text().trimmed();
}

void ControlPanel::clearInput() {
    m_inputField->clear();
}

void ControlPanel::onInsertClicked() {
    emit operationRequested("Insert", inputValue());
}

void ControlPanel::onDeleteClicked() {
    emit operationRequested("Delete", inputValue());
}

void ControlPanel::onSearchClicked() {
    emit operationRequested("Search", inputValue());
}
