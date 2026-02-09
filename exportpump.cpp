#include "exportpump.h"
#include"QMessageBox"
#include <QModbusTcpClient>
#include <QModbusDataUnit>
#include <QModbusReply>
#include <QMutexLocker>
#include <QDebug>
#include<QLineEdit>
#include<QLabel>
#include <QMetaObject>  // 元对象系统支持
#include<QTimer>

ExportPump::ExportPump(QWidget *parent,QString Name,int slaveId):
    Device(parent, Name,slaveId){

    timer = new QTimer(this);
    connect(timer,&QTimer::timeout,this,&ExportPump::onCollectData);
}

// 接收MainWindow的启动信号
void ExportPump::onStartCollection(int intervalMs)
{
    if (intervalMs < 100) intervalMs = 100;  // 最小间隔100ms
    if (!timer->isActive()) {
        timer->start(intervalMs);
    }
}


void ExportPump::onStopCollection()
{
    if (timer->isActive()) {
        timer->stop();
        qDebug() << "停止定时采集";
    }
}

void ExportPump::onCollectData()
{
    qDebug() << "定时采集触发，执行数据采集...";
    CollectData(this->connect_type);  // 调用你的原始CollectData函数
}


void ExportPump::CollectData(ConnectType type)
{
    // 检查连接状态
    if (type == ConnectType::RTU) {
        if (!RtuMaster || RtuMaster->state() != QModbusDevice::ConnectedState) {
            qDebug() << "RTU设备未连接";
            return;
        }
    } else {
        if (!TcpClient || TcpClient->state() != QModbusDevice::ConnectedState) {
            qDebug() << "TCP设备未连接";
            return;
        }
    }
    readInputRegisters(type);
    readCoilRegisters(type);

}

void ExportPump::readCoilRegisters(ConnectType type){

    // 读取开关状态 - 功能码 0x01
    int coilStartAddr = 0;     // 图片显示地址从00000开始
    int coilCount = 4;        // 读取个线圈
    QModbusDataUnit coilUnit(QModbusDataUnit::Coils, coilStartAddr, coilCount);

    QModbusReply* coilReply = nullptr;

    if (type == ConnectType::RTU) {
        coilReply = RtuMaster->sendReadRequest(coilUnit, slaveId);
    } else {
        coilReply = TcpClient->sendReadRequest(coilUnit, slaveId);
    }

    if (coilReply) {
        connect(coilReply, &QModbusReply::finished, this, [=]() {
            QModbusReply* finishedReply = qobject_cast<QModbusReply*>(sender());
            if (!finishedReply) {
                qDebug() << "无法获取线圈读取的reply对象";
                return;
            }

            if (finishedReply->error() != QModbusDevice::NoError) {
                qDebug() << "读线圈寄存器失败：" << finishedReply->errorString();
                emit coilReadError(finishedReply->errorString());
                finishedReply->deleteLater();
                return;
            }

            // 处理线圈数据
            QModbusDataUnit result = finishedReply->result();
            QVector<quint16> coils = result.values();

            // 更新开关状态
            if (coils.size() >= 4) {
                switchStatus.deviceFault = (coils[0] == 1);    // 设备故障
                switchStatus.dataCollecting = (coils[1] == 1); // 数据采集
                switchStatus.deviceAlarm = (coils[2] == 1);    // 设备报警
                switchStatus.startStop = (coils[3] == 1);      // 启停控制
            }
            qDebug()<<switchStatus.deviceFault;
            emit coilRegistersReadCompleted(switchStatus);
            finishedReply->deleteLater();
        });
    } else {
        qDebug() << "发送线圈读取请求失败";
        emit coilReadError("发送线圈读取请求失败");
    }
}
void ExportPump::readInputRegisters(ConnectType type){
    // 读输入寄存器3X
    int beginAddr = 30000;
    int unitCount = 11;
    QModbusDataUnit inputUnit(QModbusDataUnit::InputRegisters, beginAddr, unitCount);

    QModbusReply* reply = nullptr;

    if (type == ConnectType::RTU) {
        reply = RtuMaster->sendReadRequest(inputUnit, slaveId);
    } else {
        reply = TcpClient->sendReadRequest(inputUnit, slaveId);
    }

    if (reply) {
        connect(reply, &QModbusReply::finished, this, [=]() {
            // 关键修复：通过sender()获取reply
            QModbusReply* finishedReply = qobject_cast<QModbusReply*>(sender());
            if (!finishedReply) {
                qDebug() << "无法获取reply对象";
                return;
            }

            // 1. 先检查错误
            if (finishedReply->error() != QModbusDevice::NoError) {
                qDebug() << "读输入寄存器失败：" << finishedReply->errorString();
                finishedReply->deleteLater();
                return;
            }

            // 2. 获取数据
            QModbusDataUnit result = finishedReply->result();
            QVector<quint16> regs = result.values();

            // 3. 解析数据
            if (regs.size() >= 10) {
                realData.inletPressure = regs[0] * 0.001f;  // 进口压力
                realData.outletPressure = regs[1] * 0.001f; // 出口压力
                realData.instantaneousFlow = regs[2] * 0.1f; // 瞬时流量
                realData.motorCurrent = regs[3] * 0.1f;    // 电机电流
                realData.pumpTemp = regs[4] * 0.1f;       // 泵体温度
                realData.bearingTemp = regs[5] * 0.1f;    // 轴承温度
                realData.motorVoltage = regs[6] * 1.0f;   // 电机电压
                realData.motorTemp = regs[7] * 0.1f;      // 电机温度
                realData.totalFlow = regs[8] * 1.0f;      // 累计流量
                realData.currentSpeed = regs[9] * 0.01f;  // 当前流速

                // 计算值
                realData.currentDiff = realData.outletPressure - realData.inletPressure;
                realData.activePower = 1.732f * realData.motorVoltage *
                                       realData.motorCurrent * 0.85f / 1000.0f;
                realData.collectTime = QDateTime::currentDateTime();

                qDebug() << "采集实时数据成功：" << realData.collectTime.toString();
                // 解析数据
                ParameterData();
            }

            // 4. 清理资源
            finishedReply->deleteLater();
        });
    } else {
        qDebug() << "发送读取请求失败";
    }
}

void ExportPump::ParameterData(){
    // 确保 targetWidget 不为空（防止空指针崩溃）
    if (!this->targetWidget) {
        qDebug() << "targetWidget 为空，无法更新参数界面";
        return;
    }

    // --------------------------
    // 1. 定义「编辑框名-数据-单位」映射表
    // 格式：{编辑框名, {数据值, 单位}}
    // --------------------------
    QMap<QString, QPair<float, QString>> dataMap;
    dataMap.insert("parameter_1",  {realData.inletPressure,    "MPa"});    // 进口压力
    dataMap.insert("parameter_2",  {realData.outletPressure,   "MPa"});    // 出口压力
    dataMap.insert("parameter_3",  {realData.currentDiff,      "MPa"});    // 当前压差
    dataMap.insert("parameter_4",  {realData.instantaneousFlow,"m³/h"});   // 瞬时流量
    dataMap.insert("parameter_5",  {realData.totalFlow,        "m³"});     // 累计流量
    dataMap.insert("parameter_6",  {realData.currentSpeed,     "m/s"});    // 当前流速
    dataMap.insert("parameter_7",  {realData.motorCurrent,     "A"});      // 电机电流
    dataMap.insert("parameter_8",  {realData.motorVoltage,     "V"});      // 电机电压
    dataMap.insert("parameter_9",  {realData.activePower,      "kW"});     // 有功功率
    dataMap.insert("parameter_10", {realData.pumpTemp,         "℃"});      // 泵体温度
    dataMap.insert("parameter_11", {realData.bearingTemp,      "℃"});      // 轴承温度
    dataMap.insert("parameter_12", {realData.motorTemp,        "℃"});      // 电机温度

    // --------------------------
    // 2. 遍历映射表，填充每个编辑框
    // --------------------------
    for (auto it = dataMap.begin(); it != dataMap.end(); ++it) {
        QString editName = it.key();          // 编辑框名（如 edit_1）
        float value = it.value().first;       // 数据值
        QString unit = it.value().second;     // 单位

        // 通过对象属性动态获取编辑框
        QLineEdit* edit = this->targetWidget->findChild<QLineEdit*>(editName);
        if (edit) {
            // 设置文本：保留对应小数位 + 单位
            if (unit == "MPa") {
                edit->setText(QString::number(value, 'f', 2) + " " + unit); // 压力保留2位小数
            } else if (unit == "℃" || unit == "A") {
                edit->setText(QString::number(value, 'f', 1) + " " + unit); // 温度/电流保留1位
            } else if (unit == "m³") {
                edit->setText(QString::number(value, 'f', 0) + " " + unit); // 累计流量保留整数
            } else {
                edit->setText(QString::number(value, 'f', 2) + " " + unit); // 其他保留2位
            }
        } else {
            qDebug() << "未找到编辑框：" << editName;
        }
    }

    QLabel* editCollectTime = this->targetWidget->findChild<QLabel*>("pick_time");
    if (editCollectTime) {
        editCollectTime->setText(realData.collectTime.toString("yyyy-MM-dd HH:mm:ss"));
    }
}
