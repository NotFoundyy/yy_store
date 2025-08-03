#include "reportdialog.h"
#include "reportmanager.h"
#include "itemmanager.h"
#include "transactionmanager.h"
#include "teammanager.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QTextStream>
#include <QDate>
#include <QDir>
#include <exception>
#include <QHeaderView>

ReportDialog::ReportDialog(ReportType type, QWidget *parent)
    : QDialog(parent), m_type(type), itemManager(nullptr), transactionManager(nullptr), teamManager(nullptr)
{
    setupUI();
    
    // 连接信号
    connect(generateBtn, &QPushButton::clicked, this, &ReportDialog::onGenerateReport);
    connect(exportBtn, &QPushButton::clicked, this, &ReportDialog::onExportReport);
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);
}

void ReportDialog::setupUI()
{
    setWindowTitle("报表生成");
    setModal(true);
    resize(1000, 700);
    
    // 设置对话框的尺寸策略
    setMinimumSize(900, 600);
    setMaximumSize(1600, 1000);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    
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
        }
        QLineEdit, QSpinBox, QDateEdit {
            padding: 8px 12px;
            border: 2px solid #e9ecef;
            border-radius: 6px;
            background-color: white;
            font-size: 14px;
        }
        QLineEdit:focus, QSpinBox:focus, QDateEdit:focus {
            border-color: #4a90e2;
        }
        QPushButton {
            background-color: #4a90e2;
            color: white;
            border: none;
            padding: 10px 20px;
            border-radius: 6px;
            font-weight: bold;
            min-width: 100px;
            min-height: 35px;
        }
        QPushButton:hover {
            background-color: #357abd;
        }
        QPushButton:pressed {
            background-color: #2d5aa0;
        }
        QPushButton:disabled {
            background-color: #cccccc;
            color: #666666;
        }
        QTableWidget {
            gridline-color: #e0e0e0;
            background-color: white;
            alternate-background-color: #f9f9f9;
            selection-background-color: #4a90e2;
            selection-color: white;
            border: 1px solid #d0d0d0;
            border-radius: 6px;
        }
        QTableWidget::item {
            padding: 8px;
            border: none;
        }
        QTableWidget::item:selected {
            background-color: #4a90e2;
            color: white;
        }
        QHeaderView::section {
            background-color: #4a90e2;
            color: white;
            padding: 10px;
            border: none;
            font-weight: bold;
        }
    )");
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    
    // 参数设置区域
    QGroupBox *paramGroup = new QGroupBox("⚙️ 参数设置");
    QGridLayout *paramLayout = new QGridLayout(paramGroup);
    paramLayout->setSpacing(10);
    
    // 根据类型设置不同的参数控件
    switch (m_type) {
    case MonthlyReport:
        setupMonthlyReportUI(paramLayout);
        break;
    case TeamReport:
    case TransactionReport:
        setupDateRangeReportUI(paramLayout);
        break;
    case LowStockReport:
        setupLowStockReportUI(paramLayout);
        break;
    }
    
    mainLayout->addWidget(paramGroup);
    
    // 报表显示区域
    QGroupBox *reportGroup = new QGroupBox("📊 报表内容");
    QVBoxLayout *reportLayout = new QVBoxLayout(reportGroup);
    
    reportTable = new QTableWidget();
    reportTable->setAlternatingRowColors(true);
    reportTable->setSortingEnabled(true);
    reportTable->horizontalHeader()->setStretchLastSection(true);
    reportTable->verticalHeader()->setVisible(false);
    reportLayout->addWidget(reportTable);
    
    mainLayout->addWidget(reportGroup);
    
    // 按钮区域
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    
    generateBtn = new QPushButton("🔍 生成报表");
    generateBtn->setStyleSheet("QPushButton { background-color: #28a745; } QPushButton:hover { background-color: #218838; }");
    
    exportBtn = new QPushButton("📤 导出报表");
    exportBtn->setStyleSheet("QPushButton { background-color: #17a2b8; } QPushButton:hover { background-color: #138496; }");
    exportBtn->setEnabled(false);
    
    closeBtn = new QPushButton("❌ 关闭");
    closeBtn->setStyleSheet("QPushButton { background-color: #6c757d; } QPushButton:hover { background-color: #5a6268; }");
    
    buttonLayout->addWidget(generateBtn);
    buttonLayout->addWidget(exportBtn);
    buttonLayout->addWidget(closeBtn);
    
    mainLayout->addLayout(buttonLayout);
}

void ReportDialog::setupMonthlyReportUI(QGridLayout *paramLayout)
{
    setWindowTitle("月度消耗报表");
    
    paramLayout->addWidget(new QLabel("年份:"), 0, 0);
    yearSpinBox = new QSpinBox();
    yearSpinBox->setRange(2020, 2030);
    yearSpinBox->setValue(QDate::currentDate().year());
    paramLayout->addWidget(yearSpinBox, 0, 1);
    
    paramLayout->addWidget(new QLabel("月份:"), 0, 2);
    monthSpinBox = new QSpinBox();
    monthSpinBox->setRange(1, 12);
    monthSpinBox->setValue(QDate::currentDate().month());
    paramLayout->addWidget(monthSpinBox, 0, 3);
}

void ReportDialog::setupDateRangeReportUI(QGridLayout *paramLayout)
{
    QString title = (m_type == TeamReport) ? "班组领用报表" : "交易流水报表";
    setWindowTitle(title);
    
    paramLayout->addWidget(new QLabel("开始日期:"), 0, 0);
    startDateEdit = new QDateEdit();
    startDateEdit->setDate(QDate::currentDate().addDays(-30));
    startDateEdit->setCalendarPopup(true);
    paramLayout->addWidget(startDateEdit, 0, 1);
    
    paramLayout->addWidget(new QLabel("结束日期:"), 0, 2);
    endDateEdit = new QDateEdit();
    endDateEdit->setDate(QDate::currentDate());
    endDateEdit->setCalendarPopup(true);
    paramLayout->addWidget(endDateEdit, 0, 3);
}

void ReportDialog::setupLowStockReportUI(QGridLayout *paramLayout)
{
    setWindowTitle("库存预警报表");
    
    // 库存预警报表不需要参数
    paramLayout->addWidget(new QLabel("显示所有库存低于预警阈值的物资"), 0, 0, 1, 2);
}

QString ReportDialog::getYear() const
{
    return yearSpinBox ? QString::number(yearSpinBox->value()) : QString();
}

QString ReportDialog::getMonth() const
{
    return monthSpinBox ? QString::number(monthSpinBox->value()).rightJustified(2, '0') : QString();
}

QString ReportDialog::getStartDate() const
{
    return startDateEdit ? startDateEdit->date().toString("yyyy-MM-dd") : QString();
}

QString ReportDialog::getEndDate() const
{
    return endDateEdit ? endDateEdit->date().toString("yyyy-MM-dd") : QString();
}

void ReportDialog::setManagers(ItemManager *itemMgr, TransactionManager *transMgr, TeamManager *teamMgr)
{
    itemManager = itemMgr;
    transactionManager = transMgr;
    teamManager = teamMgr;
}

void ReportDialog::onGenerateReport()
{
    try {
        switch (m_type) {
        case MonthlyReport:
            generateMonthlyReport();
            break;
        case TeamReport:
            generateTeamReport();
            break;
        case LowStockReport:
            generateLowStockReport();
            break;
        case TransactionReport:
            generateTransactionReport();
            break;
        }
        
        exportBtn->setEnabled(true);
    } catch (const std::exception &e) {
        QMessageBox::critical(this, "错误", QString("生成报表时发生错误: %1").arg(e.what()));
    } catch (...) {
        QMessageBox::critical(this, "错误", "生成报表时发生未知错误");
    }
}

void ReportDialog::onExportReport()
{
    // 创建download目录
    QString currentDir = QDir::currentPath();
    QString downloadDir = currentDir + "/download";
    QDir dir;
    
    if (!dir.exists(downloadDir)) {
        if (!dir.mkpath(downloadDir)) {
            QMessageBox::critical(this, "错误", "无法创建download目录");
            return;
        }
    }
    
    // 根据报表类型生成文件名
    QString defaultFileName;
    switch (m_type) {
    case MonthlyReport:
        defaultFileName = QString("月度消耗报表_%1年%2月.xls")
                         .arg(getYear())
                         .arg(getMonth());
        break;
    case TeamReport:
        defaultFileName = QString("班组领用报表_%1_%2.xls")
                         .arg(getStartDate())
                         .arg(getEndDate());
        break;
    case LowStockReport:
        defaultFileName = QString("库存预警报表_%1.xls")
                         .arg(QDate::currentDate().toString("yyyyMMdd"));
        break;
    case TransactionReport:
        defaultFileName = QString("交易流水报表_%1_%2.xls")
                         .arg(getStartDate())
                         .arg(getEndDate());
        break;
    }
    
    QString fileName = QFileDialog::getSaveFileName(this, "保存报表", 
        downloadDir + "/" + defaultFileName, 
        "Excel文件 (*.xls);;CSV文件 (*.csv)");
    
    if (fileName.isEmpty()) return;
    
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::critical(this, "错误", "无法创建文件");
        return;
    }
    
    // 写入UTF-8 BOM
    QByteArray bom;
    bom.append(0xEF);
    bom.append(0xBB);
    bom.append(0xBF);
    file.write(bom);
    
    QTextStream out(&file);
    out.setCodec("UTF-8");
    
    // 写入表头
    QStringList headers;
    for (int i = 0; i < reportTable->columnCount(); ++i) {
        headers << reportTable->horizontalHeaderItem(i)->text();
    }
    out << headers.join(",") << "\n";
    
    // 写入数据
    for (int row = 0; row < reportTable->rowCount(); ++row) {
        QStringList rowData;
        for (int col = 0; col < reportTable->columnCount(); ++col) {
            QTableWidgetItem *item = reportTable->item(row, col);
            rowData << (item ? item->text() : "");
        }
        out << rowData.join(",") << "\n";
    }
    
    file.close();
    QMessageBox::information(this, "成功", "报表导出成功: " + fileName);
}

void ReportDialog::generateMonthlyReport()
{
    if (!itemManager || !transactionManager) {
        QMessageBox::warning(this, "警告", "管理器未初始化");
        return;
    }
    
    QString year = getYear();
    QString month = getMonth();
    
    QStringList headers = {"物资名称", "作业区", "单位", "月度消耗数量", "累计消耗数量", "当前库存", "消耗率(%)"};
    QList<QStringList> data;
    
    // 获取所有物资的月度消耗数据
    QList<Item> items = itemManager->getAllItems();
    for (const Item &item : items) {
        int monthlyConsumption = 0;
        int totalConsumption = 0;
        
        // 从交易记录中获取月度消耗数据
        QList<Transaction> transactions = transactionManager->getTransactionsByItem(item.item_id);
        for (const Transaction &trans : transactions) {
            QDate transDate = QDate::fromString(trans.trans_date, "yyyy-MM-dd");
            if (transDate.isValid() && trans.trans_type == "领用") {
                // 累计消耗数量
                totalConsumption += trans.quantity;
                
                // 月度消耗数量
                if (transDate.year() == year.toInt() && transDate.month() == month.toInt()) {
                    monthlyConsumption += trans.quantity;
                }
            }
        }
        
        // 计算消耗率（基于当前库存）
        double consumptionRate = (item.current_stock > 0) ? (monthlyConsumption * 100.0 / item.current_stock) : 0.0;
        
        data << QStringList{
            item.item_name,
            item.area,
            item.unit,
            QString::number(monthlyConsumption),
            QString::number(totalConsumption),
            QString::number(item.current_stock),
            QString::number(consumptionRate, 'f', 1)
        };
    }
    
    displayReport(headers, data);
}

void ReportDialog::generateTeamReport()
{
    if (!transactionManager) {
        QMessageBox::warning(this, "警告", "交易管理器未初始化");
        return;
    }
    
    QString startDate = getStartDate();
    QString endDate = getEndDate();
    
    QStringList headers = {"班组名称", "领用物资", "领用数量", "领用日期", "领取时间", "备注"};
    QList<QStringList> data;
    
    QList<Transaction> transactions = transactionManager->getAllTransactions();
    for (const Transaction &trans : transactions) {
        if (trans.trans_type == "领用") {
            QDate transDate = QDate::fromString(trans.trans_date, "yyyy-MM-dd");
            QDate start = QDate::fromString(startDate, "yyyy-MM-dd");
            QDate end = QDate::fromString(endDate, "yyyy-MM-dd");
            
            if (transDate.isValid() && start.isValid() && end.isValid() && 
                transDate >= start && transDate <= end) {
                data << QStringList{
                    trans.operator_name,
                    trans.item_name,
                    QString::number(trans.quantity),
                    trans.trans_date,
                    trans.pickup_time,
                    trans.notes
                };
            }
        }
    }
    
    displayReport(headers, data);
}

void ReportDialog::generateLowStockReport()
{
    if (!itemManager) {
        QMessageBox::warning(this, "警告", "物资管理器未初始化");
        return;
    }
    
    QStringList headers = {"物资名称", "作业区", "箱号", "单位", "当前库存", "预警阈值", "库存状态", "建议补货量"};
    QList<QStringList> data;
    
    QList<Item> items = itemManager->getAllItems();
    for (const Item &item : items) {
        if (item.current_stock <= item.alert_threshold) {
            QString status = (item.current_stock == 0) ? "库存为零" : "库存不足";
            int suggestedQty = item.alert_threshold * 2; // 建议补货量为预警阈值的2倍
            
            data << QStringList{
                item.item_name,
                item.area,
                item.box_num,
                item.unit,
                QString::number(item.current_stock),
                QString::number(item.alert_threshold),
                status,
                QString::number(suggestedQty)
            };
        }
    }
    
    displayReport(headers, data);
}

void ReportDialog::generateTransactionReport()
{
    if (!transactionManager) {
        QMessageBox::warning(this, "警告", "交易管理器未初始化");
        return;
    }
    
    QString startDate = getStartDate();
    QString endDate = getEndDate();
    
    QStringList headers = {"交易ID", "日期", "操作类型", "物资名称", "作业区", "数量", "操作班组", "领取时间", "备注"};
    QList<QStringList> data;
    
    QList<Transaction> transactions = transactionManager->getAllTransactions();
    for (const Transaction &trans : transactions) {
        QDate transDate = QDate::fromString(trans.trans_date, "yyyy-MM-dd");
        QDate start = QDate::fromString(startDate, "yyyy-MM-dd");
        QDate end = QDate::fromString(endDate, "yyyy-MM-dd");
        
        if (transDate.isValid() && start.isValid() && end.isValid() && 
            transDate >= start && transDate <= end) {
            data << QStringList{
                QString::number(trans.trans_id),
                trans.trans_date,
                trans.trans_type,
                trans.item_name,
                trans.area,
                QString::number(trans.quantity),
                trans.operator_name,
                trans.pickup_time,
                trans.notes
            };
        }
    }
    
    displayReport(headers, data);
}

void ReportDialog::displayReport(const QStringList &headers, const QList<QStringList> &data)
{
    reportTable->clear();
    reportTable->setRowCount(data.size());
    reportTable->setColumnCount(headers.size());
    reportTable->setHorizontalHeaderLabels(headers);
    
    // 填充数据
    for (int row = 0; row < data.size(); ++row) {
        const QStringList &rowData = data[row];
        for (int col = 0; col < rowData.size() && col < headers.size(); ++col) {
            QTableWidgetItem *item = new QTableWidgetItem(rowData[col]);
            item->setTextAlignment(Qt::AlignCenter);
            reportTable->setItem(row, col, item);
        }
    }
    
    // 调整列宽
    reportTable->resizeColumnsToContents();
} 
