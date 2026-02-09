#include "wellheadmonitor.h"
#include<QLineEdit>

WellHeadMonitor::WellHeadMonitor(QWidget * targetWidget):Device(targetWidget) {

    // targetWidget->findChild<QLineEdit*>("WellPress")->setText("80");


}

//创建设备
WellHeadMonitor::WellHeadMonitor(QString Name, ConnectType connect_type,QString connect_parameter,int slaveId):Device(Name,connect_type,connect_parameter,slaveId){

}

void WellHeadMonitor::SetUI(){


}


// 数据采集
void WellHeadMonitor::RequestData(){


}
