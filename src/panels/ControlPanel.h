#pragma once

#include <QWidget>
#include <QStringList>

class QComboBox;
class QLineEdit;
class QPushButton;

/// 控制面板 —— 选择数据类型和执行操作
class ControlPanel : public QWidget {
    Q_OBJECT
public:
    explicit ControlPanel(QWidget* parent = nullptr);

    QString selectedDataType() const;
    void setDataTypes(const QStringList& types);

    QString inputValue() const;
    void clearInput();

signals:
    void operationRequested(const QString& operation, const QString& value);
    void dataTypeChanged(const QString& type);

private slots:
    void onInsertClicked();
    void onDeleteClicked();
    void onSearchClicked();

private:
    QComboBox* m_dsCombo;
    QLineEdit* m_inputField;
    QPushButton* m_insertBtn;
    QPushButton* m_deleteBtn;
    QPushButton* m_searchBtn;
};
