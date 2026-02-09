#include "database.h"
#include<QDebug>

Database::Database() {

    //初始化一个数据库
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    //存储路径
    m_db.setDatabaseName("./device_data.db");


}



bool Database::CreatTable(){
    //打开数据库
    if(!m_db.open()){
        qDebug()<<"数据库打开失败"<<Qt::endl;
        return false;
    }


    // 创建从站表
    QSqlQuery query(m_db);
    //存储从站参数： 从站编号 从站设备
    QString createSql = "CREATE TABLE DEVICES(devce_name TEXT NOT NULL,)";


}

