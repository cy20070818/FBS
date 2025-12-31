#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // 查询航班
    void openFlightSearch();

    // 预订机票
    void openBookingDialog();

    // 办理退票
    void openRefundDialog();

    // 管理员
    void openAdminLogin();
private:
    void init_data();
    void setupMenuBar();
    void setupStatusBar();
    void setupCentralWidget();

    bool adminLoggedIn = false;  // 管理员登录状态
};

#endif // MAINWINDOW_H
