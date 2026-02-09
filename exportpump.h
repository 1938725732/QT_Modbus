#ifndef EXPORTPUMP_H
#define EXPORTPUMP_H

#include<QDateTime>
#include <QObject>      // 必须包含，connect是QObject的成员函数
#include"device.h"

class ExportPump:public QObject,public Device
{
    Q_OBJECT


public:
    //创建设备
    ExportPump(QWidget *parent,  QString Name,int slaveId);

    // 数据解析
    void ParameterData();

    //数据采集
    void CollectData(ConnectType type) override ;
    //读输入寄存器
    void readCoilRegisters(ConnectType type);
    void readInputRegisters(ConnectType type);


    // 开关状态结构
    struct SwitchStatus {
        bool deviceFault = false;     // 设备故障
        bool dataCollecting = false;  // 数据采集
        bool deviceAlarm = false;     // 设备报警
        bool startStop = false;       // 启停控制
    };



private:

    // 原油外输泵 - 实时采集数据
    struct PumpRealData
    {
        // 压力类
        float inletPressure    = 0.0f;  // 进口压力 (MPa)
        float outletPressure   = 0.0f;  // 出口压力 (MPa)
        float currentDiff      = 0.0f;  // 当前压差 (MPa)

        // 流量类
        float instantaneousFlow = 0.0f; // 瞬时流量 (m³/h)
        float totalFlow        = 0.0f;  // 累计流量 (m³)
        float currentSpeed     = 0.0f;  // 当前流速 (m/s)

        // 电机电气类
        float motorCurrent     = 0.0f;  // 电机电流 (A)
        float motorVoltage     = 0.0f;  // 电机电压 (V)
        float activePower      = 0.0f;  // 有功功率 (kW)

        // 温度类
        float pumpTemp         = 0.0f;  // 泵体温度 (℃)
        float bearingTemp      = 0.0f;  // 轴承温度 (℃)
        float motorTemp        = 0.0f;  // 电机温度 (℃)

        // 采集时间
        QDateTime collectTime;

    }realData;

    // 设备控制状态
    struct PumpControlStatus
    {
        bool isRunning         = false; // 启停状态
        int  targetSpeed       = 0;     // 目标转速 (rpm)
        bool isCollecting      = false; // 数据采集状态
        bool hasAlarm          = false; // 报警状态
    };

    struct SwitchStatus switchStatus;

    //定时器对象
    QTimer *timer;

    int intervalMs ;//定时采集时间间隔

public :

    // 接收MainWindow信号的槽函数
    void onStartCollection(int intervalMs);
    void onStopCollection();
    void onCollectData();  // 定时器触发的数据采集
    //get函数
    struct SwitchStatus getSwitchStatus(){return this->switchStatus;}

signals:
    //线圈寄存器读取信号
    void coilRegistersReadCompleted(const struct SwitchStatus &status);
    void coilReadError(const QString &error);

};

#endif // EXPORTPUMP_H
