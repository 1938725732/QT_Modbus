#ifndef DEVICEMANAGER_H
#define DEVICEMANAGER_H
#include<QList>

#include"device.h"

// 设备管理器
class DeviceManager
{
public:
    DeviceManager(QWidget* parent);

    //添加设备
    void AddDevice(Device* device);
    // 查询设备
    Device * FindDevice(QString Name);

    //根据设备名称创建设备对象
    Device* GetObjectByName(QString Name);



private:

    //操作界面
    QWidget * widget;

    // 存放当前所有的设备
    QList<Device*> myDevice;


};

#endif // DEVICEMANAGER_H
