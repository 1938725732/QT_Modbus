#include "device.h"

#include<QMessageBox>

//创建设备所需要的参数
Device::Device(QWidget* targetWidget, QString Name,int slaveId):targetWidget(targetWidget){
    this->Name = Name;
    this->slaveId = slaveId;
    this->device_state = DeviceState::Offline;
    PickState = false;
}

//从站连接
bool Device::ConnectDevice(ConnectType type,QString ConnectMsg,int SlaveId){

    //设备故障和设备在线说明设备已经被连接
    if(this->device_state !=DeviceState::Offline){
        //发信号给主页面 提示当前设备已连接
        QMessageBox::information(this->targetWidget,"连接提示","当前设备已连接从站");
        return false;
    }

    //开始连接从站
    if(type == ConnectType::RTU){
        //解析字符串 串口号:波特率:停止位:数据位:奇偶校验
        QStringList str_list = ConnectMsg.split(":");

        if(str_list.count() != 5){
            //EMIT:数据解析失败
            QMessageBox::information(this->targetWidget,"提示","参数解析失败");
            return false;
        }

        this->RtuMaster = new QModbusRtuSerialMaster(nullptr);

        RtuMaster->setConnectionParameter(QModbusDevice::SerialPortNameParameter,str_list[0]);
        RtuMaster->setConnectionParameter(QModbusDevice::SerialBaudRateParameter,str_list[1]);
        RtuMaster->setConnectionParameter(QModbusDevice::SerialStopBitsParameter,str_list[2]);
        RtuMaster->setConnectionParameter(QModbusDevice::SerialDataBitsParameter,str_list[3]);
        RtuMaster->setConnectionParameter(QModbusDevice::SerialParityParameter,str_list[4]);

        //连接
        if(this->RtuMaster->connectDevice()){
            this->device_state = DeviceState::Online;//需要在寄存器中存储是否故障
            // 读出故障数据 如果没有故障 则设置左下状态为在线数+1 如果故障则设置故障数+1
            this->connect_type =ConnectType::RTU;
            this->connect_parameter = ConnectMsg;
            this->slaveId = SlaveId;
            QMessageBox::information(this->targetWidget,"提示","连接成功");
            return true;

        }else{
            //连接失败
            QMessageBox::information(this->targetWidget,"提示","连接失败");
            return false;
        }



    }else{//TCP连接
        // 解析字符串 IP:Port
        //解析字符串 串口号:波特率:停止位:数据位:奇偶校验
        QStringList str_list = ConnectMsg.split(":");

        if(str_list.count() != 2){
            //EMIT:数据解析失败
            QMessageBox::information(this->targetWidget,"连接提示","TCP数据解析失败");
            return false;
        }

        //创建TCP Client

        this->TcpClient = new QModbusTcpClient(nullptr);
        this->TcpClient->setConnectionParameter(QModbusDevice::NetworkAddressParameter,str_list[0]);
        this->TcpClient->setConnectionParameter(QModbusDevice::NetworkPortParameter,str_list[1]);


        //连接
        if(this->TcpClient->connectDevice()){
            this->device_state = DeviceState::Online;//需要在寄存器中存储是否故障
            // 读出故障数据 如果没有故障 则设置左下状态为在线数+1 如果故障则设置故障数+1
            this->connect_type =ConnectType::TCP;
            this->connect_parameter = ConnectMsg;
             this->slaveId = SlaveId;//存储从站ID
            QMessageBox::information(this->targetWidget,"连接提示","TCP连接成功");
             return true;
        }else{
            //连接失败
            QMessageBox::information(this->targetWidget,"连接提示","TCP连接失败");
            return false;
        }

    }
    return false;
}

//断开与从站的连接
bool Device::DisConnectDevice(){
    if(this->device_state != DeviceState::Offline){
        if(this->RtuMaster && this->RtuMaster->state() == QModbusDevice::ConnectedState){
            //rtu 已连接
            this->RtuMaster->disconnectDevice();
            delete this->RtuMaster;
            this->RtuMaster = nullptr;
        }

        if(this->TcpClient && this->TcpClient->state() == QModbusDevice::ConnectedState){
            //tcp 已连接
            this->TcpClient->disconnectDevice();
            delete this->TcpClient;
            this->TcpClient = nullptr;

        }

        this->device_state = DeviceState::Offline; //左下状态需要变更

        //更新组件 显示当前连接已断开

        return true;//断开连接成功
    }


    return false;//断开连接失败

}


void Device::CollectData(ConnectType type){

}












