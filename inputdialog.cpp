#include "inputdialog.h"
#include <QMessageBox>
#include <QDateTime>

InputDialog::InputDialog(DialogType type, QWidget *parent)
    : QDialog(parent), m_type(type)
{
    setupUI();
    
    // 连接按钮信号
    connect(okButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

void InputDialog::setupUI()
{
    setWindowTitle("输入信息");
    setModal(true);
    resize(500, 400);
    
    // 设置对话框的尺寸策略
    setMinimumSize(450, 350);
    setMaximumSize(800, 600);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    
    // 设置现代化样式
    setStyleSheet(R"(
        QDialog {
            background-color: #f8f9fa;
        }
        QGroupBox {
            font-weight: bold;
            border: 2px solid #dee2e6;
            border-radius: 8px;
            margin-top: 10px;
            padding-top: 10px;
            background-color: white;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 8px 0 8px;
            color: #495057;
        }
        QLabel {
            color: #495057;
            font-weight: bold;
            min-width: 80px;
        }
        QLineEdit, QSpinBox, QComboBox, QTextEdit {
            padding: 8px 12px;
            border: 2px solid #e9ecef;
            border-radius: 6px;
            background-color: white;
            font-size: 14px;
        }
        QLineEdit:focus, QSpinBox:focus, QComboBox:focus, QTextEdit:focus {
            border-color: #4a90e2;
        }
        QPushButton {
            background-color: #4a90e2;
            color: white;
            border: none;
            padding: 10px 20px;
            border-radius: 6px;
            font-weight: bold;
            min-width: 80px;
            min-height: 35px;
        }
        QPushButton:hover {
            background-color: #357abd;
        }
        QPushButton:pressed {
            background-color: #2d5aa0;
        }
        QPushButton#cancelBtn {
            background-color: #6c757d;
        }
        QPushButton#cancelBtn:hover {
            background-color: #5a6268;
        }
    )");
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    
    // 根据类型设置不同的界面
    switch (m_type) {
    case AddItem:
    case EditItem:
        setupItemDialog();
        break;
    case AddTeam:
    case EditTeam:
        setupTeamDialog();
        break;
    case IssueItem:
    case ReplenishItem:
    case EditTransaction:
        setupTransactionDialog();
        break;
    }
    
    // 按钮区域
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    
    cancelButton = new QPushButton("❌ 取消");
    cancelButton->setObjectName("cancelBtn");
    buttonLayout->addWidget(cancelButton);
    
    okButton = new QPushButton("✅ 确定");
    buttonLayout->addWidget(okButton);
    
    mainLayout->addLayout(buttonLayout);
}

void InputDialog::setupItemDialog()
{
    QString title = (m_type == AddItem) ? "添加物资" : "编辑物资";
    setWindowTitle(title);
    
    QGridLayout *layout = new QGridLayout();
    
    // 作业区
    layout->addWidget(new QLabel("作业区:"), 0, 0);
    areaEdit = new QLineEdit();
    layout->addWidget(areaEdit, 0, 1);
    
    // 箱号
    layout->addWidget(new QLabel("箱号:"), 1, 0);
    boxNumEdit = new QLineEdit();
    layout->addWidget(boxNumEdit, 1, 1);
    
    // 物品名称
    layout->addWidget(new QLabel("物品名称:"), 2, 0);
    itemNameEdit = new QLineEdit();
    layout->addWidget(itemNameEdit, 2, 1);
    
    // 单位
    layout->addWidget(new QLabel("单位:"), 3, 0);
    unitEdit = new QLineEdit();
    layout->addWidget(unitEdit, 3, 1);
    
    // 初始数量
    layout->addWidget(new QLabel("初始数量:"), 4, 0);
    initialQtySpinBox = new QSpinBox();
    initialQtySpinBox->setRange(0, 999999);
    layout->addWidget(initialQtySpinBox, 4, 1);
    
    // 当前库存（编辑模式下可编辑）
    int row = 5;
    if (m_type == EditItem) {
        layout->addWidget(new QLabel("当前库存:"), row, 0);
        currentStockSpinBox = new QSpinBox();
        currentStockSpinBox->setRange(0, 999999);
        layout->addWidget(currentStockSpinBox, row, 1);
        row++;
    }
    
    // 预警阈值
    layout->addWidget(new QLabel("预警阈值:"), row, 0);
    alertThresholdSpinBox = new QSpinBox();
    alertThresholdSpinBox->setRange(0, 999999);
    alertThresholdSpinBox->setValue(10);
    layout->addWidget(alertThresholdSpinBox, row, 1);
    
    // 将布局添加到主布局
    QVBoxLayout *mainLayout = qobject_cast<QVBoxLayout*>(this->layout());
    mainLayout->insertLayout(0, layout);
}

void InputDialog::setupTeamDialog()
{
    QString title = (m_type == AddTeam) ? "添加班组" : "编辑班组";
    setWindowTitle(title);
    
    QGridLayout *layout = new QGridLayout();
    
    // 班组名称
    layout->addWidget(new QLabel("班组名称:"), 0, 0);
    teamNameEdit = new QLineEdit();
    layout->addWidget(teamNameEdit, 0, 1);
    
    // 将布局添加到主布局
    QVBoxLayout *mainLayout = qobject_cast<QVBoxLayout*>(this->layout());
    mainLayout->insertLayout(0, layout);
}

void InputDialog::setupTransactionDialog()
{
    QString title;
    if (m_type == IssueItem) title = "物资领用";
    else if (m_type == ReplenishItem) title = "库存补充";
    else if (m_type == EditTransaction) title = "编辑交易记录";
    setWindowTitle(title);
    
    QGridLayout *layout = new QGridLayout();
    
    int row = 0;
    
    // 编辑模式下显示物资选择
    if (m_type == EditTransaction) {
        layout->addWidget(new QLabel("物资:"), row, 0);
        itemComboBox = new QComboBox();
        layout->addWidget(itemComboBox, row, 1);
        row++;
        
        // 操作类型
        layout->addWidget(new QLabel("操作类型:"), row, 0);
        transactionTypeComboBox = new QComboBox();
        transactionTypeComboBox->addItems({"领用", "补充"});
        layout->addWidget(transactionTypeComboBox, row, 1);
        row++;
        
        // 交易日期
        layout->addWidget(new QLabel("交易日期:"), row, 0);
        transactionDateEdit = new QLineEdit();
        transactionDateEdit->setPlaceholderText("格式: yyyy-MM-dd");
        layout->addWidget(transactionDateEdit, row, 1);
        row++;
    }
    
    // 数量
    layout->addWidget(new QLabel("数量:"), row, 0);
    quantitySpinBox = new QSpinBox();
    quantitySpinBox->setRange(1, 999999);
    quantitySpinBox->setValue(1);
    layout->addWidget(quantitySpinBox, row, 1);
    row++;
    
    // 操作班组
    layout->addWidget(new QLabel("操作班组:"), row, 0);
    teamComboBox = new QComboBox();
    layout->addWidget(teamComboBox, row, 1);
    row++;
    
    // 领取时间（领用或编辑模式下显示）
    if (m_type == IssueItem) {
        layout->addWidget(new QLabel("领取时间:"), row, 0);
        pickupTimeEdit = new QLineEdit();
        pickupTimeEdit->setText(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
        pickupTimeEdit->setPlaceholderText("格式: yyyy-MM-dd hh:mm:ss");
        layout->addWidget(pickupTimeEdit, row, 1);
        row++;
    } else if (m_type == EditTransaction) {
        // 编辑模式下，根据操作类型动态显示
        layout->addWidget(new QLabel("领取时间:"), row, 0);
        pickupTimeEdit = new QLineEdit();
        pickupTimeEdit->setPlaceholderText("格式: yyyy-MM-dd hh:mm:ss");
        layout->addWidget(pickupTimeEdit, row, 1);
        row++;
    }
    
    // 备注
    layout->addWidget(new QLabel("备注:"), row, 0);
    notesTextEdit = new QTextEdit();
    notesTextEdit->setMaximumHeight(80);
    layout->addWidget(notesTextEdit, row, 1);
    
    // 将布局添加到主布局
    QVBoxLayout *mainLayout = qobject_cast<QVBoxLayout*>(this->layout());
    mainLayout->insertLayout(0, layout);
}

// 获取输入数据的函数
QString InputDialog::getArea() const { return areaEdit ? areaEdit->text() : QString(); }
QString InputDialog::getBoxNum() const { return boxNumEdit ? boxNumEdit->text() : QString(); }
QString InputDialog::getItemName() const { return itemNameEdit ? itemNameEdit->text() : QString(); }
QString InputDialog::getUnit() const { return unitEdit ? unitEdit->text() : QString(); }
int InputDialog::getInitialQty() const { return initialQtySpinBox ? initialQtySpinBox->value() : 0; }
int InputDialog::getCurrentStock() const { return currentStockSpinBox ? currentStockSpinBox->value() : 0; }
int InputDialog::getAlertThreshold() const { return alertThresholdSpinBox ? alertThresholdSpinBox->value() : 0; }
QString InputDialog::getTeamName() const { return teamNameEdit ? teamNameEdit->text() : QString(); }
int InputDialog::getQuantity() const { return quantitySpinBox ? quantitySpinBox->value() : 0; }
QString InputDialog::getSelectedTeam() const { return teamComboBox ? teamComboBox->currentText() : QString(); }
QString InputDialog::getPickupTime() const { return pickupTimeEdit ? pickupTimeEdit->text() : QString(); }
QString InputDialog::getNotes() const { return notesTextEdit ? notesTextEdit->toPlainText() : QString(); }
QString InputDialog::getTransactionType() const { return transactionTypeComboBox ? transactionTypeComboBox->currentText() : QString(); }
QString InputDialog::getTransactionDate() const { return transactionDateEdit ? transactionDateEdit->text() : QString(); }

// 设置初始值的函数
void InputDialog::setArea(const QString &area) { if (areaEdit) areaEdit->setText(area); }
void InputDialog::setBoxNum(const QString &boxNum) { if (boxNumEdit) boxNumEdit->setText(boxNum); }
void InputDialog::setItemName(const QString &itemName) { if (itemNameEdit) itemNameEdit->setText(itemName); }
void InputDialog::setUnit(const QString &unit) { if (unitEdit) unitEdit->setText(unit); }
void InputDialog::setInitialQty(int qty) { if (initialQtySpinBox) initialQtySpinBox->setValue(qty); }
void InputDialog::setCurrentStock(int stock) { if (currentStockSpinBox) currentStockSpinBox->setValue(stock); }
void InputDialog::setAlertThreshold(int threshold) { if (alertThresholdSpinBox) alertThresholdSpinBox->setValue(threshold); }
void InputDialog::setTeamName(const QString &teamName) { if (teamNameEdit) teamNameEdit->setText(teamName); }
void InputDialog::setQuantity(int quantity) { if (quantitySpinBox) quantitySpinBox->setValue(quantity); }
void InputDialog::setSelectedTeam(const QString &team) { if (teamComboBox) teamComboBox->setCurrentText(team); }
void InputDialog::setNotes(const QString &notes) { if (notesTextEdit) notesTextEdit->setPlainText(notes); }
void InputDialog::setTransactionType(const QString &type) { if (transactionTypeComboBox) transactionTypeComboBox->setCurrentText(type); }
void InputDialog::setTransactionDate(const QString &date) { if (transactionDateEdit) transactionDateEdit->setText(date); }

void InputDialog::setAvailableTeams(const QStringList &teams)
{
    if (teamComboBox) {
        teamComboBox->clear();
        teamComboBox->addItems(teams);
    }
}

void InputDialog::setAvailableItems(const QStringList &items)
{
    if (itemComboBox) {
        itemComboBox->clear();
        itemComboBox->addItems(items);
    }
}

void InputDialog::setPickupTime(const QString &time)
{
    if (pickupTimeEdit) pickupTimeEdit->setText(time);
} 