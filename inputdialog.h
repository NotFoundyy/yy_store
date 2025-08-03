#ifndef INPUTDIALOG_H
#define INPUTDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QTextEdit>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>

class InputDialog : public QDialog
{
    Q_OBJECT

public:
    enum DialogType {
        AddItem,
        EditItem,
        AddTeam,
        EditTeam,
        IssueItem,
        ReplenishItem,
        EditTransaction
    };

    explicit InputDialog(DialogType type, QWidget *parent = nullptr);
    
    // 获取输入的数据
    QString getArea() const;
    QString getBoxNum() const;
    QString getItemName() const;
    QString getUnit() const;
    int getInitialQty() const;
    int getCurrentStock() const;
    int getAlertThreshold() const;
    QString getTeamName() const;
    int getQuantity() const;
    QString getSelectedTeam() const;
    QString getPickupTime() const;
    QString getNotes() const;
    QString getTransactionType() const;
    QString getTransactionDate() const;

    // 设置初始值（用于编辑模式）
    void setArea(const QString &area);
    void setBoxNum(const QString &boxNum);
    void setItemName(const QString &itemName);
    void setUnit(const QString &unit);
    void setInitialQty(int qty);
    void setCurrentStock(int stock);
    void setAlertThreshold(int threshold);
    void setTeamName(const QString &teamName);
    void setQuantity(int quantity);
    void setSelectedTeam(const QString &team);
    void setNotes(const QString &notes);
    void setAvailableTeams(const QStringList &teams);
    void setTransactionType(const QString &type);
    void setTransactionDate(const QString &date);
    void setAvailableItems(const QStringList &items);
    void setPickupTime(const QString &time);

private:
    void setupUI();
    void setupItemDialog();
    void setupTeamDialog();
    void setupTransactionDialog();

private:
    DialogType m_type;
    
    // 物资相关控件
    QLineEdit *areaEdit;
    QLineEdit *boxNumEdit;
    QLineEdit *itemNameEdit;
    QLineEdit *unitEdit;
    QSpinBox *initialQtySpinBox;
    QSpinBox *currentStockSpinBox;
    QSpinBox *alertThresholdSpinBox;
    
    // 班组相关控件
    QLineEdit *teamNameEdit;
    
    // 交易相关控件
    QSpinBox *quantitySpinBox;
    QComboBox *teamComboBox;
    QLineEdit *pickupTimeEdit;
    QTextEdit *notesTextEdit;
    QComboBox *transactionTypeComboBox;
    QLineEdit *transactionDateEdit;
    QComboBox *itemComboBox;
    
    // 按钮
    QPushButton *okButton;
    QPushButton *cancelButton;
};

#endif // INPUTDIALOG_H 