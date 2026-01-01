#include "mainwindow.h"
#include <QMenu>
#include<QMessageBox>
#include <QMenuBar>
#include <QLabel>
#include <QStatusBar>
#include<QListWidget>
#include<QInputDialog>
#include<QVBoxLayout>
#include<QHBoxLayout>
#include<QLineEdit>
#include<QPushButton>
#include<QTableWidget>
#include<QHeaderView>
#include<QDialog>
#include<QDialogButtonBox>
#include<QFormLayout>
#include<QSpinBox>
#include<QDoubleSpinBox>
#include<QDateTimeEdit>
#include<QDateTime>
#include<QComboBox>
#include<QGroupBox>
#include<QRadioButton>
#include<QFile>
#include<QTextStream>
#include<QApplication>
#include<QDir>
#include<QDebug>
#include "flight_data.h"

// 在文件顶部，data结构体定义后添加订单结构体
struct data
{
    QString from, to, time;
    int id,remain;
    double price;
    QDateTime dateTime;
};
std::vector<data> F;

// 添加订单信息结构
struct OrderInfo {
    QString orderId;
    int flightId;
    int ticketCount;
    QString passengerName;
    QString idCard;
    QString phone;
    QDateTime purchaseTime;
    double totalPrice;
};
std::vector<OrderInfo> allOrders;  // 全局订单容器

bool adminLoggedIn = false;
QString adminUsername = "admin";
QString adminPassword = "123456";
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    this->setWindowIcon(QIcon("2.png"));
    init_data();
    setFixedSize(600, 400);
    setWindowTitle("航班票务管理系统");
    setupStatusBar();
    setupMenuBar();
    setupCentralWidget();
}

MainWindow::~MainWindow() {}

void MainWindow::init_data(){
    F.push_back({"北京", "上海", "10:00", 1, 50, 680.0, QDateTime(QDate(2026,1,1), QTime(10,0))});
    F.push_back({"北京", "广州", "14:30", 2, 45, 850.0, QDateTime(QDate(2026,1,1), QTime(14,30))});
    F.push_back({"上海", "深圳", "09:15", 3, 60, 450.0, QDateTime(QDate(2026,1,1), QTime(9,15))});
    F.push_back({"广州", "成都", "16:45", 4, 30, 720.0, QDateTime(QDate(2026,1,1), QTime(16,45))});
    F.push_back({"深圳", "重庆", "20:20", 5, 40, 550.0, QDateTime(QDate(2026,1,1), QTime(20,20))});
}

void MainWindow::setupStatusBar()
{
    statusBar()->showMessage("东北大学秦皇岛分校-曹越");
}

void MainWindow::setupMenuBar()
{
    QMenuBar *bar = menuBar();

    QAction *searchAction = new QAction("查询航班", this);
    QAction *bookAction = new QAction("预订机票", this);
    QAction *refundAction = new QAction("办理退票", this);
    QAction *adminAction = new QAction("管理员", this);

    bar->addAction(searchAction);
    bar->addAction(bookAction);
    bar->addAction(refundAction);
    bar->addAction(adminAction);

    connect(searchAction, &QAction::triggered, this, &MainWindow::openFlightSearch);
    connect(bookAction, &QAction::triggered, this, &MainWindow::openBookingDialog);
    connect(refundAction, &QAction::triggered, this, &MainWindow::openRefundDialog);
    connect(adminAction, &QAction::triggered, this, &MainWindow::openAdminLogin);
}

void MainWindow::setupCentralWidget()
{
    QLabel *welcomeLabel = new QLabel("欢迎使用航班票务管理系统\n\n"
                                      "东北大学秦皇岛分校\n"
                                      "悉尼智能科技学院\n曹越 2025", this);
    welcomeLabel->setAlignment(Qt::AlignCenter);
    welcomeLabel->setStyleSheet("QLabel {"
                                "   font-size: 16px;"
                                "   font-weight: bold;"
                                "   color: #2c3e50;"
                                "   padding: 20px;"
                                "}");
    setCentralWidget(welcomeLabel);
}

// 1. 查询航班相关功能
void MainWindow::openFlightSearch(){
    setWindowTitle("航班查询");
    resize(800, 500);

    QWidget *central = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(central);

    // 搜索区域
    QWidget *searchWidget = new QWidget;
    QHBoxLayout *searchLayout = new QHBoxLayout(searchWidget);

    QLabel *fromLabel = new QLabel("出发地:");
    QLineEdit *fromEdit = new QLineEdit;
    fromEdit->setPlaceholderText("如: 北京");

    QLabel *toLabel = new QLabel("目的地:");
    QLineEdit *toEdit = new QLineEdit;
    toEdit->setPlaceholderText("如: 上海");

    QPushButton *searchBtn = new QPushButton("搜索");
    QPushButton *resetBtn = new QPushButton("重置");
    QPushButton *backBtn = new QPushButton("返回主页");

    searchLayout->addWidget(fromLabel);
    searchLayout->addWidget(fromEdit);
    searchLayout->addWidget(toLabel);
    searchLayout->addWidget(toEdit);
    searchLayout->addWidget(searchBtn);
    searchLayout->addWidget(resetBtn);
    searchLayout->addWidget(backBtn);

    // 航班列表表格
    QTableWidget *table = new QTableWidget;
    table->setColumnCount(6);
    QStringList headers = {"航班号", "出发地", "目的地", "起飞时间", "余票", "票价(¥)"};
    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // 显示所有航班
    table->setRowCount(0);
    for(const auto &f : F) {
        int row = table->rowCount();
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(QString::number(f.id)));
        table->setItem(row, 1, new QTableWidgetItem(f.from));
        table->setItem(row, 2, new QTableWidgetItem(f.to));
        table->setItem(row, 3, new QTableWidgetItem(f.time));
        table->setItem(row, 4, new QTableWidgetItem(QString::number(f.remain)));
        table->setItem(row, 5, new QTableWidgetItem(QString::number(f.price, 'f', 2)));
    }

    layout->addWidget(searchWidget);
    layout->addWidget(table);
    setCentralWidget(central);

    // 连接搜索按钮
    connect(searchBtn, &QPushButton::clicked, this, [=](){
        QString from = fromEdit->text().trimmed();
        QString to = toEdit->text().trimmed();

        table->setRowCount(0);
        for(const auto &f : F) {
            if((from.isEmpty() || f.from.contains(from, Qt::CaseInsensitive)) &&
                (to.isEmpty() || f.to.contains(to, Qt::CaseInsensitive))) {
                int row = table->rowCount();
                table->insertRow(row);
                table->setItem(row, 0, new QTableWidgetItem(QString::number(f.id)));
                table->setItem(row, 1, new QTableWidgetItem(f.from));
                table->setItem(row, 2, new QTableWidgetItem(f.to));
                table->setItem(row, 3, new QTableWidgetItem(f.time));
                table->setItem(row, 4, new QTableWidgetItem(QString::number(f.remain)));
                table->setItem(row, 5, new QTableWidgetItem(QString::number(f.price, 'f', 2)));
            }
        }
    });

    // 连接重置按钮
    connect(resetBtn, &QPushButton::clicked, this, [=](){
        fromEdit->clear();
        toEdit->clear();
        table->setRowCount(0);
        for(const auto &f : F) {
            int row = table->rowCount();
            table->insertRow(row);
            table->setItem(row, 0, new QTableWidgetItem(QString::number(f.id)));
            table->setItem(row, 1, new QTableWidgetItem(f.from));
            table->setItem(row, 2, new QTableWidgetItem(f.to));
            table->setItem(row, 3, new QTableWidgetItem(f.time));
            table->setItem(row, 4, new QTableWidgetItem(QString::number(f.remain)));
            table->setItem(row, 5, new QTableWidgetItem(QString::number(f.price, 'f', 2)));
        }
    });

    // 连接返回按钮
    connect(backBtn, &QPushButton::clicked, this, [=](){
        setupCentralWidget();
    });
}

// 2. 预订机票相关功能
// 2. 预订机票相关功能
void MainWindow::openBookingDialog()
{
    QDialog dialog(this);
    dialog.setWindowTitle("机票预订");
    dialog.setFixedSize(400, 350);

    QVBoxLayout *mainLayout = new QVBoxLayout(&dialog);

    // 航班选择
    QGroupBox *flightGroup = new QGroupBox("选择航班");
    QVBoxLayout *flightLayout = new QVBoxLayout(flightGroup);
    QComboBox *flightCombo = new QComboBox;
    for(const auto &flight : F) {
        flightCombo->addItem(QString("航班%1: %2→%3 %4 余票:%5 票价:¥%6")
                                 .arg(flight.id)
                                 .arg(flight.from)
                                 .arg(flight.to)
                                 .arg(flight.time)
                                 .arg(flight.remain)
                                 .arg(flight.price, 0, 'f', 2));
    }
    flightLayout->addWidget(flightCombo);

    // 购票数量
    QGroupBox *ticketGroup = new QGroupBox("购票信息");
    QFormLayout *ticketLayout = new QFormLayout(ticketGroup);

    QSpinBox *countSpin = new QSpinBox;
    countSpin->setRange(1, 10);
    countSpin->setValue(1);
    QLabel *priceLabel = new QLabel("¥0.00");

    ticketLayout->addRow("购票数量:", countSpin);
    ticketLayout->addRow("总金额:", priceLabel);

    // 旅客信息
    QGroupBox *passengerGroup = new QGroupBox("旅客信息");
    QFormLayout *passengerLayout = new QFormLayout(passengerGroup);

    QLineEdit *nameEdit = new QLineEdit;
    QLineEdit *idEdit = new QLineEdit;
    QLineEdit *phoneEdit = new QLineEdit;

    passengerLayout->addRow("姓名:", nameEdit);
    passengerLayout->addRow("证件号:", idEdit);
    passengerLayout->addRow("电话:", phoneEdit);

    // 按钮
    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);

    mainLayout->addWidget(flightGroup);
    mainLayout->addWidget(ticketGroup);
    mainLayout->addWidget(passengerGroup);
    mainLayout->addWidget(buttons);

    // 更新价格显示
    auto updatePrice = [=]() {
        int idx = flightCombo->currentIndex();
        int count = countSpin->value();
        if(idx >= 0 && idx < (int)F.size()) {
            double total = F[idx].price * count;
            priceLabel->setText(QString("¥%1").arg(total, 0, 'f', 2));
        }
    };

    connect(flightCombo, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged), updatePrice);
    connect(countSpin, static_cast<void(QSpinBox::*)(int)>(&QSpinBox::valueChanged), updatePrice);

    connect(buttons, &QDialogButtonBox::accepted, [&](){
        int flightIndex = flightCombo->currentIndex();
        int count = countSpin->value();
        QString name = nameEdit->text().trimmed();
        QString id = idEdit->text().trimmed();
        QString phone = phoneEdit->text().trimmed();

        if(name.isEmpty()) {
            QMessageBox::warning(&dialog, "输入错误", "请输入旅客姓名！");
            return;
        }

        if(id.isEmpty()) {
            QMessageBox::warning(&dialog, "输入错误", "请输入证件号码！");
            return;
        }

        if(phone.isEmpty()) {
            QMessageBox::warning(&dialog, "输入错误", "请输入联系电话！");
            return;
        }

        if(flightIndex >= 0 && flightIndex < (int)F.size()) {
            if(F[flightIndex].remain >= count) {
                F[flightIndex].remain -= count;

                // 生成订单号
                QString orderId = QDateTime::currentDateTime().toString("yyyyMMddhhmmss");
                double totalPrice = F[flightIndex].price * count;

                // 创建订单信息
                OrderInfo newOrder = {
                    orderId,
                    F[flightIndex].id,
                    count,
                    name,
                    id,
                    phone,
                    QDateTime::currentDateTime(),
                    totalPrice
                };

                // 保存订单到全局容器
                allOrders.push_back(newOrder);

                // 显示成功信息
                QMessageBox::information(&dialog, "预订成功",
                                         QString("预订成功！\n\n"
                                                 "订单号: %1\n"
                                                 "航班: %2→%3\n"
                                                 "时间: %4\n"
                                                 "旅客: %5\n"
                                                 "证件: %6\n"
                                                 "电话: %7\n"
                                                 "数量: %8张\n"
                                                 "总金额: ¥%9\n\n"
                                                 "提示: 请记住您的订单号，办理退票时需要！")
                                             .arg(orderId)
                                             .arg(F[flightIndex].from)
                                             .arg(F[flightIndex].to)
                                             .arg(F[flightIndex].time)
                                             .arg(name)
                                             .arg(id)
                                             .arg(phone)
                                             .arg(count)
                                             .arg(totalPrice, 0, 'f', 2));

                dialog.accept();
            } else {
                QMessageBox::warning(&dialog, "预订失败", "余票不足！");
            }
        }
    });

    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    updatePrice();
    dialog.exec();
}
// 3. 办理退票相关功能
// 3. 办理退票相关功能
// 3. 办理退票相关功能
void MainWindow::openRefundDialog() {
    QDialog dialog(this);
    dialog.setWindowTitle("办理退票");
    dialog.setFixedSize(500, 400);

    QVBoxLayout *layout = new QVBoxLayout(&dialog);

    QLabel *titleLabel = new QLabel("机票退订");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 16px; font-weight: bold;");

    // 表单
    QFormLayout *formLayout = new QFormLayout;

    // 证件号码输入
    QLabel *idLabel = new QLabel("证件号码:");
    QLineEdit *idEdit = new QLineEdit;
    idEdit->setPlaceholderText("请输入购票时使用的证件号码");
    formLayout->addRow(idLabel, idEdit);

    // 订单号输入（可选）
    QLabel *orderLabel = new QLabel("订单号(可选):");
    QLineEdit *orderEdit = new QLineEdit;
    orderEdit->setPlaceholderText("如记得订单号可输入，否则留空查询全部");
    formLayout->addRow(orderLabel, orderEdit);

    // 查询按钮
    QPushButton *searchBtn = new QPushButton("查询我的订单");
    formLayout->addRow("", searchBtn);

    // 查询结果标签
    QLabel *resultLabel = new QLabel("查询结果:");
    resultLabel->setStyleSheet("color: #666666; font-style: italic;");
    formLayout->addRow(resultLabel);

    // 订单显示区域
    QLabel *ordersLabel = new QLabel("选择订单:");
    QComboBox *orderCombo = new QComboBox;
    orderCombo->setEnabled(false);
    formLayout->addRow(ordersLabel, orderCombo);

    // 航班号
    QLabel *flightLabel = new QLabel("航班号:");
    QLabel *flightInfoLabel = new QLabel("-");
    flightInfoLabel->setStyleSheet("color: #2c3e50; font-weight: bold;");
    formLayout->addRow(flightLabel, flightInfoLabel);

    // 购票数量
    QLabel *purchasedLabel = new QLabel("购票数量:");
    QLabel *purchasedCountLabel = new QLabel("-");
    purchasedCountLabel->setStyleSheet("color: #2c3e50;");
    formLayout->addRow(purchasedLabel, purchasedCountLabel);

    // 退票数量
    QLabel *countLabel = new QLabel("退票数量:");
    QSpinBox *countSpin = new QSpinBox;
    countSpin->setRange(1, 1);
    countSpin->setValue(1);
    countSpin->setEnabled(false);
    formLayout->addRow(countLabel, countSpin);

    // 退票原因
    QLabel *reasonLabel = new QLabel("退票原因:");
    QComboBox *reasonCombo = new QComboBox;
    reasonCombo->addItems(QStringList() << "行程变更" << "价格原因" << "航班延误" << "个人原因" << "其他");
    reasonCombo->setEnabled(false);
    formLayout->addRow(reasonLabel, reasonCombo);

    QLabel *refundLabel = new QLabel("预计退款: ¥0.00");
    refundLabel->setStyleSheet("color: red; font-weight: bold;");

    // 查询按钮点击事件
    connect(searchBtn, &QPushButton::clicked, [&](){
        QString idNo = idEdit->text().trimmed();
        QString orderNo = orderEdit->text().trimmed();

        if(idNo.isEmpty()) {
            QMessageBox::warning(&dialog, "输入错误", "请输入证件号码！");
            return;
        }

        // 清空订单列表
        orderCombo->clear();
        orderCombo->setEnabled(false);
        flightInfoLabel->setText("-");
        purchasedCountLabel->setText("-");
        countSpin->setEnabled(false);
        countSpin->setRange(1, 1);
        countSpin->setValue(1);
        reasonCombo->setEnabled(false);

        // 查询该证件号码的订单
        std::vector<OrderInfo> foundOrders;

        for(const auto &order : allOrders) {
            bool match = (order.idCard == idNo);
            if(!orderNo.isEmpty()) {
                match = match && (order.orderId == orderNo);
            }

            if(match) {
                foundOrders.push_back(order);

                // 查找航班信息
                QString flightInfo = "";
                for(const auto &flight : F) {
                    if(flight.id == order.flightId) {
                        flightInfo = QString("航班%1: %2→%3 时间:%4").arg(flight.id).arg(flight.from).arg(flight.to).arg(flight.time);
                        break;
                    }
                }

                orderCombo->addItem(QString("订单%1 - %2 - ¥%3").arg(order.orderId).arg(flightInfo).arg(order.totalPrice, 0, 'f', 2));
            }
        }

        if(foundOrders.empty()) {
            QString msg = orderNo.isEmpty() ?
                              QString("未找到证件号码【%1】的购票记录！").arg(idNo) :
                              QString("未找到订单号【%1】的购票记录，请检查证件号码和订单号！").arg(orderNo);
            resultLabel->setText(msg);
            resultLabel->setStyleSheet("color: #e74c3c; font-style: italic;");
            QMessageBox::information(&dialog, "查询结果", msg);
            return;
        }

        // 显示查询结果
        resultLabel->setText(QString("找到%1个订单").arg(foundOrders.size()));
        resultLabel->setStyleSheet("color: #27ae60; font-style: italic;");

        // 启用相关控件
        orderCombo->setEnabled(true);
        countSpin->setEnabled(true);
        reasonCombo->setEnabled(true);

        // 设置订单组合框的用户数据
        for(int i = 0; i < (int)foundOrders.size(); ++i) {
            orderCombo->setItemData(i, foundOrders[i].flightId, Qt::UserRole);
            orderCombo->setItemData(i, foundOrders[i].ticketCount, Qt::UserRole + 1);
            orderCombo->setItemData(i, foundOrders[i].orderId, Qt::UserRole + 2);
        }

        // 设置默认值
        if(foundOrders.size() > 0) {
            int flightId = foundOrders[0].flightId;
            int maxCount = foundOrders[0].ticketCount;
            QString orderId = foundOrders[0].orderId;

            // 更新显示
            for(const auto &flight : F) {
                if(flight.id == flightId) {
                    flightInfoLabel->setText(QString("航班%1: %2→%3 时间:%4").arg(flight.id).arg(flight.from).arg(flight.to).arg(flight.time));
                    break;
                }
            }

            purchasedCountLabel->setText(QString::number(maxCount));
            countSpin->setRange(1, maxCount);
            countSpin->setValue(maxCount);

            // 更新退款金额
            int flightIndex = flightId - 1;
            if(flightIndex >= 0 && flightIndex < (int)F.size()) {
                double refund = F[flightIndex].price * maxCount * 0.8;
                refundLabel->setText(QString("预计退款: ¥%1 (扣除20%手续费)").arg(refund, 0, 'f', 2));
            }
        }
    });

    // 订单选择变化时更新信息
    connect(orderCombo, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged), [&](int index){
        if(index >= 0) {
            int flightId = orderCombo->itemData(index, Qt::UserRole).toInt();
            int maxCount = orderCombo->itemData(index, Qt::UserRole + 1).toInt();
            QString orderId = orderCombo->itemData(index, Qt::UserRole + 2).toString();

            // 更新航班信息显示
            for(const auto &flight : F) {
                if(flight.id == flightId) {
                    flightInfoLabel->setText(QString("航班%1: %2→%3 时间:%4").arg(flight.id).arg(flight.from).arg(flight.to).arg(flight.time));
                    break;
                }
            }

            purchasedCountLabel->setText(QString::number(maxCount));
            countSpin->setRange(1, maxCount);
            countSpin->setValue(maxCount);

            // 更新退款金额
            int flightIndex = flightId - 1;
            if(flightIndex >= 0 && flightIndex < (int)F.size()) {
                double refund = F[flightIndex].price * maxCount * 0.8;
                refundLabel->setText(QString("预计退款: ¥%1 (扣除20%手续费)").arg(refund, 0, 'f', 2));
            }
        }
    });

    // 更新退款金额
    auto updateRefund = [&]() {
        int selectedIndex = orderCombo->currentIndex();
        if(selectedIndex >= 0) {
            int flightId = orderCombo->itemData(selectedIndex, Qt::UserRole).toInt();
            int count = countSpin->value();
            int flightIndex = flightId - 1;

            if(flightIndex >= 0 && flightIndex < (int)F.size()) {
                double refund = F[flightIndex].price * count * 0.8; // 80%退款
                refundLabel->setText(QString("预计退款: ¥%1 (扣除20%手续费)").arg(refund, 0, 'f', 2));
            }
        }
    };

    connect(countSpin, static_cast<void(QSpinBox::*)(int)>(&QSpinBox::valueChanged), updateRefund);

    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);

    layout->addWidget(titleLabel);
    layout->addLayout(formLayout);
    layout->addWidget(refundLabel);
    layout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, [&](){
        QString idNo = idEdit->text().trimmed();
        int selectedIndex = orderCombo->currentIndex();

        if(idNo.isEmpty()) {
            QMessageBox::warning(&dialog, "输入错误", "请输入证件号码！");
            return;
        }

        if(!orderCombo->isEnabled() || selectedIndex < 0) {
            QMessageBox::warning(&dialog, "输入错误", "请先查询并选择订单！");
            return;
        }

        // 获取选择的订单信息
        int flightId = orderCombo->itemData(selectedIndex, Qt::UserRole).toInt();
        int purchasedCount = orderCombo->itemData(selectedIndex, Qt::UserRole + 1).toInt();
        QString orderId = orderCombo->itemData(selectedIndex, Qt::UserRole + 2).toString();
        int refundCount = countSpin->value();
        QString reason = reasonCombo->currentText();

        // 验证退票数量是否合理
        if(refundCount > purchasedCount) {
            QMessageBox::warning(&dialog, "退票失败",
                                 QString("退票数量不能超过购票数量！\n您购买了%1张票，但申请退%2张票。")
                                     .arg(purchasedCount)
                                     .arg(refundCount));
            return;
        }

        if(refundCount <= 0) {
            QMessageBox::warning(&dialog, "退票失败", "退票数量必须大于0！");
            return;
        }

        // 验证订单是否存在
        bool orderExists = false;
        for(const auto &order : allOrders) {
            if(order.orderId == orderId && order.idCard == idNo) {
                orderExists = true;
                break;
            }
        }

        if(!orderExists) {
            QMessageBox::warning(&dialog, "退票失败",
                                 "订单不存在或证件号码不匹配！");
            return;
        }

        // 执行退票操作
        int flightIndex = flightId - 1;
        if(flightIndex >= 0 && flightIndex < (int)F.size()) {
            // 增加航班余票
            F[flightIndex].remain += refundCount;

            // 计算退款金额
            double refundAmount = F[flightIndex].price * refundCount * 0.8;

            QMessageBox::information(&dialog, "退票成功",
                                     QString("退票申请已受理！\n\n"
                                             "订单号: %1\n"
                                             "航班号: %2\n"
                                             "退票数量: %3张 (共购买%4张)\n"
                                             "退款金额: ¥%5\n"
                                             "退票原因: %6\n\n"
                                             "备注: 1. 退款金额已扣除20%手续费\n"
                                             "      2. 退款将在3-5个工作日内到账\n"
                                             "      3. 如已值机，请提前取消值机")
                                         .arg(orderId)
                                         .arg(flightId)
                                         .arg(refundCount)
                                         .arg(purchasedCount)
                                         .arg(refundAmount, 0, 'f', 2)
                                         .arg(reason));

            // 从订单列表中移除（如果全部退票）
            if(refundCount == purchasedCount) {
                for(auto it = allOrders.begin(); it != allOrders.end(); ++it) {
                    if(it->orderId == orderId) {
                        allOrders.erase(it);
                        break;
                    }
                }
            } else {
                // 部分退票，更新剩余票数
                for(auto &order : allOrders) {
                    if(order.orderId == orderId) {
                        order.ticketCount -= refundCount;
                        order.totalPrice = F[flightIndex].price * order.ticketCount;
                        break;
                    }
                }
            }

            dialog.accept();
        }
    });

    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    layout->setSizeConstraint(QLayout::SetFixedSize);
    dialog.exec();
}
// 4. 管理员相关功能
void MainWindow::openAdminLogin() {
    if(adminLoggedIn) {
        // 显示管理员界面
        setWindowTitle("航班管理");
        resize(800, 500);

        QWidget *central = new QWidget(this);
        QVBoxLayout *layout = new QVBoxLayout(central);

        QLabel *titleLabel = new QLabel("管理员面板 - 航班管理系统");
        titleLabel->setAlignment(Qt::AlignCenter);
        titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #2c3e50; padding: 10px;");

        // 管理按钮
        QWidget *btnWidget = new QWidget;
        QHBoxLayout *btnLayout = new QHBoxLayout(btnWidget);

        QPushButton *addBtn = new QPushButton("添加航班");
        QPushButton *editBtn = new QPushButton("修改航班");
        QPushButton *delBtn = new QPushButton("删除航班");
        QPushButton *refreshBtn = new QPushButton("刷新列表");
        QPushButton *logoutBtn = new QPushButton("退出登录");
        QPushButton *backBtn = new QPushButton("返回主页");

        btnLayout->addWidget(addBtn);
        btnLayout->addWidget(editBtn);
        btnLayout->addWidget(delBtn);
        btnLayout->addWidget(refreshBtn);
        btnLayout->addWidget(logoutBtn);
        btnLayout->addWidget(backBtn);

        // 航班表格
        QTableWidget *table = new QTableWidget;
        table->setColumnCount(6);
        QStringList headers = {"航班号", "出发地", "目的地", "起飞时间", "余票", "票价(¥)"};
        table->setHorizontalHeaderLabels(headers);
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        table->setSelectionBehavior(QAbstractItemView::SelectRows);

        // 显示数据
        table->setRowCount(0);
        for(const auto &f : F) {
            int row = table->rowCount();
            table->insertRow(row);
            table->setItem(row, 0, new QTableWidgetItem(QString::number(f.id)));
            table->setItem(row, 1, new QTableWidgetItem(f.from));
            table->setItem(row, 2, new QTableWidgetItem(f.to));
            table->setItem(row, 3, new QTableWidgetItem(f.time));
            table->setItem(row, 4, new QTableWidgetItem(QString::number(f.remain)));
            table->setItem(row, 5, new QTableWidgetItem(QString::number(f.price, 'f', 2)));
        }

        layout->addWidget(titleLabel);
        layout->addWidget(btnWidget);
        layout->addWidget(table);
        setCentralWidget(central);

        // 添加航班
        connect(addBtn, &QPushButton::clicked, this, [=](){
            QDialog dialog(this);
            dialog.setWindowTitle("添加航班");
            dialog.setFixedSize(300, 250);

            QFormLayout *form = new QFormLayout(&dialog);

            QLineEdit *fromEdit = new QLineEdit;
            QLineEdit *toEdit = new QLineEdit;
            QTimeEdit *timeEdit = new QTimeEdit;
            timeEdit->setDisplayFormat("HH:mm");
            timeEdit->setTime(QTime(10, 0));
            QSpinBox *remainSpin = new QSpinBox;
            remainSpin->setRange(0, 1000);
            remainSpin->setValue(100);
            QDoubleSpinBox *priceSpin = new QDoubleSpinBox;
            priceSpin->setRange(100, 10000);
            priceSpin->setValue(500);
            priceSpin->setDecimals(2);

            form->addRow("出发地:", fromEdit);
            form->addRow("目的地:", toEdit);
            form->addRow("起飞时间:", timeEdit);
            form->addRow("初始余票:", remainSpin);
            form->addRow("票价(¥):", priceSpin);

            QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
            form->addRow(buttons);

            connect(buttons, &QDialogButtonBox::accepted, this, [&](){
                if(fromEdit->text().isEmpty() || toEdit->text().isEmpty()) {
                    QMessageBox::warning(&dialog, "错误", "请填写完整信息！");
                    return;
                }

                struct data newFlight = {
                    fromEdit->text(),
                    toEdit->text(),
                    timeEdit->time().toString("HH:mm"),
                    (int)F.size() + 1,
                    remainSpin->value(),
                    priceSpin->value(),
                    QDateTime(QDate::currentDate(), timeEdit->time())
                };

                F.push_back(newFlight);

                // 刷新表格
                table->setRowCount(0);
                for(const auto &f : F) {
                    int row = table->rowCount();
                    table->insertRow(row);
                    table->setItem(row, 0, new QTableWidgetItem(QString::number(f.id)));
                    table->setItem(row, 1, new QTableWidgetItem(f.from));
                    table->setItem(row, 2, new QTableWidgetItem(f.to));
                    table->setItem(row, 3, new QTableWidgetItem(f.time));
                    table->setItem(row, 4, new QTableWidgetItem(QString::number(f.remain)));
                    table->setItem(row, 5, new QTableWidgetItem(QString::number(f.price, 'f', 2)));
                }

                QMessageBox::information(&dialog, "成功", "航班添加成功！");
                dialog.accept();
            });

            connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
            dialog.exec();
        });

        // 修改航班
        connect(editBtn, &QPushButton::clicked, this, [=](){
            int row = table->currentRow();
            if(row < 0 || row >= (int)F.size()) {
                QMessageBox::warning(this, "提示", "请先选择要修改的航班！");
                return;
            }

            QDialog dialog(this);
            dialog.setWindowTitle("修改航班");
            dialog.setFixedSize(300, 250);

            QFormLayout *form = new QFormLayout(&dialog);

            QLineEdit *fromEdit = new QLineEdit(F[row].from);
            QLineEdit *toEdit = new QLineEdit(F[row].to);
            QTimeEdit *timeEdit = new QTimeEdit;
            timeEdit->setDisplayFormat("HH:mm");
            timeEdit->setTime(QTime::fromString(F[row].time, "HH:mm"));
            QSpinBox *remainSpin = new QSpinBox;
            remainSpin->setRange(0, 1000);
            remainSpin->setValue(F[row].remain);
            QDoubleSpinBox *priceSpin = new QDoubleSpinBox;
            priceSpin->setRange(100, 10000);
            priceSpin->setValue(F[row].price);
            priceSpin->setDecimals(2);

            form->addRow("出发地:", fromEdit);
            form->addRow("目的地:", toEdit);
            form->addRow("起飞时间:", timeEdit);
            form->addRow("余票:", remainSpin);
            form->addRow("票价(¥):", priceSpin);

            QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
            form->addRow(buttons);

            connect(buttons, &QDialogButtonBox::accepted, this, [&](){
                F[row].from = fromEdit->text();
                F[row].to = toEdit->text();
                F[row].time = timeEdit->time().toString("HH:mm");
                F[row].remain = remainSpin->value();
                F[row].price = priceSpin->value();

                // 刷新表格
                table->setItem(row, 0, new QTableWidgetItem(QString::number(F[row].id)));
                table->setItem(row, 1, new QTableWidgetItem(F[row].from));
                table->setItem(row, 2, new QTableWidgetItem(F[row].to));
                table->setItem(row, 3, new QTableWidgetItem(F[row].time));
                table->setItem(row, 4, new QTableWidgetItem(QString::number(F[row].remain)));
                table->setItem(row, 5, new QTableWidgetItem(QString::number(F[row].price, 'f', 2)));

                QMessageBox::information(&dialog, "成功", "航班信息已更新！");
                dialog.accept();
            });

            connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
            dialog.exec();
        });

        // 删除航班
        connect(delBtn, &QPushButton::clicked, this, [=](){
            int row = table->currentRow();
            if(row < 0 || row >= (int)F.size()) {
                QMessageBox::warning(this, "提示", "请先选择要删除的航班！");
                return;
            }

            int result = QMessageBox::question(this, "确认删除",
                                               QString("确定要删除航班%1 (%2→%3) 吗？").arg(F[row].id).arg(F[row].from).arg(F[row].to));

            if(result == QMessageBox::Yes) {
                F.erase(F.begin() + row);
                // 重新编号
                for(size_t i = 0; i < F.size(); ++i) {
                    F[i].id = i + 1;
                }

                // 刷新表格
                table->setRowCount(0);
                for(const auto &f : F) {
                    int row = table->rowCount();
                    table->insertRow(row);
                    table->setItem(row, 0, new QTableWidgetItem(QString::number(f.id)));
                    table->setItem(row, 1, new QTableWidgetItem(f.from));
                    table->setItem(row, 2, new QTableWidgetItem(f.to));
                    table->setItem(row, 3, new QTableWidgetItem(f.time));
                    table->setItem(row, 4, new QTableWidgetItem(QString::number(f.remain)));
                    table->setItem(row, 5, new QTableWidgetItem(QString::number(f.price, 'f', 2)));
                }

                QMessageBox::information(this, "成功", "航班已删除！");
            }
        });

        // 刷新列表
        connect(refreshBtn, &QPushButton::clicked, this, [=](){
            table->setRowCount(0);
            for(const auto &f : F) {
                int row = table->rowCount();
                table->insertRow(row);
                table->setItem(row, 0, new QTableWidgetItem(QString::number(f.id)));
                table->setItem(row, 1, new QTableWidgetItem(f.from));
                table->setItem(row, 2, new QTableWidgetItem(f.to));
                table->setItem(row, 3, new QTableWidgetItem(f.time));
                table->setItem(row, 4, new QTableWidgetItem(QString::number(f.remain)));
                table->setItem(row, 5, new QTableWidgetItem(QString::number(f.price, 'f', 2)));
            }
        });

        // 退出登录
        connect(logoutBtn, &QPushButton::clicked, this, [=](){
            adminLoggedIn = false;
            QMessageBox::information(this, "提示", "已退出管理员登录");
            setupCentralWidget();
        });

        // 返回主页
        connect(backBtn, &QPushButton::clicked, this, [=](){
            setupCentralWidget();
        });

        return;
    }

    // 管理员登录对话框
    QDialog loginDialog(this);
    loginDialog.setWindowTitle("管理员登录");
    loginDialog.setFixedSize(300, 200);

    QVBoxLayout *loginLayout = new QVBoxLayout(&loginDialog);

    QLabel *loginTitle = new QLabel("管理员登录");
    loginTitle->setAlignment(Qt::AlignCenter);
    loginTitle->setStyleSheet("font-size: 16px; font-weight: bold; padding: 10px;");

    QFormLayout *form = new QFormLayout;

    QLineEdit *userEdit = new QLineEdit;
   // userEdit->setPlaceholderText("admin");
    QLineEdit *passEdit = new QLineEdit;
    passEdit->setEchoMode(QLineEdit::Password);
  //  passEdit->setPlaceholderText("123456");

    form->addRow("用户名:", userEdit);
    form->addRow("密码:", passEdit);

    QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);

    loginLayout->addWidget(loginTitle);
    loginLayout->addLayout(form);
    loginLayout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, this, [&](){
        if(userEdit->text() == adminUsername && passEdit->text() == adminPassword) {
            adminLoggedIn = true;
            loginDialog.accept();
            openAdminLogin(); // 递归调用以显示管理界面
        } else {
            QMessageBox::warning(&loginDialog, "登录失败", "用户名或密码错误！");
        }
    });

    connect(buttons, &QDialogButtonBox::rejected, &loginDialog, &QDialog::reject);

    loginDialog.exec();
}
