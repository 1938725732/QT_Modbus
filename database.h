#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>

class Database
{
public:

    // 初始化数据库
    Database();

    bool CreatTable();
private:
    QSqlDatabase m_db; // 数据库连接对象



};

#endif // DATABASE_H
