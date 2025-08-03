#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QTabWidget>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QMessageBox>
#include <QDateEdit>
#include <QSpinBox>
#include <QTextEdit>
#include <QMenu>
#include <QAction>
#include <QMenuBar>
#include <QStatusBar>
#include <QProgressBar>
#include <QTimer>
#include <QDateTime>

#include "database.h"
#include "itemmanager.h"
#include "transactionmanager.h"
#include "teammanager.h"
#include "reportmanager.h"
#include "configmanager.h"
#include "inputdialog.h"
#include "reportdialog.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // 物资管理
    void onAddItem();
    void onEditItem();
    void onDeleteItem();
    void onSearchItems();
    void onRefreshItems();
    void onItemSelectionChanged();

    // 出入库操作
    void onIssueItem();
    void onReplenishItem();
    void onEditTransaction();
    void onDeleteTransaction();
    void onRefreshTransactions();
    void onTransactionSelectionChanged();

    // 班组管理
    void onAddTeam();
    void onEditTeam();
    void onDeleteTeam();
    void onRefreshTeams();

    // 报表功能
    void onGenerateMonthlyReport();
    void onGenerateTeamReport();
    void onGenerateLowStockReport();
    void onGenerateTransactionReport();
    void onExportItems();
    void onExportTransactions();

    // 系统设置
    void onBackupDatabase();
    void onRestoreDatabase();
    void onSystemSettings();
    void onAbout();

    // 定时器
    void updateStatusBar();

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    // 管理器
    Database *database;
    ItemManager *itemManager;
    TransactionManager *transactionManager;
    TeamManager *teamManager;
    ReportManager *reportManager;
    ConfigManager *configManager;

    // UI组件
    QTabWidget *tabWidget;
    
    // 物资管理页面
    QWidget *itemsTab;
    QTableWidget *itemsTable;
    QLineEdit *itemSearchEdit;
    QPushButton *addItemBtn, *editItemBtn, *deleteItemBtn, *searchItemBtn, *refreshItemBtn;
    QPushButton *issueItemBtn, *replenishItemBtn;
    
    // 出入库操作页面
    QWidget *transactionsTab;
    QTableWidget *transactionsTable;
    QPushButton *editTransactionBtn, *deleteTransactionBtn, *refreshTransBtn;
    
    // 班组管理页面
    QWidget *teamsTab;
    QTableWidget *teamsTable;
    QPushButton *addTeamBtn, *editTeamBtn, *deleteTeamBtn, *refreshTeamBtn;
    
    // 报表页面
    QWidget *reportsTab;
    QTextEdit *reportTextEdit;
    QPushButton *monthlyReportBtn, *teamReportBtn, *lowStockReportBtn, *transactionReportBtn;
    QPushButton *exportItemsBtn, *exportTransBtn;
    
    // 状态栏
    QStatusBar *statusBarWidget;
    QLabel *statusLabel;
    QProgressBar *progressBar;
    QTimer *statusTimer;

    // 初始化函数
    void initializeUI();
    void initializeManagers();
    void setupMenuBar();
    void setupStatusBar();
    void setupItemsTab();
    void setupTransactionsTab();
    void setupTeamsTab();
    void setupReportsTab();
    
    // 数据刷新函数
    void refreshItemsTable();
    void refreshTransactionsTable();
    void refreshTeamsTable();
    
    // 工具函数
    void showError(const QString &message);
    void showInfo(const QString &message);
    void showWarning(const QString &message);
    int getSelectedItemId();
    int getSelectedTransactionId();
    int getSelectedTeamId();
    void addTestDataIfEmpty();
};

#endif // MAINWINDOW_H
