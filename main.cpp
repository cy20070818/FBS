#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // 设置应用程序信息
    app.setApplicationName("航班票务管理系统");
    app.setOrganizationName("东北大学秦皇岛分校");

    MainWindow window;
    window.show();

    return app.exec();
}
