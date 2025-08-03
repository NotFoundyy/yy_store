#include "mainwindow.h"
#include <QInputDialog>
#include <QFileDialog>
#include <QStatusBar>
#include <QStandardPaths>
#include <QDir>
#include <QMessageBox>
#include <QDebug>
#include <QHeaderView>
#include <QResizeEvent>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent)
{
    
    // 初始化管理器
    initializeManagers();
    
    // 初始化UI
    initializeUI();
    
    // 刷新数据
    refreshItemsTable();
    refreshTransactionsTable();
    refreshTeamsTable();
    
    // 启动状态栏定时器
    statusTimer->start(1000);
}

MainWindow::~MainWindow()
{
}

void MainWindow::initializeManagers()
{
    database = new Database(this);
    if (!database->initializeDatabase()) {
        showError("数据库初始化失败");
        return;
    }
    
    itemManager = new ItemManager(this);
    transactionManager = new TransactionManager(this);
    teamManager = new TeamManager(this);
    reportManager = new ReportManager(this);
    configManager = new ConfigManager(this);
    
    // 设置默认配置
    configManager->setDefaultConfigs();
    
    // 添加一些测试数据（如果数据库为空）
    addTestDataIfEmpty();
}

void MainWindow::initializeUI()
{
    setWindowTitle(configManager->getSystemName() + " v" + configManager->getSystemVersion());
    
    // 设置窗口尺寸和调整策略
    resize(1400, 900);
    setMinimumSize(1200, 700);  // 设置最小尺寸
    setMaximumSize(1920, 1080); // 设置最大尺寸
    
    // 设置窗口调整策略，确保等比例缩放
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    
    // 设置窗口图标和样式
    setWindowIcon(QIcon(":/icons/app.ico"));
    setStyleSheet(R"(
        QMainWindow {
            background-color: #f5f5f5;
        }
        QTabWidget::pane {
            border: 1px solid #d0d0d0;
            background-color: white;
            border-radius: 8px;
        }
        QTabWidget::tab-bar {
            alignment: center;
        }
        QTabBar::tab {
            background-color: #e8e8e8;
            color: #333333;
            padding: 12px 24px;
            margin: 2px;
            border: 1px solid #d0d0d0;
            border-bottom: none;
            border-top-left-radius: 6px;
            border-top-right-radius: 6px;
            font-weight: bold;
            min-width: 120px;
        }
        QTabBar::tab:selected {
            background-color: #4a90e2;
            color: white;
            border-color: #4a90e2;
        }
        QTabBar::tab:hover:!selected {
            background-color: #d0e3ff;
            color: #333333;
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
        QPushButton {
            background-color: #4a90e2;
            color: white;
            border: none;
            padding: 10px 20px;
            border-radius: 6px;
            font-weight: bold;
            min-width: 80px;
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
        QLineEdit {
            padding: 8px 12px;
            border: 2px solid #e0e0e0;
            border-radius: 6px;
            background-color: white;
            font-size: 14px;
        }
        QLineEdit:focus {
            border-color: #4a90e2;
        }
        QLabel {
            color: #333333;
            font-weight: bold;
        }
        QGroupBox {
            font-weight: bold;
            border: 2px solid #d0d0d0;
            border-radius: 8px;
            margin-top: 10px;
            padding-top: 10px;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 8px 0 8px;
            color: #4a90e2;
        }
        QStatusBar {
            background-color: #f8f9fa;
            color: #333333;
            border-top: 1px solid #d0d0d0;
        }
        QMenuBar {
            background-color: #4a90e2;
            color: white;
            border: none;
        }
        QMenuBar::item {
            background-color: transparent;
            padding: 8px 12px;
        }
        QMenuBar::item:selected {
            background-color: #357abd;
        }
        QMenu {
            background-color: white;
            border: 1px solid #d0d0d0;
            border-radius: 6px;
        }
        QMenu::item {
            padding: 8px 20px;
        }
        QMenu::item:selected {
            background-color: #4a90e2;
            color: white;
        }
    )");
    
    // 设置菜单栏
    setupMenuBar();
    
    // 设置状态栏
    setupStatusBar();
    
    // 创建标签页
    tabWidget = new QTabWidget(this);
    setCentralWidget(tabWidget);
    
    // 设置各个标签页
    setupItemsTab();
    setupTransactionsTab();
    setupTeamsTab();
    setupReportsTab();
}

void MainWindow::setupMenuBar()
{
    QMenuBar *menuBar = this->menuBar();
    
    // 文件菜单
    QMenu *fileMenu = menuBar->addMenu("文件(&F)");
    QAction *backupAction = fileMenu->addAction("数据库备份(&B)");
    QAction *restoreAction = fileMenu->addAction("数据库恢复(&R)");
    fileMenu->addSeparator();
    QAction *exitAction = fileMenu->addAction("退出(&X)");
    
    connect(backupAction, &QAction::triggered, this, &MainWindow::onBackupDatabase);
    connect(restoreAction, &QAction::triggered, this, &MainWindow::onRestoreDatabase);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
    
    // 工具菜单
    QMenu *toolsMenu = menuBar->addMenu("工具(&T)");
    QAction *settingsAction = toolsMenu->addAction("系统设置(&S)");
    
    connect(settingsAction, &QAction::triggered, this, &MainWindow::onSystemSettings);
    
    // 帮助菜单
    QMenu *helpMenu = menuBar->addMenu("帮助(&H)");
    QAction *aboutAction = helpMenu->addAction("关于(&A)");
    
    connect(aboutAction, &QAction::triggered, this, &MainWindow::onAbout);
}

void MainWindow::setupStatusBar()
{
    statusBarWidget = this->statusBar();
    statusLabel = new QLabel("就绪");
    progressBar = new QProgressBar();
    progressBar->setVisible(false);
    
    statusBarWidget->addWidget(statusLabel);
    statusBarWidget->addPermanentWidget(progressBar);
    
    statusTimer = new QTimer(this);
    connect(statusTimer, &QTimer::timeout, this, &MainWindow::updateStatusBar);
}

void MainWindow::setupItemsTab()
{
    itemsTab = new QWidget();
    tabWidget->addTab(itemsTab, "📦 物资管理");
    
    QVBoxLayout *mainLayout = new QVBoxLayout(itemsTab);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    
    // 搜索区域 - 使用GroupBox包装
    QGroupBox *searchGroup = new QGroupBox("🔍 搜索物资");
    QHBoxLayout *searchLayout = new QHBoxLayout(searchGroup);
    searchLayout->setSpacing(10);
    
    QLabel *searchLabel = new QLabel("关键词:");
    searchLabel->setMinimumWidth(60);
    searchLayout->addWidget(searchLabel);
    
    itemSearchEdit = new QLineEdit();
    itemSearchEdit->setPlaceholderText("输入物资名称、作业区或箱号进行搜索...");
    itemSearchEdit->setMinimumHeight(35);
    searchLayout->addWidget(itemSearchEdit);
    
    searchItemBtn = new QPushButton("🔍 搜索");
    searchItemBtn->setMinimumHeight(35);
    searchLayout->addWidget(searchItemBtn);
    
    refreshItemBtn = new QPushButton("🔄 刷新");
    refreshItemBtn->setMinimumHeight(35);
    searchLayout->addWidget(refreshItemBtn);
    
    mainLayout->addWidget(searchGroup);
    
    // 操作按钮区域 - 使用GroupBox包装
    QGroupBox *actionGroup = new QGroupBox("⚙️ 操作面板");
    QHBoxLayout *buttonLayout = new QHBoxLayout(actionGroup);
    buttonLayout->setSpacing(10);
    
    addItemBtn = new QPushButton("➕ 添加物资");
    addItemBtn->setMinimumHeight(40);
    addItemBtn->setStyleSheet("QPushButton { background-color: #28a745; } QPushButton:hover { background-color: #218838; }");
    
    editItemBtn = new QPushButton("✏️ 编辑物资");
    editItemBtn->setMinimumHeight(40);
    editItemBtn->setStyleSheet("QPushButton { background-color: #ffc107; color: #212529; } QPushButton:hover { background-color: #e0a800; }");
    
    deleteItemBtn = new QPushButton("🗑️ 删除物资");
    deleteItemBtn->setMinimumHeight(40);
    deleteItemBtn->setStyleSheet("QPushButton { background-color: #dc3545; } QPushButton:hover { background-color: #c82333; }");
    
    issueItemBtn = new QPushButton("📤 物资领用");
    issueItemBtn->setMinimumHeight(40);
    issueItemBtn->setStyleSheet("QPushButton { background-color: #17a2b8; } QPushButton:hover { background-color: #138496; }");
    
    replenishItemBtn = new QPushButton("📥 库存补充");
    replenishItemBtn->setMinimumHeight(40);
    replenishItemBtn->setStyleSheet("QPushButton { background-color: #6f42c1; } QPushButton:hover { background-color: #5a32a3; }");
    
    buttonLayout->addWidget(addItemBtn);
    buttonLayout->addWidget(editItemBtn);
    buttonLayout->addWidget(deleteItemBtn);
    buttonLayout->addWidget(issueItemBtn);
    buttonLayout->addWidget(replenishItemBtn);
    buttonLayout->addStretch();
    
    mainLayout->addWidget(actionGroup);
    
    // 表格区域 - 使用GroupBox包装
    QGroupBox *tableGroup = new QGroupBox("📊 物资列表");
    QVBoxLayout *tableLayout = new QVBoxLayout(tableGroup);
    
    itemsTable = new QTableWidget();
    itemsTable->setColumnCount(8);
    itemsTable->setHorizontalHeaderLabels({"ID", "作业区", "箱号", "物品名称", "单位", "初始数量", "当前库存", "预警阈值"});
    itemsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    itemsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    itemsTable->setAlternatingRowColors(true);
    itemsTable->setSortingEnabled(true);
    itemsTable->horizontalHeader()->setStretchLastSection(true);
    itemsTable->verticalHeader()->setVisible(false);
    
    // 设置表格的尺寸策略，使其能够随窗口缩放
    itemsTable->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    
    tableLayout->addWidget(itemsTable);
    mainLayout->addWidget(tableGroup);
    
    // 连接信号
    connect(addItemBtn, &QPushButton::clicked, this, &MainWindow::onAddItem);
    connect(editItemBtn, &QPushButton::clicked, this, &MainWindow::onEditItem);
    connect(deleteItemBtn, &QPushButton::clicked, this, &MainWindow::onDeleteItem);
    connect(issueItemBtn, &QPushButton::clicked, this, &MainWindow::onIssueItem);
    connect(replenishItemBtn, &QPushButton::clicked, this, &MainWindow::onReplenishItem);
    connect(searchItemBtn, &QPushButton::clicked, this, &MainWindow::onSearchItems);
    connect(refreshItemBtn, &QPushButton::clicked, this, &MainWindow::onRefreshItems);
    connect(itemsTable, &QTableWidget::itemSelectionChanged, this, &MainWindow::onItemSelectionChanged);
    connect(itemSearchEdit, &QLineEdit::returnPressed, this, &MainWindow::onSearchItems);
}

void MainWindow::setupTransactionsTab()
{
    transactionsTab = new QWidget();
    tabWidget->addTab(transactionsTab, "📋 出入库操作");
    
    QVBoxLayout *mainLayout = new QVBoxLayout(transactionsTab);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    
    // 操作按钮区域
    QGroupBox *actionGroup = new QGroupBox("⚙️ 操作面板");
    QHBoxLayout *buttonLayout = new QHBoxLayout(actionGroup);
    buttonLayout->setSpacing(10);
    
    editTransactionBtn = new QPushButton("✏️ 修改记录");
    editTransactionBtn->setMinimumHeight(40);
    editTransactionBtn->setStyleSheet("QPushButton { background-color: #ffc107; color: #212529; } QPushButton:hover { background-color: #e0a800; }");
    
    deleteTransactionBtn = new QPushButton("🗑️ 删除记录");
    deleteTransactionBtn->setMinimumHeight(40);
    deleteTransactionBtn->setStyleSheet("QPushButton { background-color: #dc3545; } QPushButton:hover { background-color: #c82333; }");
    
    refreshTransBtn = new QPushButton("🔄 刷新");
    refreshTransBtn->setMinimumHeight(40);
    
    buttonLayout->addWidget(editTransactionBtn);
    buttonLayout->addWidget(deleteTransactionBtn);
    buttonLayout->addWidget(refreshTransBtn);
    buttonLayout->addStretch();
    
    mainLayout->addWidget(actionGroup);
    
    // 表格区域
    QGroupBox *tableGroup = new QGroupBox("📊 交易记录");
    QVBoxLayout *tableLayout = new QVBoxLayout(tableGroup);
    
    transactionsTable = new QTableWidget();
    transactionsTable->setColumnCount(8);
    transactionsTable->setHorizontalHeaderLabels({"ID", "日期", "操作类型", "物资名称", "作业区", "数量", "操作班组", "领取时间"});
    transactionsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    transactionsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    transactionsTable->setAlternatingRowColors(true);
    transactionsTable->setSortingEnabled(true);
    transactionsTable->horizontalHeader()->setStretchLastSection(true);
    transactionsTable->verticalHeader()->setVisible(false);
    
    // 设置表格的尺寸策略，使其能够随窗口缩放
    transactionsTable->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    
    tableLayout->addWidget(transactionsTable);
    mainLayout->addWidget(tableGroup);
    
    // 连接信号
    connect(editTransactionBtn, &QPushButton::clicked, this, &MainWindow::onEditTransaction);
    connect(deleteTransactionBtn, &QPushButton::clicked, this, &MainWindow::onDeleteTransaction);
    connect(refreshTransBtn, &QPushButton::clicked, this, &MainWindow::onRefreshTransactions);
    connect(transactionsTable, &QTableWidget::itemSelectionChanged, this, &MainWindow::onTransactionSelectionChanged);
}

void MainWindow::setupTeamsTab()
{
    teamsTab = new QWidget();
    tabWidget->addTab(teamsTab, "👥 班组管理");
    
    QVBoxLayout *mainLayout = new QVBoxLayout(teamsTab);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    
    // 操作按钮区域
    QGroupBox *actionGroup = new QGroupBox("⚙️ 操作面板");
    QHBoxLayout *buttonLayout = new QHBoxLayout(actionGroup);
    buttonLayout->setSpacing(10);
    
    addTeamBtn = new QPushButton("➕ 添加班组");
    addTeamBtn->setMinimumHeight(40);
    addTeamBtn->setStyleSheet("QPushButton { background-color: #28a745; } QPushButton:hover { background-color: #218838; }");
    
    editTeamBtn = new QPushButton("✏️ 编辑班组");
    editTeamBtn->setMinimumHeight(40);
    editTeamBtn->setStyleSheet("QPushButton { background-color: #ffc107; color: #212529; } QPushButton:hover { background-color: #e0a800; }");
    
    deleteTeamBtn = new QPushButton("🗑️ 删除班组");
    deleteTeamBtn->setMinimumHeight(40);
    deleteTeamBtn->setStyleSheet("QPushButton { background-color: #dc3545; } QPushButton:hover { background-color: #c82333; }");
    
    refreshTeamBtn = new QPushButton("🔄 刷新");
    refreshTeamBtn->setMinimumHeight(40);
    
    buttonLayout->addWidget(addTeamBtn);
    buttonLayout->addWidget(editTeamBtn);
    buttonLayout->addWidget(deleteTeamBtn);
    buttonLayout->addWidget(refreshTeamBtn);
    buttonLayout->addStretch();
    
    mainLayout->addWidget(actionGroup);
    
    // 表格区域
    QGroupBox *tableGroup = new QGroupBox("📊 班组列表");
    QVBoxLayout *tableLayout = new QVBoxLayout(tableGroup);
    
    teamsTable = new QTableWidget();
    teamsTable->setColumnCount(2);
    teamsTable->setHorizontalHeaderLabels({"ID", "班组名称"});
    teamsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    teamsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    teamsTable->setAlternatingRowColors(true);
    teamsTable->setSortingEnabled(true);
    teamsTable->horizontalHeader()->setStretchLastSection(true);
    teamsTable->verticalHeader()->setVisible(false);
    
    // 设置表格的尺寸策略，使其能够随窗口缩放
    teamsTable->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    
    tableLayout->addWidget(teamsTable);
    mainLayout->addWidget(tableGroup);
    
    // 连接信号
    connect(addTeamBtn, &QPushButton::clicked, this, &MainWindow::onAddTeam);
    connect(editTeamBtn, &QPushButton::clicked, this, &MainWindow::onEditTeam);
    connect(deleteTeamBtn, &QPushButton::clicked, this, &MainWindow::onDeleteTeam);
    connect(refreshTeamBtn, &QPushButton::clicked, this, &MainWindow::onRefreshTeams);
}

void MainWindow::setupReportsTab()
{
    reportsTab = new QWidget();
    tabWidget->addTab(reportsTab, "📊 报表统计");
    
    QVBoxLayout *mainLayout = new QVBoxLayout(reportsTab);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    
    // 创建左右分栏布局
    QHBoxLayout *contentLayout = new QHBoxLayout();
    contentLayout->setSpacing(20);
    
    // 左侧控制面板
    QVBoxLayout *leftPanel = new QVBoxLayout();
    leftPanel->setSpacing(15);
    
    // 设置左侧面板的尺寸策略
    QWidget *leftWidget = new QWidget();
    leftWidget->setLayout(leftPanel);
    leftWidget->setMaximumWidth(400);  // 限制左侧面板最大宽度
    leftWidget->setMinimumWidth(300);  // 设置左侧面板最小宽度
    
    // 报表生成区域
    QGroupBox *reportGroup = new QGroupBox("📈 报表生成");
    QGridLayout *reportLayout = new QGridLayout(reportGroup);
    reportLayout->setSpacing(10);
    
    monthlyReportBtn = new QPushButton("📅 月度消耗报表");
    monthlyReportBtn->setMinimumHeight(45);
    monthlyReportBtn->setStyleSheet("QPushButton { background-color: #17a2b8; } QPushButton:hover { background-color: #138496; }");
    
    teamReportBtn = new QPushButton("👥 班组领用报表");
    teamReportBtn->setMinimumHeight(45);
    teamReportBtn->setStyleSheet("QPushButton { background-color: #28a745; } QPushButton:hover { background-color: #218838; }");
    
    lowStockReportBtn = new QPushButton("⚠️ 库存预警报表");
    lowStockReportBtn->setMinimumHeight(45);
    lowStockReportBtn->setStyleSheet("QPushButton { background-color: #ffc107; color: #212529; } QPushButton:hover { background-color: #e0a800; }");
    
    transactionReportBtn = new QPushButton("📋 交易流水报表");
    transactionReportBtn->setMinimumHeight(45);
    transactionReportBtn->setStyleSheet("QPushButton { background-color: #6f42c1; } QPushButton:hover { background-color: #5a32a3; }");
    
    reportLayout->addWidget(monthlyReportBtn, 0, 0);
    reportLayout->addWidget(teamReportBtn, 0, 1);
    reportLayout->addWidget(lowStockReportBtn, 1, 0);
    reportLayout->addWidget(transactionReportBtn, 1, 1);
    
    leftPanel->addWidget(reportGroup);
    
    // 数据导出区域
    QGroupBox *exportGroup = new QGroupBox("📤 数据导出");
    QVBoxLayout *exportLayout = new QVBoxLayout(exportGroup);
    exportLayout->setSpacing(10);
    
    exportItemsBtn = new QPushButton("📦 导出物资清单");
    exportItemsBtn->setMinimumHeight(40);
    exportItemsBtn->setStyleSheet("QPushButton { background-color: #fd7e14; } QPushButton:hover { background-color: #e8690b; }");
    
    exportTransBtn = new QPushButton("📄 导出交易记录");
    exportTransBtn->setMinimumHeight(40);
    exportTransBtn->setStyleSheet("QPushButton { background-color: #20c997; } QPushButton:hover { background-color: #1ea085; }");
    
    exportLayout->addWidget(exportItemsBtn);
    exportLayout->addWidget(exportTransBtn);
    
    leftPanel->addWidget(exportGroup);
    leftPanel->addStretch();
    
    // 右侧报表显示区域
    QGroupBox *displayGroup = new QGroupBox("📊 报表内容");
    QVBoxLayout *displayLayout = new QVBoxLayout(displayGroup);
    
    reportTextEdit = new QTextEdit();
    reportTextEdit->setReadOnly(true);
    reportTextEdit->setStyleSheet(R"(
        QTextEdit {
            background-color: #f8f9fa;
            border: 1px solid #dee2e6;
            border-radius: 6px;
            padding: 10px;
            font-family: 'Consolas', 'Monaco', monospace;
            font-size: 12px;
        }
    )");
    
    // 设置文本编辑器的尺寸策略
    reportTextEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    displayLayout->addWidget(reportTextEdit);
    
    // 添加布局到主布局
    contentLayout->addWidget(leftWidget, 1);
    contentLayout->addWidget(displayGroup, 2);
    
    mainLayout->addLayout(contentLayout);
    
    // 连接信号
    connect(monthlyReportBtn, &QPushButton::clicked, this, &MainWindow::onGenerateMonthlyReport);
    connect(teamReportBtn, &QPushButton::clicked, this, &MainWindow::onGenerateTeamReport);
    connect(lowStockReportBtn, &QPushButton::clicked, this, &MainWindow::onGenerateLowStockReport);
    connect(transactionReportBtn, &QPushButton::clicked, this, &MainWindow::onGenerateTransactionReport);
    connect(exportItemsBtn, &QPushButton::clicked, this, &MainWindow::onExportItems);
    connect(exportTransBtn, &QPushButton::clicked, this, &MainWindow::onExportTransactions);
}

void MainWindow::refreshItemsTable()
{
    itemsTable->setRowCount(0);
    QList<Item> items = itemManager->getAllItems();
    
    qDebug() << "获取到物资数量:" << items.size();
    
    itemsTable->setRowCount(items.size());
    for (int i = 0; i < items.size(); ++i) {
        const Item &item = items[i];
        itemsTable->setItem(i, 0, new QTableWidgetItem(QString::number(item.item_id)));
        itemsTable->setItem(i, 1, new QTableWidgetItem(item.area));
        itemsTable->setItem(i, 2, new QTableWidgetItem(item.box_num));
        itemsTable->setItem(i, 3, new QTableWidgetItem(item.item_name));
        itemsTable->setItem(i, 4, new QTableWidgetItem(item.unit));
        itemsTable->setItem(i, 5, new QTableWidgetItem(QString::number(item.initial_qty)));
        itemsTable->setItem(i, 6, new QTableWidgetItem(QString::number(item.current_stock)));
        itemsTable->setItem(i, 7, new QTableWidgetItem(QString::number(item.alert_threshold)));
    }
    
    statusLabel->setText(QString("物资总数: %1").arg(items.size()));
}

void MainWindow::refreshTransactionsTable()
{
    transactionsTable->setRowCount(0);
    QList<Transaction> transactions = transactionManager->getAllTransactions();
    
    transactionsTable->setRowCount(transactions.size());
    for (int i = 0; i < transactions.size(); ++i) {
        const Transaction &trans = transactions[i];
        transactionsTable->setItem(i, 0, new QTableWidgetItem(QString::number(trans.trans_id)));
        transactionsTable->setItem(i, 1, new QTableWidgetItem(trans.trans_date));
        transactionsTable->setItem(i, 2, new QTableWidgetItem(trans.trans_type));
        transactionsTable->setItem(i, 3, new QTableWidgetItem(trans.item_name));
        transactionsTable->setItem(i, 4, new QTableWidgetItem(trans.area));
        transactionsTable->setItem(i, 5, new QTableWidgetItem(QString::number(trans.quantity)));
        transactionsTable->setItem(i, 6, new QTableWidgetItem(trans.operator_name));
        transactionsTable->setItem(i, 7, new QTableWidgetItem(trans.pickup_time));
    }
}

void MainWindow::refreshTeamsTable()
{
    teamsTable->setRowCount(0);
    QList<Team> teams = teamManager->getAllTeams();
    
    teamsTable->setRowCount(teams.size());
    for (int i = 0; i < teams.size(); ++i) {
        const Team &team = teams[i];
        teamsTable->setItem(i, 0, new QTableWidgetItem(QString::number(team.team_id)));
        teamsTable->setItem(i, 1, new QTableWidgetItem(team.team_name));
    }
}

// 物资管理槽函数
void MainWindow::onAddItem()
{
    InputDialog dialog(InputDialog::AddItem, this);
    if (dialog.exec() == QDialog::Accepted) {
        Item item;
        item.area = dialog.getArea();
        item.box_num = dialog.getBoxNum();
        item.item_name = dialog.getItemName();
        item.unit = dialog.getUnit();
        item.initial_qty = dialog.getInitialQty();
        item.initial_date = QDate::currentDate().toString("yyyy-MM-dd");
        item.current_stock = dialog.getInitialQty();
        item.alert_threshold = dialog.getAlertThreshold();
        
        if (itemManager->addItem(item)) {
            showInfo("物资添加成功");
            refreshItemsTable();
        }
    }
}

void MainWindow::onEditItem()
{
    int itemId = getSelectedItemId();
    if (itemId == -1) {
        showWarning("请选择要编辑的物资");
        return;
    }
    
    Item item = itemManager->getItem(itemId);
    if (item.item_id == 0) {
        showError("获取物资信息失败");
        return;
    }
    
    InputDialog dialog(InputDialog::EditItem, this);
    dialog.setArea(item.area);
    dialog.setBoxNum(item.box_num);
    dialog.setItemName(item.item_name);
    dialog.setUnit(item.unit);
    dialog.setInitialQty(item.initial_qty);
    dialog.setCurrentStock(item.current_stock);
    dialog.setAlertThreshold(item.alert_threshold);
    
    if (dialog.exec() == QDialog::Accepted) {
        item.area = dialog.getArea();
        item.box_num = dialog.getBoxNum();
        item.item_name = dialog.getItemName();
        item.unit = dialog.getUnit();
        item.current_stock = dialog.getCurrentStock();
        item.alert_threshold = dialog.getAlertThreshold();
        
        if (itemManager->updateItem(item)) {
            showInfo("物资更新成功");
            refreshItemsTable();
        }
    }
}

void MainWindow::onDeleteItem()
{
    int itemId = getSelectedItemId();
    if (itemId == -1) {
        showWarning("请选择要删除的物资");
        return;
    }
    
    QMessageBox::StandardButton reply = QMessageBox::question(this, "确认删除", 
        "确定要删除这个物资吗？此操作不可恢复。", 
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        if (itemManager->deleteItem(itemId)) {
            showInfo("物资删除成功");
            refreshItemsTable();
        }
    }
}

void MainWindow::onSearchItems()
{
    QString keyword = itemSearchEdit->text().trimmed();
    if (keyword.isEmpty()) {
        refreshItemsTable();
        statusLabel->setText("显示所有物资");
        return;
    }
    
    qDebug() << "开始搜索物资，关键词:" << keyword;
    
    itemsTable->setRowCount(0);
    QList<Item> items = itemManager->searchItems(keyword);
    
    qDebug() << "搜索完成，找到" << items.size() << "条记录";
    
    itemsTable->setRowCount(items.size());
    for (int i = 0; i < items.size(); ++i) {
        const Item &item = items[i];
        itemsTable->setItem(i, 0, new QTableWidgetItem(QString::number(item.item_id)));
        itemsTable->setItem(i, 1, new QTableWidgetItem(item.area));
        itemsTable->setItem(i, 2, new QTableWidgetItem(item.box_num));
        itemsTable->setItem(i, 3, new QTableWidgetItem(item.item_name));
        itemsTable->setItem(i, 4, new QTableWidgetItem(item.unit));
        itemsTable->setItem(i, 5, new QTableWidgetItem(QString::number(item.initial_qty)));
        itemsTable->setItem(i, 6, new QTableWidgetItem(QString::number(item.current_stock)));
        itemsTable->setItem(i, 7, new QTableWidgetItem(QString::number(item.alert_threshold)));
    }
    
    if (items.isEmpty()) {
        statusLabel->setText(QString("未找到包含 '%1' 的物资").arg(keyword));
        showWarning(QString("未找到包含 '%1' 的物资，请尝试其他关键词").arg(keyword));
    } else {
        statusLabel->setText(QString("搜索结果: 找到 %1 条包含 '%2' 的记录").arg(items.size()).arg(keyword));
    }
}

void MainWindow::onRefreshItems()
{
    refreshItemsTable();
}

void MainWindow::onItemSelectionChanged()
{
    bool hasSelection = !itemsTable->selectedItems().isEmpty();
    editItemBtn->setEnabled(hasSelection);
    deleteItemBtn->setEnabled(hasSelection);
}

// 出入库操作槽函数
void MainWindow::onIssueItem()
{
    int itemId = getSelectedItemId();
    if (itemId == -1) {
        showWarning("请选择要领用的物资");
        return;
    }
    
    Item item = itemManager->getItem(itemId);
    if (item.item_id == 0) {
        showError("获取物资信息失败");
        return;
    }
    
    QStringList teams = teamManager->getTeamNames();
    if (teams.isEmpty()) {
        showError("没有可用的班组，请先添加班组");
        return;
    }
    
    InputDialog dialog(InputDialog::IssueItem, this);
    dialog.setQuantity(1);
    dialog.setAvailableTeams(teams);
    dialog.setNotes("");
    
    if (dialog.exec() == QDialog::Accepted) {
        int quantity = dialog.getQuantity();
        QString team = dialog.getSelectedTeam();
        QString pickupTime = dialog.getPickupTime();
        QString notes = dialog.getNotes();
        
        if (quantity > item.current_stock) {
            showError("领用数量不能超过当前库存");
            return;
        }
        
        // 创建交易记录，包含领取时间
        Transaction trans;
        trans.item_id = itemId;
        trans.trans_type = "领用";
        trans.quantity = quantity;
        trans.operator_name = team;
        trans.trans_date = QDate::currentDate().toString("yyyy-MM-dd");
        trans.pickup_time = pickupTime;
        trans.notes = notes;
        
        if (transactionManager->addTransaction(trans)) {
            showInfo("物资领用成功");
            refreshItemsTable();
            refreshTransactionsTable();
        }
    }
}

void MainWindow::onReplenishItem()
{
    int itemId = getSelectedItemId();
    if (itemId == -1) {
        showWarning("请选择要补充的物资");
        return;
    }
    
    QStringList teams = teamManager->getTeamNames();
    if (teams.isEmpty()) {
        showError("没有可用的班组，请先添加班组");
        return;
    }
    
    InputDialog dialog(InputDialog::ReplenishItem, this);
    dialog.setQuantity(1);
    dialog.setAvailableTeams(teams);
    dialog.setNotes("");
    
    if (dialog.exec() == QDialog::Accepted) {
        int quantity = dialog.getQuantity();
        QString team = dialog.getSelectedTeam();
        QString notes = dialog.getNotes();
        
        if (transactionManager->replenishItem(itemId, quantity, team, notes)) {
            showInfo("库存补充成功");
            refreshItemsTable();
            refreshTransactionsTable();
        }
    }
}

void MainWindow::onEditTransaction()
{
    int transId = getSelectedTransactionId();
    if (transId == -1) {
        showWarning("请先选择要编辑的交易记录");
        return;
    }
    
    Transaction trans = transactionManager->getTransaction(transId);
    if (trans.trans_id == 0) {
        showError("获取交易记录失败");
        return;
    }
    
    // 获取可用的物资和班组列表
    QList<Item> items = itemManager->getAllItems();
    QStringList itemNames;
    for (const Item &item : items) {
        itemNames << QString("%1 (%2)").arg(item.item_name).arg(item.area);
    }
    
    QList<Team> teams = teamManager->getAllTeams();
    QStringList teamNames;
    for (const Team &team : teams) {
        teamNames << team.team_name;
    }
    
    InputDialog dialog(InputDialog::EditTransaction, this);
    dialog.setAvailableItems(itemNames);
    dialog.setAvailableTeams(teamNames);
    dialog.setTransactionType(trans.trans_type);
    dialog.setTransactionDate(trans.trans_date);
    dialog.setQuantity(trans.quantity);
    dialog.setSelectedTeam(trans.operator_name);
    dialog.setPickupTime(trans.pickup_time);
    dialog.setNotes(trans.notes);
    
    if (dialog.exec() == QDialog::Accepted) {
        // 更新交易记录
        trans.trans_type = dialog.getTransactionType();
        trans.trans_date = dialog.getTransactionDate();
        trans.quantity = dialog.getQuantity();
        trans.operator_name = dialog.getSelectedTeam();
        trans.pickup_time = dialog.getPickupTime();
        trans.notes = dialog.getNotes();
        
        // 如果操作类型不是"领用"，清空领取时间
        if (trans.trans_type != "领用") {
            trans.pickup_time = "";
        }
        
        if (transactionManager->updateTransaction(trans)) {
            showInfo("交易记录修改成功");
            refreshTransactionsTable();
        } else {
            showError("交易记录修改失败");
        }
    }
}

void MainWindow::onDeleteTransaction()
{
    int transId = getSelectedTransactionId();
    if (transId == -1) {
        showWarning("请先选择要删除的交易记录");
        return;
    }
    
    QMessageBox::StandardButton reply = QMessageBox::question(this, "确认删除", 
        "确定要删除这条交易记录吗？此操作不可恢复。", 
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        if (transactionManager->deleteTransaction(transId)) {
            showInfo("交易记录删除成功");
            refreshTransactionsTable();
        } else {
            showError("交易记录删除失败");
        }
    }
}

void MainWindow::onRefreshTransactions()
{
    refreshTransactionsTable();
}

void MainWindow::onTransactionSelectionChanged()
{
    bool hasSelection = !transactionsTable->selectedItems().isEmpty();
    // 可以在这里添加其他按钮的启用/禁用逻辑
}

// 班组管理槽函数
void MainWindow::onAddTeam()
{
    InputDialog dialog(InputDialog::AddTeam, this);
    if (dialog.exec() == QDialog::Accepted) {
        QString teamName = dialog.getTeamName();
        if (!teamName.isEmpty()) {
            if (teamManager->addTeam(teamName)) {
                showInfo("班组添加成功");
                refreshTeamsTable();
            }
        }
    }
}

void MainWindow::onEditTeam()
{
    int teamId = getSelectedTeamId();
    if (teamId == -1) {
        showWarning("请选择要编辑的班组");
        return;
    }
    
    Team team = teamManager->getTeam(teamId);
    if (team.team_id == 0) {
        showError("获取班组信息失败");
        return;
    }
    
    InputDialog dialog(InputDialog::EditTeam, this);
    dialog.setTeamName(team.team_name);
    
    if (dialog.exec() == QDialog::Accepted) {
        QString teamName = dialog.getTeamName();
        if (!teamName.isEmpty()) {
            if (teamManager->updateTeam(teamId, teamName)) {
                showInfo("班组更新成功");
                refreshTeamsTable();
            }
        }
    }
}

void MainWindow::onDeleteTeam()
{
    int teamId = getSelectedTeamId();
    if (teamId == -1) {
        showWarning("请选择要删除的班组");
        return;
    }
    
    QMessageBox::StandardButton reply = QMessageBox::question(this, "确认删除", 
        "确定要删除这个班组吗？此操作不可恢复。", 
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        if (teamManager->deleteTeam(teamId)) {
            showInfo("班组删除成功");
            refreshTeamsTable();
        }
    }
}

void MainWindow::onRefreshTeams()
{
    refreshTeamsTable();
}

// 报表功能槽函数
void MainWindow::onGenerateMonthlyReport()
{
    ReportDialog dialog(ReportDialog::MonthlyReport, this);
    dialog.setManagers(itemManager, transactionManager, teamManager);
    dialog.exec();
}

void MainWindow::onGenerateTeamReport()
{
    ReportDialog dialog(ReportDialog::TeamReport, this);
    dialog.setManagers(itemManager, transactionManager, teamManager);
    dialog.exec();
}

void MainWindow::onGenerateLowStockReport()
{
    ReportDialog dialog(ReportDialog::LowStockReport, this);
    dialog.setManagers(itemManager, transactionManager, teamManager);
    dialog.exec();
}

void MainWindow::onGenerateTransactionReport()
{
    ReportDialog dialog(ReportDialog::TransactionReport, this);
    dialog.setManagers(itemManager, transactionManager, teamManager);
    dialog.exec();
}

void MainWindow::onExportItems()
{
    if (reportManager->exportItemsToCSV()) {
        showInfo("物资清单导出成功");
    }
}

void MainWindow::onExportTransactions()
{
    QDate startDate = QDate::currentDate().addDays(-30);
    QDate endDate = QDate::currentDate();
    
    // 简单的日期输入对话框
    bool ok;
    QString startDateStr = QInputDialog::getText(this, "选择开始日期", "开始日期 (YYYY-MM-DD):", 
        QLineEdit::Normal, startDate.toString("yyyy-MM-dd"), &ok);
    if (!ok) return;
    startDate = QDate::fromString(startDateStr, "yyyy-MM-dd");
    if (!startDate.isValid()) {
        showError("开始日期格式错误");
        return;
    }
    
    QString endDateStr = QInputDialog::getText(this, "选择结束日期", "结束日期 (YYYY-MM-DD):", 
        QLineEdit::Normal, endDate.toString("yyyy-MM-dd"), &ok);
    if (!ok) return;
    endDate = QDate::fromString(endDateStr, "yyyy-MM-dd");
    if (!endDate.isValid()) {
        showError("结束日期格式错误");
        return;
    }
    
    if (reportManager->exportTransactionsToCSV(startDate.toString("yyyy-MM-dd"), 
                                              endDate.toString("yyyy-MM-dd"))) {
        showInfo("交易记录导出成功");
    }
}

// 系统设置槽函数
void MainWindow::onBackupDatabase()
{
    QString backupPath = QFileDialog::getExistingDirectory(this, "选择备份目录");
    if (!backupPath.isEmpty()) {
        configManager->backupDatabase(backupPath);
    }
}

void MainWindow::onRestoreDatabase()
{
    QString backupFile = QFileDialog::getOpenFileName(this, "选择备份文件", "", "数据库文件 (*.db)");
    if (!backupFile.isEmpty()) {
        QMessageBox::StandardButton reply = QMessageBox::question(this, "确认恢复", 
            "确定要恢复数据库吗？当前数据将被覆盖。", 
            QMessageBox::Yes | QMessageBox::No);
        
        if (reply == QMessageBox::Yes) {
            configManager->restoreDatabase(backupFile);
            // 重新加载数据
            refreshItemsTable();
            refreshTransactionsTable();
            refreshTeamsTable();
        }
    }
}

void MainWindow::onSystemSettings()
{
    showInfo("系统设置功能待实现");
}

void MainWindow::onAbout()
{
    QMessageBox::about(this, "关于", 
        QString("物资管理系统 v%1\n\n"
                "功能包括：\n"
                "• 物资档案管理\n"
                "• 出入库操作\n"
                "• 班组管理\n"
                "• 报表统计\n"
                "• 数据导出\n\n"
                "基于 Qt 5.9.8 开发").arg(configManager->getSystemVersion()));
}

void MainWindow::updateStatusBar()
{
    QString currentTime = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    
    // 获取统计数据
    int itemCount = itemManager ? itemManager->getAllItems().size() : 0;
    int transactionCount = transactionManager ? transactionManager->getTotalTransactions() : 0;
    int teamCount = teamManager ? teamManager->getAllTeams().size() : 0;
    
    QString statusText = QString("📦 物资: %1 | 📋 交易: %2 | 👥 班组: %3 | 🕐 %4")
                        .arg(itemCount)
                        .arg(transactionCount)
                        .arg(teamCount)
                        .arg(currentTime);
    
    statusLabel->setText(statusText);
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    
    // 在窗口大小变化时调整表格列宽
    if (itemsTable) {
        itemsTable->resizeColumnsToContents();
        // 确保最后一列能够拉伸填充剩余空间
        itemsTable->horizontalHeader()->setStretchLastSection(true);
    }
    
    if (transactionsTable) {
        transactionsTable->resizeColumnsToContents();
        transactionsTable->horizontalHeader()->setStretchLastSection(true);
    }
    
    if (teamsTable) {
        teamsTable->resizeColumnsToContents();
        teamsTable->horizontalHeader()->setStretchLastSection(true);
    }
}

// 工具函数
void MainWindow::showError(const QString &message)
{
    QMessageBox::critical(this, "错误", message);
}

void MainWindow::showInfo(const QString &message)
{
    QMessageBox::information(this, "信息", message);
}

void MainWindow::showWarning(const QString &message)
{
    QMessageBox::warning(this, "警告", message);
}

int MainWindow::getSelectedItemId()
{
    QList<QTableWidgetItem*> selectedItems = itemsTable->selectedItems();
    if (selectedItems.isEmpty()) return -1;
    
    int row = selectedItems.first()->row();
    QTableWidgetItem *idItem = itemsTable->item(row, 0);
    return idItem ? idItem->text().toInt() : -1;
}

int MainWindow::getSelectedTransactionId()
{
    QList<QTableWidgetItem*> selectedItems = transactionsTable->selectedItems();
    if (selectedItems.isEmpty()) return -1;
    
    int row = selectedItems.first()->row();
    QTableWidgetItem *idItem = transactionsTable->item(row, 0);
    return idItem ? idItem->text().toInt() : -1;
}

int MainWindow::getSelectedTeamId()
{
    QList<QTableWidgetItem*> selectedItems = teamsTable->selectedItems();
    if (selectedItems.isEmpty()) return -1;
    
    int row = selectedItems.first()->row();
    QTableWidgetItem *idItem = teamsTable->item(row, 0);
    return idItem ? idItem->text().toInt() : -1;
}

void MainWindow::addTestDataIfEmpty()
{
    // 检查是否有物资数据
    QList<Item> items = itemManager->getAllItems();
    if (items.isEmpty()) {
        // 添加一些测试物资数据
        Item item1;
        item1.area = "生产区A";
        item1.box_num = "A001";
        item1.item_name = "螺丝刀";
        item1.unit = "把";
        item1.initial_qty = 50;
        item1.initial_date = QDate::currentDate().toString("yyyy-MM-dd");
        item1.current_stock = 50;
        item1.alert_threshold = 10;
        itemManager->addItem(item1);
        
        Item item2;
        item2.area = "生产区B";
        item2.box_num = "B001";
        item2.item_name = "扳手";
        item2.unit = "把";
        item2.initial_qty = 30;
        item2.initial_date = QDate::currentDate().toString("yyyy-MM-dd");
        item2.current_stock = 30;
        item2.alert_threshold = 5;
        itemManager->addItem(item2);
        
        Item item3;
        item3.area = "维修区";
        item3.box_num = "C001";
        item3.item_name = "电钻";
        item3.unit = "台";
        item3.initial_qty = 10;
        item3.initial_date = QDate::currentDate().toString("yyyy-MM-dd");
        item3.current_stock = 10;
        item3.alert_threshold = 2;
        itemManager->addItem(item3);
        
        showInfo("已添加测试数据");
    }
}
