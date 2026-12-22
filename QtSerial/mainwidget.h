#ifndef MAINWIDGET_H
#define MAINWIDGET_H

#include <QWidget>
#include "serial.h"  //添加自定义类serial头文件
#include <QThread>   //添加线程类QThread头文件
#include <QStringList>
#include <QIntValidator>
#include <QSerialPortInfo>	 //添加串口信息的头文件
#include <QMessageBox>   //添加信号框头文件
#include "SerialInfo.h"
#include <QByteArray>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWidget; }
QT_END_NAMESPACE

class MainWidget : public QWidget
{
    Q_OBJECT

public:
    MainWidget(QWidget *parent = nullptr);
    ~MainWidget();
    QThread *t1;    //1.创建子线程对象
    Serial *m_work; //2.创建任务类对象
    void initUI();  //初始化UI界面参数，如设置QCombobox的item和设置QSS样式。
    void getportInfo(); //得到可用的串口列表。
    void message(const char *str); //重新封装QMessageBox函数
    void getComboBoxInfo(); //获取ComboBox配置参数
    void updataComboBox(); //更新ComboBox配置参数
    void SerialOpen();  //打开串口函数
    void SerialClose(); //关闭串口函数
    void limitHexinput();//限制输入格式为16进制输入
    void getTxedit();//获取Txedit的内容
    void saveFile(const QString &s); //保存文件
    void txEditchanged();
    void AutoSendData(); //自动发送函数
    void initCheckbox();
    QByteArray addEnter(QByteArray);

private:
    Ui::MainWidget *ui;
    QIntValidator* isBaudRateRange;//设置波特率输入范围
    QStringList portStringList; //保存当前可用的串口号
    QIntValidator* aIntValidator; //限定波特率下拉框只能输入数字，最高为1M
    Sinfo *info=nullptr; //设置串口配置的参数
    QTimer *sendTimer;
    qint32 portNum=0;
    qint32 txEditnum=0;
    QByteArray TxBuff=nullptr; //TX缓冲区
    QByteArray txData=nullptr;
    QByteArray rxData=nullptr;
    bool timeFlag=false; //时间戳标志位
    bool hexrxFlag=false; //16进制接收标志位
    bool hextxFlag=false; //16进制发送标志位
    bool aeFlag=false; //加入换行符标志位
    bool awFlag=false; //自动换行标志位
    bool trFlag=false; //定时发送标志位


signals:
    void SendSerialConfig(Sinfo *info);  //发送串口配置信号
    void isCloseSerial();             //发送关闭串口信号
    void isOpenSerial();              //发送打开串口信号
    void checkBoxChanged(int,bool);
    void isportInfo();
    void ishexModel();
    void istimeModel();
    void isSendData(QByteArray,bool);
};
#endif // MAINWIDGET_H
