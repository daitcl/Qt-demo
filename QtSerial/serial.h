#ifndef SERIAL_H
#define SERIAL_H

#include <QObject>
#include <QSerialPort>
#include <QSerialPortInfo>
#include "SerialInfo.h"
#include <QTimer>

class Serial : public QObject
{
    Q_OBJECT
public:
    explicit Serial(QObject *parent = nullptr);
    ~Serial(void);			//添加析构函数
    void SerialOpen();		//添加打开串口函数
    void SerialClose();		//添加关闭串口函数
    void RecvSerialConfig(Sinfo *data);//接收串口配置参数函数
    void SendData(QByteArray data, bool hexflag); //发送数据
    void RecvData(); //接收数据

private:
    QSerialPort* MySerial;  //添加串口类成员
    Sinfo *info=nullptr;    //串口配置
    QTimer *timer;          //用于定时接收串口数据
    QString InfoSet;        //存储串口配置
    QByteArray buffer;      //串口数据临时缓冲区
signals:
    void SetInfo(QString info);
    void isnoSerialOpen();
    void isRecvData(QByteArray); //发送接收数据
};

#endif // SERIAL_H
