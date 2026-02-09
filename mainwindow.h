#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include<QTreeWidgetItem>
#include<QtSerialBus/QModbusRtuSerialClient>
#include<QtSerialPort/QSerialPortInfo>
#include<QChart>
#include<QLineSeries>
#include<QDateTimeAxis>
#include<QValueAxis>
#include<QChartView>
#include<QVBoxLayout>

// 设备类
#include"device.h"
#include"devicemanager.h"
#include"exportpump.h"

QT_BEGIN_NAMESPACE
  // git测试
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:

    void on_WorkSpace_itemClicked(QTreeWidgetItem *item, int column);

    void on_btnStart_clicked();

    void on_btnStop_clicked();

    void onCoilRegistersReadCompleted(const ExportPump::SwitchStatus &status);

    void onCoilReadError(const QString &error);
//初始化
    void on_pick_btn_clicked();

private:
    // 初始化数据
    void InitSystem();
    // 初始化设备界面
    void initDeviceUI();
    // 初始化一个折线统计图
    void initLineChart();


private:
    Ui::MainWindow *ui;

    //当前设备
    Device *CurrDevice;

    //设备管理器
    DeviceManager * d_manager;

    QChart* m_chart;                  // 图表对象
    QLineSeries* m_pressureSeries;    // 井口压力折线系列
    QDateTimeAxis* m_axisX;           // X轴（时间）
    QValueAxis* m_axisY;              // Y轴（压力值）
    QChartView* m_chartView;          // 图表视图
    QVBoxLayout* m_layout; ;
};
#endif // MAINWINDOW_H
