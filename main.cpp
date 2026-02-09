#include "mainwindow.h"

#include <QApplication>

#include"login.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}



/*
 * 项目启动 -> 登录验证身份
 * 主页: 最顶层: 设置
 *
 * 工业设备:
 *
 *
 *
 */
