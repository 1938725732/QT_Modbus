#ifndef DEVICE_H
#define DEVICE_H
#include<QString>
#include<QLineSeries>
#include<QMap>
#include<QWidget.h>
#include<QModbusRtuSerialMaster>
#include<QModbusTcpClient>
#include "commend.h"
class Device
{

protected:

     //操作区域
    QWidget * targetWidget;

    QString Name;//设备名称

    //连接方式
    ConnectType connect_type;

    //连接参数
    QString connect_parameter;
    // 从站地址
    int slaveId;

    //设备状态
     DeviceState device_state;

     //采集状态
     bool PickState;

    //数据曲线
    QLineSeries * chartSeries;


    // 创建主站
    QModbusRtuSerialMaster * RtuMaster;
    QModbusTcpClient * TcpClient;

public:
    //设备名称 设备连接类型 设备连接参数  从站地址
    Device(QWidget * targetWidget,QString Name,int slaveId);

    //连接从站 参数 : 连接类型 连接参数 从站地址
    bool ConnectDevice(ConnectType type,QString ConnectMsg,int SlaveId);
    //从站断开连接 参数:
    bool DisConnectDevice();


public:
    //数据采集
    virtual void CollectData(ConnectType type);


public:
    //get set 函数
    QString GetName(){return Name;}
    DeviceState GetState(){return device_state;}
    int GetSlaved(){return slaveId;}
    bool GetPickState(){return PickState;}
    // get函数
    ConnectType getConnectType(){return  this->connect_type; }
    // set
    void SetDeviceState(DeviceState state){device_state = state;}
    void SetPickState(bool state){PickState = state;}


};

#endif // DEVICE_H
