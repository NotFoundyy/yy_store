# 物资管理系统

## 项目简介

基于Qt 5.9.8开发的现代化物资管理系统，提供完整的物资管理、出入库操作、班组管理和报表统计功能。

## 功能特性

### 🎯 核心功能
- **物资管理**：增删改查、库存管理、预警设置
- **出入库操作**：物资领用、库存补充、交易记录
- **班组管理**：班组信息管理
- **报表统计**：月度消耗、班组领用、库存预警、交易流水
- **数据导出**：Excel格式导出，UTF-8编码支持

### 🎨 界面特性
- **现代化设计**：蓝色主题，圆角设计，图标系统
- **响应式布局**：支持窗口缩放，等比例放大
- **分组布局**：清晰的功能分组，直观的操作流程
- **交互反馈**：实时状态栏信息，友好的用户提示

### 🔍 搜索功能
- **多字段搜索**：作业区、箱号、物资名称、单位
- **模糊匹配**：支持部分关键词搜索
- **智能反馈**：搜索无结果时友好提示

## 技术架构

### 开发环境
- **Qt版本**：5.9.8
- **C++标准**：C++11
- **数据库**：SQLite
- **编码**：UTF-8

### 核心组件
- **Database**：数据库连接和初始化
- **ItemManager**：物资管理
- **TransactionManager**：交易记录管理
- **TeamManager**：班组管理
- **ReportManager**：报表生成
- **ConfigManager**：系统配置

### 界面组件
- **MainWindow**：主窗口，标签页布局
- **InputDialog**：统一输入对话框
- **ReportDialog**：报表显示对话框

## 文件结构

```
store/
├── main.cpp                 # 程序入口
├── mainwindow.h/cpp         # 主窗口
├── inputdialog.h/cpp        # 输入对话框
├── reportdialog.h/cpp       # 报表对话框
├── database.h/cpp           # 数据库管理
├── itemmanager.h/cpp        # 物资管理
├── transactionmanager.h/cpp # 交易管理
├── teammanager.h/cpp        # 班组管理
├── reportmanager.h/cpp      # 报表管理
├── configmanager.h/cpp      # 配置管理
├── store.pro                # 项目文件
├── store.db                 # SQLite数据库
└── download/                # 导出文件目录
```

## 编译运行

### 编译要求
- Qt 5.9.8 或更高版本
- 支持C++11的编译器

### 编译步骤
1. 打开Qt Creator
2. 打开项目文件 `store.pro`
3. 配置编译套件
4. 点击构建项目

### 运行程序
- 编译成功后，运行生成的可执行文件
- 首次运行会自动创建数据库和示例数据

## 使用说明

### 物资管理
1. 在"物资管理"标签页添加、编辑、删除物资
2. 设置库存预警阈值
3. 使用搜索功能快速查找物资

### 出入库操作
1. 在"物资管理"页面进行物资领用和补充
2. 在"出入库操作"页面查看和编辑交易记录
3. 所有操作都会自动更新库存

### 班组管理
1. 在"班组管理"标签页管理班组信息
2. 班组信息用于交易记录

### 报表统计
1. 在"报表统计"标签页生成各类报表
2. 支持导出Excel格式文件
3. 报表文件保存在download目录

## 数据库结构

### 物资表 (items)
- item_id：物资ID
- area：作业区
- box_num：箱号
- item_name：物资名称
- unit：单位
- initial_qty：初始数量
- initial_date：初始日期
- current_stock：当前库存
- alert_threshold：预警阈值

### 交易表 (transactions)
- trans_id：交易ID
- item_id：物资ID
- trans_type：交易类型（领用/补充）
- quantity：数量
- operator：操作班组
- trans_date：交易日期
- pickup_time：领取时间
- notes：备注

### 班组表 (teams)
- team_id：班组ID
- team_name：班组名称

### 配置表 (config)
- 系统配置信息

## 更新日志

### v1.0.0
- ✅ 完整的物资管理功能
- ✅ 现代化的用户界面
- ✅ 响应式窗口设计
- ✅ 强大的搜索功能
- ✅ Excel导出功能
- ✅ UTF-8编码支持

## 许可证

本项目仅供学习和内部使用。 