#include "mainwindow.h"
#include <QMenu>
#include <QMenuBar>
#include <QLabel>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setFixedSize(600, 400);
    setWindowTitle("航班票务管理系统");

    setupStatusBar();
    setupMenuBar();
    setupCentralWidget();
}

MainWindow::~MainWindow() {}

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

}

// 2. 预订机票相关功能
void MainWindow::openBookingDialog() {
    // TODO: 新预订功能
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
