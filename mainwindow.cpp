#include "mainwindow.h"
#include <QMenu>
#include<QMessageBox>
#include <QMenuBar>
#include <QLabel>
#include <QStatusBar>
#include<QListWidget>
#include<QInputDialog>
#include "flight_data.h"
struct data
{
    QString from, to, time;
    int id,remain;
};
std::vector<data> F;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    init_data();
    setFixedSize(600, 400);
    setWindowTitle("航班票务管理系统");
    setupStatusBar();
    setupMenuBar();
    setupCentralWidget();
}

MainWindow::~MainWindow() {}
void MainWindow::init_data(){
    F.push_back({"gxg","kjl","10:00",1,10});
    F.push_back({"gxg","kjl","10:01",2,10});
}
void MainWindow::setupStatusBar()
{
    // 状态栏显示学校信息
    statusBar()->showMessage("东北大学秦皇岛分校-曹越");
}

void MainWindow::setupMenuBar()
{
    QMenuBar *bar = menuBar();

    // 直接添加 QAction，看起来像菜单但不是
    QAction *searchAction = new QAction("查询航班", this);
    QAction *bookAction = new QAction("预订机票", this);
    QAction *refundAction = new QAction("办理退票", this);
    QAction *adminAction = new QAction("管理员", this);

    // 添加到菜单栏
    bar->addAction(searchAction);
    bar->addAction(bookAction);
    bar->addAction(refundAction);
    bar->addAction(adminAction);

    // 连接信号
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

// ============================================
// 以下是空的接口，您可以根据需要实现具体功能
// ============================================

// 1. 查询航班相关功能
void MainWindow::openFlightSearch(){
    QMessageBox::information(this, "提示", "航班信息展示");
    setWindowTitle("航班列表");
    resize(600, 400);

    // 创建列表
    QListWidget *list = new QListWidget(this);
    setCentralWidget(list);

    // 添加航班
    for(const auto &f:F)
        list->addItem(QString("第%1趟航班  %2  ->  %3  时间%4").arg(f.id)          // 数字自动转换
                          .arg(f.from)
                          .arg(f.to)
                          .arg(f.time));
    // 点击事件
    connect(list, &QListWidget::itemClicked, [](QListWidgetItem *item) {
        QMessageBox::information(nullptr, "航班", item->text());
    });
}

// 2. 预订机票相关功能
void MainWindow::openBookingDialog()
{
    // 1. 输入航班号
    bool ok1;
    int flightNo = QInputDialog::getInt(this, "输入", "航班号：",1,1,F.size(),1,&ok1);
    if (!ok1) return;

    // 2. 输入数量
    bool ok;
    int count = QInputDialog::getInt(this, "输入", "订票数量：", 1, 1, 100, 1, &ok);
    if (!ok) return;
    if(F[flightNo-1].remain>=count){
            F[flightNo-1].remain-=count;
            //3. 显示结果
            QMessageBox::information(this, "预订",
            QString("航班：%1\n数量：%2 成功！").arg(flightNo,count));
        }
    else QMessageBox::information(this, "预定失败",QString("当前余票不足，预定失败！"));
}

// 3. 办理退票相关功能
void MainWindow::openRefundDialog() {
    // TODO: 申请退票功能
}
// 4. 管理员相关功能
void MainWindow::openAdminLogin() {
    // TODO: 管理员登录功能
    // 登录成功后设置 adminLoggedIn = true
    // 并启用管理员相关菜单项
}
