#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include<QMap>
#include<QFile>
#include<QDir>
#include<QMessageBox>
#include<QFileInfoList>
#include<QSerialPort>
#include <QPainter>
#include <QFont>
#include<QTimer>
#include"commend.h"
#include"devicemanager.h"
#include"exportpump.h"

const QString PATH_DEVICE = "D://GraduationDesign//Slave";

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("工业设备监控");
    setFixedSize(1250,800);
    ui->StackMain->setCurrentIndex(0);

    //初始化-加载数据
    InitSystem();

    //初始化连接参数
    initDeviceUI();

    //初始化数据表格
    initLineChart();

}

MainWindow::~MainWindow()
{
    delete ui;
}

//初始化系统
void MainWindow::InitSystem(){

    //初始化设备管理器
    this->d_manager = new DeviceManager(this);


    // 读取设备数量  文件路径：D:\GraduationDesign\Slave
    QStringList DeviceNames;
    QDir dir(PATH_DEVICE);

    // 检查目录是否存在
    if(!dir.exists()){
        QMessageBox::information(this,"提示","未能找到存放设备的目录");
        return;
    }
    // 设置过滤器
    dir.setFilter(QDir::Files);
    dir.setNameFilters(QStringList()<<"*.msw"<<"*.MSW");

    // 1. 遍历顶层节点，找到“我的设备”
    QTreeWidgetItem *myDeviceItem = nullptr;
    for (int i = 0; i < ui->WorkSpace->topLevelItemCount(); ++i)
    {
        QTreeWidgetItem *topItem = ui->WorkSpace->topLevelItem(i);
        if (topItem && topItem->text(0) == "🏭 我的设备")
        {
            myDeviceItem = topItem;
            break;
        }
    }

    //获取所有的列表信息
    QFileInfoList fileInfolist = dir.entryInfoList();
    for(int i= 0  ;i<fileInfolist.count();i++){
        QString DeviceName =fileInfolist[i].fileName();
        DeviceNames.append(DeviceName);
        //将其添加到我的设备
        QTreeWidgetItem *item = new QTreeWidgetItem(myDeviceItem);
        item->setText(0,DeviceName.split(".")[0]);

        //将设备添加到设备管理器
        this->d_manager->AddDevice(this->d_manager->GetObjectByName(DeviceName.split(".")[0]));
    }

     //将设备总数显示到左下方
     ui->DeviceSum->setText(QString::number(DeviceNames.count()));
    //离线设备
     ui->OffLine->setText(QString::number(DeviceNames.count()));

}

//工作台
void MainWindow::on_WorkSpace_itemClicked(QTreeWidgetItem *item, int column)
{

    QString itemText  = item->text(column);

    //判断当前点击是否为顶级目录
    if(item->parent() == NULL){
        item->setExpanded(!item->isExpanded());
        return;
    }

    //配置界面与索引
    QMap<QString,int> map ={{"综合仪表盘",0},
        {"报警历史",1},
        {"报警规则",2},
        {"报警统计",2},
        {"原油外输泵",3}
    };
    //根据点击的菜单进行切换stackwidget
    int i = map.find(itemText).value();
    ui->StackMain->setCurrentIndex(i);

    if(i == 3){
        this->CurrDevice =d_manager->FindDevice("原油外输泵");

    }
    if(this->CurrDevice == nullptr){
        QMessageBox::information(this,"提示","切换设备失败");
    }

}


//初始化设备连接
void MainWindow::initDeviceUI(){

    QList<QSerialPortInfo> availablePorts = QSerialPortInfo::availablePorts();
    foreach (const QSerialPortInfo& port, availablePorts) {
        ui->edit_serialport->addItem(port.portName());
    }

    // 初始化波特率下拉框
    QList<QString> bite_list = { "9600","115200","57600" };
    for (auto& value : bite_list) {
        this->ui->edit_baud->addItem(value);
    }

    // 初始化奇偶校验位下拉框
    QList<QString> yan_list = { "None","Even","Odd" };
    for (auto& value : yan_list) {
        this->ui->edit_Parity->addItem(value);
    }

    //初始化停止位下拉框
    QList<QString> stop_list = { "1","1.5","2" };
    for (auto& value : stop_list) {
        this->ui->edit_stop->addItem(value);
    }
    //初始化数据为
    QList<QString> data_bit = { "8","7" };
    for (auto& value : data_bit) {
        this->ui->edit_bit->addItem(value);
    }

    // 创建TCP参数
    this->ui->edit_ip->setText("127.0.0.1");
    this->ui->edit_tcpport->setText("502");
}


//点击连接
void MainWindow::on_btnStart_clicked()
{


    ConnectType type;//连接方式
    QString connectMsg;

    // 根据不同的设备发送不同的连接信号
    if(!this->ui->ration_rtu->isChecked() && !this->ui->ration_tcp->isChecked()){
        //两个都没有选择
        QMessageBox::information(this,"连接提示","请选择连接方式");
        return;
    }
    //选择连接方式
   else if(this->ui->ration_rtu->isChecked()){
        // rtu连接
        type = ConnectType::RTU;

        // 拼接连接参数 串口号:波特率:停止位:数据位:奇偶校验
        connectMsg += this->ui->edit_serialport->currentText();
        connectMsg+=":";
        connectMsg+=this->ui->edit_baud->currentText();
        connectMsg +=":";
        connectMsg+=this->ui->edit_stop->currentText();
        connectMsg+=":";
        connectMsg +=this->ui->edit_bit->currentText();
        connectMsg+=":";
        connectMsg +=this->ui->edit_Parity->currentText();
    }
    else{
        //tcp连接 检测tcp和参数合法性和完整性
        if(this->ui->edit_ip->text().isEmpty() || this->ui->edit_tcpport->text().isEmpty()){
              QMessageBox::information(this,"连接提示","请补全TCP连接参数");
            return;
        }
        type = ConnectType::TCP;
        connectMsg +=this->ui->edit_ip->text();
        connectMsg+=":";
        connectMsg +=this->ui->edit_tcpport->text();
    }

    if( CurrDevice->ConnectDevice(type,connectMsg,1)){
        //连接成功
        if(type == ConnectType::TCP){
        this->ui->edit_ip->setEnabled(false);
        this->ui->edit_tcpport->setEnabled(false);
        this->CurrDevice->SetDeviceState(DeviceState::Online);
        }

        //离线设备数减1
        int cur_num_offline  = this->ui->OffLine->text().toInt();
        this->ui->OffLine->setText(QString::number(cur_num_offline-1));


        //调用一次线圈采集
         ExportPump* pumb = dynamic_cast<ExportPump*>(this->CurrDevice);
        // 连接线圈读取完成信号
        connect(pumb, &ExportPump::coilRegistersReadCompleted,
                this, &MainWindow::onCoilRegistersReadCompleted);

        // 连接错误信号
        connect(pumb, &ExportPump::coilReadError,
                this, &MainWindow::onCoilReadError);

         if(pumb){
             pumb->readCoilRegisters(type);
        }

    }


    //如果设备没有离线  在线或故障
    if(this->CurrDevice->GetState() != DeviceState::Offline){

        this->ui->connect_state->setText("已连接");
        if(this->CurrDevice->getConnectType() ==ConnectType::RTU){
            this->ui->transport_type->setText("RTU");
        }
         else{
            this->ui->transport_type->setText("TCP");
        }

        this->ui->ip_port->setText(QString::number(this->CurrDevice->GetSlaved()));

        }
}

  //断开连接
void MainWindow::on_btnStop_clicked()
{
    //先判断从站连接情况
    if(this->CurrDevice->DisConnectDevice()){

        if(this->CurrDevice->getConnectType() ==ConnectType::TCP){
            this->ui->edit_ip->setEnabled(true);
            this->ui->edit_tcpport->setEnabled(true);
        }

        this->CurrDevice->SetDeviceState(DeviceState::Offline);


        //更新组件
        this->ui->connect_state->setText("未连接");
        this->ui->transport_type->setText("RTU/TCP");
        this->ui->ip_port->setText("Address");
        this->ui->pick_label->setText("未采集");
        this->ui->pick_btn->setText("启动");
        // 采集状态更改 发生信号 关闭采集定时器

        //离线设备数加1
        int cur_num_offline  = this->ui->OffLine->text().toInt();
        this->ui->OffLine->setText(QString::number(cur_num_offline+1));//数量加1

        //判断设备是否故障


        QMessageBox::information(this,"断开连接","断开连接成功");
    }else{
    QMessageBox::information(this,"断开连接","断开连接失败");
    }
}

// 初始化折线统计图
void MainWindow::initLineChart()
{




    // 1. 创建折线系列（井口压力）
    m_pressureSeries = new QLineSeries();
    QPen pen(QColor(0, 120, 215)); // 蓝色折线
    pen.setWidth(2);
    m_pressureSeries->setPen(pen);
    m_pressureSeries->setPointsVisible(false); // 去掉点标记

    // 2. 创建图表并添加系列
    m_chart = new QChart();
    m_chart->addSeries(m_pressureSeries);
    m_chart->legend()->setVisible(false);
    m_chart->setMargins(QMargins(0, 0, 0, 0)); // 去掉图表边距
    m_chart->setTitle(""); // 清空标题

    // 方案1：完全透明（推荐，和父容器背景融合）
    m_chart->setBackgroundBrush(Qt::transparent);
    m_chart->setPlotAreaBackgroundBrush(Qt::transparent);
    // 3. X轴（时间轴）
    m_axisX = new QDateTimeAxis();
    m_axisX->setTitleText("时间");
    m_axisX->setFormat("mm:ss");
    m_axisX->setTickCount(10);
    m_axisX->setLabelsFont(QFont("Microsoft YaHei", 8));
    m_axisX->setLabelsBrush(QColor(200, 200, 200)); // 时间文字浅灰
    m_axisX->setLinePen(QPen(QColor(180, 180, 180), 1));
    m_axisX->setGridLinePen(QPen(QColor(80, 80, 100), 1, Qt::DashLine));
    m_chart->addAxis(m_axisX, Qt::AlignBottom);
    m_pressureSeries->attachAxis(m_axisX);

    // 4. Y轴（压力值）
    m_axisY = new QValueAxis();
    // m_axisY->setTitleText("压力(MPa)");
    m_axisY->setRange(0, 10);
    m_axisY->setTickCount(10);
    m_axisY->setLabelsFont(QFont("Microsoft YaHei", 8));
    m_axisY->setLabelsBrush(QColor(200, 200, 200)); // 压力文字浅灰
    m_axisY->setLinePen(QPen(QColor(180, 180, 180), 1));
    m_axisY->setGridLinePen(QPen(QColor(80, 80, 100), 1, Qt::DashLine));
    m_chart->addAxis(m_axisY, Qt::AlignLeft);
    m_pressureSeries->attachAxis(m_axisY);

    // 5. 图表视图
    m_chartView = new QChartView(m_chart);
    m_chartView->setRenderHint(QPainter::Antialiasing);
    m_chartView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    // ✅ 关键：让图表视图背景也透明
    m_chartView->setBackgroundBrush(Qt::transparent);

    // 6. 布局
    m_layout = new QVBoxLayout(ui->well_charline_widget);
    m_layout->addWidget(m_chartView);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);
    ui->well_charline_widget->setLayout(m_layout);
}


//数据采集
void MainWindow::on_pick_btn_clicked()
{
    //先判断设备是否连接
    switch(this->CurrDevice->GetState()){
    case DeviceState::Fault:
        QMessageBox::information(this,"提示","设备故障,采集失败");
        break;
    case DeviceState::Offline:
        QMessageBox::information(this,"提示","设备离线中...");
        break;
    case DeviceState::Online:
        if(!this->CurrDevice->GetPickState()){
            this->ui->pick_label->setText("采集中");
            this->ui->pick_btn->setText("停止");
            // 调用采集函数
            qDebug()<<this->CurrDevice->GetName();
            if(this->CurrDevice->GetName() == "原油外输泵"){
                ExportPump * pumb = dynamic_cast<ExportPump *>(this->CurrDevice);
                if(pumb){
                    //设置采集间隔默认值 采集开始
                    pumb->onStartCollection(1000);
                    pumb->CollectData(this->CurrDevice->getConnectType());
                }
            }

        }else{
            this->ui->pick_label->setText("未采集");
            this->ui->pick_btn->setText("启动");
            //采集结束
            ExportPump * pumb = dynamic_cast<ExportPump *>(this->CurrDevice);
            if(pumb){
                pumb->onStopCollection();
            }
        }
        this->CurrDevice->SetPickState(!this->CurrDevice->GetPickState());
    }
}

//槽函数 当线圈寄存器异步读取完毕
void MainWindow::onCoilRegistersReadCompleted(const ExportPump::SwitchStatus &status){
    // 更新UI
    if(status.deviceFault){  // 设备故障
        int curBadDevice = ui->badDevice->text().toInt();
        ui->badDevice->setText(QString::number(curBadDevice + 1));
    } else {
        // 在线设备数+1
        int cur_num_online = ui->OnLine->text().toInt();
        ui->OnLine->setText(QString::number(cur_num_online + 1));
    }
}

void MainWindow::onCoilReadError(const QString &error)
{
    QMessageBox::warning(this, "读取错误", error);
}






























