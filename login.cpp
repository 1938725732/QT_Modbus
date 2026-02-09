#include "login.h"
#include "ui_login.h"
#include"QMessageBox"
#include"mainwindow.h"
Login::Login(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Login)
{
    ui->setupUi(this);

    setFixedSize(813,510);
}

Login::~Login()
{
    delete ui;
}

void Login::on_ok_clicked()
{
   //获取工号密码
    QString id = this->ui->idEdit->text();
    QString psd= this->ui->psdEdit->text();

    //从数据库验证
    if(id == "admin" && psd == "123456"){
        // 登陆成功
        MainWindow page;
        page.show();
        exec();

    }else if(id.isEmpty() || psd.isEmpty()){

        QMessageBox::information(this,"系统登录","请将信息填写完整");
    }
        else{
        QMessageBox::information(this,"系统登录","账号或密码错误");
    }
    return;
}

