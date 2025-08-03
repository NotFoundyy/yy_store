#ifndef REPORTDIALOG_H
#define REPORTDIALOG_H

#include <QDialog>
#include <QTableWidget>
#include <QDateEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>

// 前向声明
class ItemManager;
class TransactionManager;
class TeamManager;

class ReportDialog : public QDialog
{
    Q_OBJECT

public:
    enum ReportType {
        MonthlyReport,
        TeamReport,
        LowStockReport,
        TransactionReport
    };

    explicit ReportDialog(ReportType type, QWidget *parent = nullptr);
    
    // 设置管理器
    void setManagers(ItemManager *itemMgr, TransactionManager *transMgr, TeamManager *teamMgr);
    
    // 获取参数
    QString getYear() const;
    QString getMonth() const;
    QString getStartDate() const;
    QString getEndDate() const;

private slots:
    void onGenerateReport();
    void onExportReport();

private:
    void setupUI();
    void setupMonthlyReportUI(QGridLayout *paramLayout);
    void setupDateRangeReportUI(QGridLayout *paramLayout);
    void setupLowStockReportUI(QGridLayout *paramLayout);
    void generateMonthlyReport();
    void generateTeamReport();
    void generateLowStockReport();
    void generateTransactionReport();
    void displayReport(const QStringList &headers, const QList<QStringList> &data);

private:
    ReportType m_type;
    
    // 管理器
    ItemManager *itemManager;
    TransactionManager *transactionManager;
    TeamManager *teamManager;
    
    // 参数控件
    QSpinBox *yearSpinBox;
    QSpinBox *monthSpinBox;
    QDateEdit *startDateEdit;
    QDateEdit *endDateEdit;
    
    // 报表显示
    QTableWidget *reportTable;
    
    // 按钮
    QPushButton *generateBtn;
    QPushButton *exportBtn;
    QPushButton *closeBtn;
};

#endif // REPORTDIALOG_H 