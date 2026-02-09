#ifndef COMMEND_H
#define COMMEND_H
#include<QtSerialPort/QSerialPortInfo>

// 设备状态
enum class DeviceState {
    Online,   // 在线
    Offline,  // 离线
    Fault     // 故障
};

//连接方式
enum class ConnectType {RTU,TCP};

//所有设备
enum class DeviceType {
    ExportPump,    // 原油外输泵
    Valve,         // 阀门
    FlowMeter,     // 流量计
    PressureGauge, // 压力表
    Unknown        // 未知类型
};

inline QString DeviceTypeToString(DeviceType type) {
    switch (type) {
    case DeviceType::ExportPump: return "原油外输泵";
    case DeviceType::Valve: return "阀门";
    case DeviceType::FlowMeter: return "流量计";
    case DeviceType::PressureGauge: return "压力表";
    default: return "未知设备";
    }
}


// 辅助函数：字符串转枚举（用于配置解析）
inline DeviceType StringToDeviceType(const QString& str) {
    if (str == "原油外输泵") return DeviceType::ExportPump;
    if (str == "阀门") return DeviceType::Valve;
    if (str == "流量计") return DeviceType::FlowMeter;
    if (str == "压力表") return DeviceType::PressureGauge;
    return DeviceType::Unknown;
}

#endif // COMMEND_H
