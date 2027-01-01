#include "serial.h"
#include "codetype.h"

Serial::Serial(QObject *parent)
    : QObject(parent)
    ,timer(new QTimer(this)) //创建timer对象,动态分配空间，指定父对象
{
    //动态分配空间，指定父对象
    MySerial = new QSerialPort(this);


    QObject::connect(MySerial,&QSerialPort::readyRead,this,[=]{
        buffer.append(MySerial->readAll());//将读到的数据放入缓冲区
        if(buffer.size() > kMaxBufferSize){
            //超过上限立即上报，避免对端持续发数据时缓冲区无限增长
            RecvData();
        }
        else{
            timer->start(100);//设置100毫秒的延时（每来一批数据就重新计时）
        }
    });
    connect(timer,&QTimer::timeout,this,&Serial::RecvData);//timeout执行真正的读取操作

}

Serial::~Serial()
{
}

void Serial::SerialOpen()
{
    this->SerialClose();
    InfoSet.clear();//每次打开重新生成配置信息，避免重复打开时内容不断累加
    MySerial->setPortName(QString(info.comName));
    InfoSet.append(tr("串口:")); //InfoSet存储串口设置信息，发送给mainWidget
    InfoSet.append(QString(info.comName));
    if(!MySerial->open(QIODevice::ReadWrite))//用ReadWrite 的模式尝试打开串口
    {
        emit isnoSerialOpen();  //发送打开失败的标志
        return;
    }
    //设置波特率
    bool Bflag = MySerial->setBaudRate(qint32(info.baudRate));
    if(Bflag){
        InfoSet.append(tr(" 波特率:"));
        //第一个参数为int变量，第二个参数10表示转换为10进制数
        QString baudRateinfo = QString::number(int(info.baudRate),10);
        InfoSet.append(baudRateinfo);
    }
    else{
        InfoSet.append(tr("波特率:Unknown"));
    };
    //设置数据位
    switch (info.dataBits) {
    case 0:
        MySerial->setDataBits(QSerialPort::Data5);
        InfoSet.append(tr(" 数据位:5"));
        break;
    case 1:
        MySerial->setDataBits(QSerialPort::Data6);
        InfoSet.append(tr(" 数据位:6"));
        break;
    case 2:
        MySerial->setDataBits(QSerialPort::Data7);
        InfoSet.append(tr(" 数据位:7"));
        break;
    case 3:
        MySerial->setDataBits(QSerialPort::Data8);
        InfoSet.append(tr(" 数据位:8"));
        break;
    default:
        //Qt 6 已移除 UnknownDataBits，非法值不设置，保持默认
        InfoSet.append(tr(" 数据位:Unknown"));
        break;
    }
    //设置校验位
    switch (info.parity) {
    case 0:
        MySerial->setParity(QSerialPort::EvenParity);
        InfoSet.append(tr(" 校验位:Even"));
        break;
    case 1:
        MySerial->setParity(QSerialPort::MarkParity);
        InfoSet.append(tr(" 校验位:Mark"));
        break;
    case 2:
        MySerial->setParity(QSerialPort::NoParity);
        InfoSet.append(tr(" 校验位:None"));
        break;
    case 3:
        MySerial->setParity(QSerialPort::OddParity);
        InfoSet.append(tr(" 校验位:Odd"));
        break;
    case 4:
        MySerial->setParity(QSerialPort::SpaceParity);
        InfoSet.append(tr(" 校验位:Space"));
        break;
    default:
        //Qt 6 已移除 UnknownParity，非法值不设置，保持默认
        InfoSet.append(tr(" 校验位:Unknown"));
        break;
    }
    //设置停止位
    switch (info.stopBits) {
    case 0:
        MySerial->setStopBits(QSerialPort::OneStop);
        InfoSet.append(tr(" 停止位:1"));
        break;
    case 1:
        MySerial->setStopBits(QSerialPort::OneAndHalfStop);
        InfoSet.append(tr(" 停止位:1.5"));
        break;
    case 2:
        MySerial->setStopBits(QSerialPort::TwoStop);
        InfoSet.append(tr(" 停止位:2"));
        break;
    default:
        //Qt 6 已移除 UnknownStopBits，非法值不设置，保持默认
        InfoSet.append(tr(" 停止位:Unknown"));
        break;
    }
    //设置流控位
    switch (info.flowControl) {
    case 0:
        MySerial->setFlowControl(QSerialPort::NoFlowControl);
        InfoSet.append(tr(" 流控位:None"));
        break;
    case 1:
        MySerial->setFlowControl(QSerialPort::HardwareControl);
        InfoSet.append(tr(" 流控位:Hardware"));
        break;
    case 2:
        MySerial->setFlowControl(QSerialPort::SoftwareControl);
        InfoSet.append(tr(" 流控位:Software"));
        break;
    default:
        //Qt 6 已移除 UnknownFlowControl，非法值不设置，保持默认
        InfoSet.append(tr(" 流控位:Unknown"));
        break;
    }
    emit SetInfo(InfoSet);//发送串口配置信号
}

void Serial::SerialClose()
{
    if(MySerial->isOpen())//如果串口已经打开了 先给他关闭了
    {
        MySerial->clear();
        MySerial->close();
    }
    timer->stop();     //停止未到期的聚合定时器，避免关闭后还上报旧数据
    buffer.clear();
}

void Serial::RecvSerialConfig(Sinfo data)
{
    //直接按值拷贝：配置来自 GUI 线程的队列信号，工作线程只操作自己的副本
    this->info = data;
}

void Serial::SendData(QByteArray data, bool hexflag)
{
    if(data.isEmpty())
    {
        return;//没有读取到数据就退出
    }
    if(hexflag==true)
    {   //hex模式直接发送
        MySerial->write(data);
    }
    else{ //判断编码格式在发送
        data=SetCodeType(data,info.Encode); //先根据编码转换数据编码格式
        MySerial->write(data);
    }
}


void Serial::RecvData()
{
    timer->stop();//关闭定时器
    QByteArray data = buffer;//读取缓冲区数据
    buffer.clear();//清除缓冲区
    if(data.isEmpty())
    {//没有读取到串口数据就退出循环
        return ;
    }
    emit isRecvData(data);
}
