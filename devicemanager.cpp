#include "devicemanager.h"
#include"exportpump.h"
DeviceManager::DeviceManager(QWidget* parent) {
    this->widget = parent;
}

// 添加设备
void DeviceManager::AddDevice(Device* device){
    this->myDevice.append(device);
}

Device * DeviceManager::FindDevice(QString Name){

    for(int i = 0 ; i<this->myDevice.count();i++){
        if(this->myDevice[i]->GetName() == Name)
            return this->myDevice[i];
    }
    return nullptr;
}


Device* DeviceManager::GetObjectByName(QString Name){

    if(Name == "原油外输泵"){
        return new ExportPump(this->widget,"原油外输泵",1);
    }

}
