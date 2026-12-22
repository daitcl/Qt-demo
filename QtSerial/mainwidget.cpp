#include "mainwidget.h"
#include "ui_mainwidget.h"
#include "serial.h"
#include <QDebug>
#include <QIcon>
#include <QTextBlock>
#include <QMessageBox>
#include "codetype.h"
#include <QDateTime>
#include <QProcessEnvironment>
#include <QFileDialog>

MainWidget::MainWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainWidget)
{
    ui->setupUi(this);

    //0.初始化ui界面;配置qss样式
    initUI();
    //1.创建子线程对象，动态分配空间，指定父对象
    t1 = new QThread(this);
    //2.创建任务类对象,动态分配空间，不能指定父对象
    m_work = new Serial;//防止内存泄漏,关闭窗口时 delete m_work;
    //3.将任务对象移动到某个子线程中
    m_work->moveToThread(t1);
    //4.获取串口设备信息
    getportInfo();
    //添加更新按钮信号与槽，用于更新串口设备信息
    connect(ui->upBtn,&QPushButton::clicked,this,&MainWidget::getportInfo);
    //5.获取串口参数配置数组
    getComboBoxInfo();
    //添加串口参数数组的信号与槽，用于更新串口参数配置数组
    updataComboBox();
    //设置checkbox参数
    initCheckbox();
    //6.打开线程并运行m_work的SerialOpen()和SerialClose()
    connect(ui->OpenComBtn,&QPushButton::clicked,this,[=]{
        this->SerialOpen();
        t1->start();
    });
    qRegisterMetaType<Sinfo>("Sinfo");
    //添加传递串口参数配置的信号与槽，用于传递串口参数配置
    connect(this,&MainWidget::SendSerialConfig,m_work,&Serial::RecvSerialConfig);
    //添加打开串口的信号与槽，用于打开串口
    connect(this,&MainWidget::isOpenSerial,m_work,&Serial::SerialOpen);
    //添加串口打开失败标志
    connect(m_work,&Serial::isnoSerialOpen,this,[=](){
        message("串口不存在，或被占用!");
        ui->OpenComBtn->setText(tr("打开串口"));
        ui->Info->clear();
    });
    //添加关闭串口的信号与槽，用于释放串口
    connect(this,&MainWidget::isCloseSerial,m_work,&Serial::SerialClose);
    //7.从m_work处传递回来的Serialinfo显示在ui界面上
    connect(m_work,&Serial::SetInfo,this,[=](QString info){
        ui->Info->setText(info);
    });
    //8.获取需要发送的内容，通过串口发送出去
    ui->TxEdit->setAcceptRichText(false);//禁用富文本输入
    connect(ui->TxEdit,&QTextEdit::textChanged,this,[=](){
        if(hextxFlag==true)   //hex模式
        {
            limitHexinput(); //限制输入
        }
        getTxedit(); //获取内容
    });
    connect(ui->TxBtn,&QPushButton::clicked,this,[=](){
        if((hextxFlag==true)&&(txEditnum%3==1))
        {//hex模式
            qDebug() << "txData.length1 " << txData.length();
            message("请在最后1位前补零！");
            return ;
        }
        qDebug() << "txData.length " << txData.length();
        emit isSendData(addEnter(txData),hextxFlag); //发送数据以及hex标志位信号
    });
    //传递数据给m_work,用于串口发送
    connect(this,&MainWidget::isSendData,m_work,&Serial::SendData);
    //切换为hex模式时清空发送区
    connect(this,&MainWidget::ishexModel,this,[=](){
        if(hextxFlag==true){
            ui->AEBox->setDisabled(true);
            ui->AEBox->setCheckState(Qt::Unchecked);
            aeFlag=0;
        }
        else{
            ui->AEBox->setEnabled(true);
            ui->AEBox->setCheckState(Qt::Unchecked);
            aeFlag=0;
        }
        txEditchanged();
        getTxedit();    //更新数据
    });
    //添加自动发送
    sendTimer = new QTimer;
    AutoSendData();
    connect(this,&MainWidget::istimeModel,this,[=]{
        if(trFlag==true){
            sendTimer->setInterval(ui->TVBox->value());
            sendTimer->start();
            ui->TVBox->setDisabled(true);
            ui->TxBtn->setDisabled(true);
        }
        else
        {
            sendTimer->stop();
            ui->TVBox->setEnabled(true);
            ui->TxBtn->setEnabled(true);
        }
    });
    //添加发送清理按钮信号与槽，用于清理发送区数据
    connect(ui->ClearTxBtn,&QPushButton::clicked,this,[=](){
        ui->TxEdit->clear();
    });
    //9.添加接收数据
    connect(m_work,&Serial::isRecvData,this,[=](QByteArray data){
        ui->RxEdit->moveCursor(QTextCursor::End);
        if(hexrxFlag==true){
            ui->RxEdit->insertPlainText(data.toHex(' ').toUpper());
            ui->RxEdit->insertPlainText(" ");
        }
        else{
            if(timeFlag==true){
                //currentDateTime() 可以获取当前系统时间
                QDateTime time = QDateTime::currentDateTime();
                //将时间对面按照一定的格式转换为字符串对象
                QString str = time.toString("[yyyy/MM/dd hh:mm:ss]");
                ui->RxEdit->moveCursor(QTextCursor::End);
                ui->RxEdit->insertPlainText(str);
            }
            if(awFlag==true){
                ui->RxEdit->moveCursor(QTextCursor::End);
                ui->RxEdit->insertPlainText("\n");
            }
            data=GetCodeType(data,info->Encode);
            ui->RxEdit->insertPlainText(data);
        }
    });
    //添加接收清理按钮信号与槽，用于清理接收区数据
    connect(ui->ClearRxBtn,&QPushButton::clicked,this,[=](){
        ui->RxEdit->clear();

    });
    //10.保存数据
    connect(ui->SaveRxBtn,&QPushButton::clicked,this,[=](){
        saveFile(ui->RxEdit->toPlainText());
    });
    qDebug() << "GUI的线程的线程地址: " << QThread::currentThread();

}

MainWidget::~MainWidget()
{
    delete ui;
    delete m_work;  //关闭时释放内存空间
    delete isBaudRateRange;
    delete info;
    delete sendTimer;
    delete aIntValidator;
    delete info;
}

void MainWidget::initCheckbox()
{
    //时间戳标志位
    connect(ui->TimeBox,&QCheckBox::stateChanged,this,[=](){
        if(ui->TimeBox->isChecked())
            timeFlag=true;
        else
            timeFlag=false;
    });
    //16进制接收标志位
    connect(ui->HexRxBox,&QCheckBox::stateChanged,this,[=](){
        if(ui->HexRxBox->isChecked())
        {
            hexrxFlag =true;
            ui->TimeBox->setDisabled(true);
            ui->TimeBox->setCheckState(Qt::Unchecked);
            timeFlag=false;
            ui->AWBox->setDisabled(true);
            ui->AWBox->setCheckState(Qt::Unchecked);
            awFlag=false;
        }
        else
        {
            hexrxFlag =false;
            ui->TimeBox->setEnabled(true);
            ui->AWBox->setEnabled(true);
        }
    });
    //16进制发送标志位
    connect(ui->HexTxBox,&QCheckBox::stateChanged,this,[=](){
        if(ui->HexTxBox->isChecked())
            hextxFlag =true;
        else
            hextxFlag =false;
        emit ishexModel();
    });
    //自动换行标志位
    connect(ui->AWBox,&QCheckBox::stateChanged,this,[=](){
        if(ui->AWBox->isChecked())
            awFlag =true;
        else
            awFlag =false;
    });
    //定时发送标志位
    connect(ui->TRBox,&QCheckBox::stateChanged,this,[=](){
        if(ui->TRBox->isChecked())
            trFlag =true;
        else
            trFlag =false;

        emit istimeModel();
    });
    //加入换行符标志位
    connect(ui->AEBox,&QCheckBox::stateChanged,this,[=]{
        if(ui->AEBox->isChecked())
            aeFlag =true;
        else
            aeFlag =false;
    });
}

void MainWidget::initUI()
{
    QStringList baudrateList; //设置波特率列表
    baudrateList<<"1200"<<"2400"<<"4800"<<"9600"<<"19200"<<"38400"
               <<"57600"<<"115200";
    ui->comBaudRate->addItems(baudrateList); //将设置的Item加入到列表中
    ui->comBaudRate->setEditable(true); //设置可以手动输入波特率
    //限定波特率手动输入时只能输入数字且范围为(0, 1000000)即最高1M
    isBaudRateRange= new QIntValidator; //防止内存泄漏,关闭窗口时 delete aIntValidator;
    isBaudRateRange->setRange(0, 1000000);
    ui->comBaudRate->setValidator(isBaudRateRange);
    ui->comBaudRate->setCurrentIndex(3);  //设置默认显示第4个即9600(从0开始)

    QStringList databitsList; //设置数据位列表，根据串口中配置顺序设置。
    databitsList<<"5"<<"6"<<"7"<<"8";
    ui->comDataBits->addItems(databitsList); //将设置的Item加入到列表中
    ui->comDataBits->setCurrentIndex(3);  //设置默认显示第4个即8bit(从0开始)

    QStringList parityList; //设置校验位列表，根据串口中配置顺序设置。
    parityList<<"Even"<<"Mark"<<"None"<<"Odd"<<"Space";
    ui->comParity->addItems(parityList); //将设置的Item加入到列表中
    ui->comParity->setCurrentIndex(2);  //设置默认显示第3个即None(从0开始)

    QStringList stopbitsList; //设置停止位列表，根据串口中配置顺序设置。
    stopbitsList<<"1"<<"1.5"<<"2";
    ui->comStopBits->addItems(stopbitsList); //将设置的Item加入到列表中
    ui->comStopBits->setCurrentIndex(0);  //设置默认显示第1个即1bit(从0开始)

    QStringList encodeList; //设置编码格式列表，根据编码格式中配置顺序设置。
    encodeList<<"ASCII"<<"UTF8"<<"UTF16"<<"GBK"<<"Big5"<<"ShiftJIS";
    ui->comEncode->addItems(encodeList); //将设置的Item加入到列表中
    ui->comEncode->setCurrentIndex(0);  //设置默认显示第1个即ASCII(从0开始)

}
void MainWidget::getportInfo()
{
    qint32 comCnt=0; //保存当前可用的串口数量
    QStringList portStringList; //保存当前可用的串口列表

    if(portStringList.length()!=0)
    {
        portStringList.clear();//检测portStringList内容当不为空时清除再次调用时使用
    }
    if(ui->comPortName->count()!=0)
    {
        ui->comPortName->clear();//检测comPortName的列表数量当不为空时清除再次调用时使用
    }
    //获取串口设备数量
    comCnt = QSerialPortInfo::availablePorts().length();
    if(comCnt!=0)
    {
        //获取串口信息
        foreach (const QSerialPortInfo &qspinfo, QSerialPortInfo::availablePorts())
        {
            portStringList+=qspinfo.portName();
        }
        ui->comPortName->addItems(portStringList);
    }
    else{
        message("未检测到串口!");
    }
}

void MainWidget::message(const char *str)
{
    QMessageBox msgBox;
    msgBox.setText(tr(str));
    msgBox.exec();
}

void MainWidget::getComboBoxInfo()
{
    if(info!=nullptr)   //删除原先内存空间
    {
        delete info;
    }
    this->info = new Sinfo;//防止内存泄漏,关闭窗口时 delete info;
    this->info->comName=ui->comPortName->currentText();  //设置串口号
    this->info->baudRate=ui->comBaudRate->currentText().toInt();  //设置波特率
    this->info->dataBits=ui->comDataBits->currentIndex();  //设置数据位
    this->info->parity=ui->comParity->currentIndex();      //设置检验位
    this->info->stopBits=ui->comStopBits->currentIndex();  //设置停止位
    this->info->flowControl=0 ;                           //设置流控位，默认值为0无流控
    this->info->Encode=ui->comEncode->currentIndex();      //设置编码格式

}

void MainWidget::updataComboBox()
{
    connect(ui->comPortName, QOverload<const QString &>::of(&QComboBox::currentIndexChanged),
            this,[=](const QString &text){
        /* ... */
        this->info->comName=text;  //设置串口号
    });
    connect(ui->comBaudRate, QOverload<const QString &>::of(&QComboBox::currentIndexChanged),
            this,[=](const QString &text){
        /* ... */
        this->info->baudRate=text.toInt();  //设置串口波特率
    });
    connect(ui->comDataBits, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,[=](int index){
        /* ... */
        this->info->dataBits=index;  //设置串口数据位
    });
    connect(ui->comParity, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,[=](int index){
        /* ... */
        this->info->parity=index;  //设置串口校验位
    });
    connect(ui->comStopBits, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,[=](int index){
        /* ... */
        this->info->stopBits=index;  //设置串口停止位
    });
    connect(ui->comEncode, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,[=](int index){
        /* ... */
        this->info->Encode=index;  //设置串口编码格式
    });
    /**预留流控控制**/
    //    connect(ui->comFlowControl, QOverload<int>::of(&QComboBox::currentIndexChanged),
    //        this,[=](int index){
    //        /* ... */
    //        this->info->flowControl=index;  //设置串口流控位
    //    });
}

//打开串口设备
void MainWidget::SerialOpen(void)
{
    //设置串口打开按钮文本样式
    if(ui->OpenComBtn->text() == tr("打开串口")){
        ui->OpenComBtn->setText(tr("关闭串口"));
        emit SendSerialConfig(info); //发送串口配置信号
        emit isOpenSerial(); //发送打开串口信号
    }
    else{
        ui->OpenComBtn->setText(tr("打开串口"));
        this->SerialClose();   //执行关闭串口设备
    }
}
//关闭串口设备
void MainWidget::SerialClose(void)
{
    ui->Info->clear();  //清空显示的配置参数
    emit isCloseSerial(); //发送关闭串口信号
}

void MainWidget::limitHexinput()
{
    //获取光标前面的一个字符，判断是否符合16进制的输入格式要求
    int CurLineNum=ui->TxEdit->textCursor().blockNumber(); //光标所在行号，序号从0开始
    int mPosInBlock=ui->TxEdit->textCursor().positionInBlock();  //光标所在行的位置
    static int lastPosInBlock=0;      //上一次最后空格的位置
    if(ui->TxEdit->toPlainText().length()==0){
        lastPosInBlock=0;  //内容为空时清零空格位置

    }
    //当前行文本
    QString CurLineText=ui->TxEdit->document()->findBlockByLineNumber(CurLineNum).text();
    char InputChar=0;
    if(mPosInBlock!=0) //如果光标所在行的位置为0，InputChar为0，不用获取
    {
        InputChar=CurLineText.at(mPosInBlock-1).toLatin1();//获取光标前字符
    }
    if(InputChar==' '
            ||(InputChar>='0'&&InputChar<='9')
            ||(InputChar>='a'&&InputChar<='f')
            ||(InputChar>='A'&&InputChar<='F'))
    {//限制输入为 空格 和 16进制数
        if((mPosInBlock>lastPosInBlock)&&(mPosInBlock>=2)){
            char InputChar1=0;
            InputChar1=CurLineText.at(mPosInBlock-2).toLatin1();//获取光标前2字符
            if(InputChar1!=' ')
            {
                ui->TxEdit->blockSignals(true);     //阻塞TxEdit的信号(主要是textChanged())
                ui->TxEdit->insertPlainText(" ");   //每两个字符自动加入空格(会触发textChanged()需阻塞)
                ui->TxEdit->blockSignals(false);    //取消阻塞的信号
                ui->TxEdit->setTextCursor(ui->TxEdit->textCursor()); //重设光标位置
                lastPosInBlock=ui->TxEdit->textCursor().positionInBlock();  //更新空格的位置
                qDebug() <<"lastPosInBlock"<<lastPosInBlock;
            }
        }
        if(InputChar==' ')
        {   //如果输入为空格，更新空格的位置
            lastPosInBlock=mPosInBlock;
            qDebug()<<"mPosInBlock"<<mPosInBlock<<"lastPosInBlock"<<lastPosInBlock;
            return ;
        }
        else{
            if(mPosInBlock-lastPosInBlock < 2)
            {   //光标位置如果距离上次的空格小于2 直接输入否则自动加入空格
                qDebug()<<"mPosInBlock"<<mPosInBlock<<"lastPosInBlock"<<lastPosInBlock;
                return;
            }
            else{
                ui->TxEdit->blockSignals(true);     //阻塞TxEdit的信号(主要是textChanged())
                ui->TxEdit->insertPlainText(" ");   //每两个字符自动加入空格(会触发textChanged()需阻塞)
                ui->TxEdit->blockSignals(false);    //取消阻塞的信号
                ui->TxEdit->setTextCursor(ui->TxEdit->textCursor()); //重设光标位置
                lastPosInBlock=ui->TxEdit->textCursor().positionInBlock();  //更新空格的位置
                qDebug() <<"lastPosInBlock"<<lastPosInBlock;
            }
        }
    }
    else
    {
        ui->TxEdit->textCursor().deletePreviousChar();
        ui->TxEdit->setTextCursor(ui->TxEdit->textCursor());
    }
}
void MainWidget::txEditchanged()
{
    if(hextxFlag==true) //说明txdata之前存储的是非16进制数
    {                   //此时要转为16进制数
        txData=SetCodeType(txData,info->Encode); //先根据编码转换数据编码格式
        ui->TxEdit->blockSignals(true);     //阻塞TxEdit的信号(主要是textChanged())
        ui->TxEdit->setPlainText(txData.toHex(' ').toUpper());  //转换后的在TxEdit中显示
        ui->TxEdit->blockSignals(false);    //取消阻塞的信号

    }
    else //16进制根据编码转换为文本
    {
        txData=GetCodeType(txData,info->Encode);   //转换成unicode
        ui->TxEdit->blockSignals(true);     //阻塞TxEdit的信号(主要是textChanged())
        ui->TxEdit->setPlainText(txData);
        ui->TxEdit->blockSignals(false);    //取消阻塞的信号
    }

}

void MainWidget::AutoSendData()
{
    connect(sendTimer,&QTimer::timeout,this,[=]{
        if((hextxFlag==true)&&(txEditnum%3==1))
        {//hex模式
            qDebug() << "txData.length1 " << txData.length();
            message("请在最后1位前补零！");
            ui->TRBox->setCheckState(Qt::Unchecked);
            sendTimer->stop();
            return ;
        }
        if(ui->OpenComBtn->text() == tr("关闭串口"))
        {
            emit isSendData(addEnter(txData),hextxFlag); //发送数据以及hex标志位信号
        }
    });
}

QByteArray MainWidget::addEnter(QByteArray Data)
{
    if(aeFlag==true)
    {
        if(hextxFlag==false)
        {
            QString str = Data;
            qDebug()<<"str"<<str;
            Data=str.append("\n").toUtf8();
            Data=SetCodeType(Data,info->Encode); //根据编码转换数据编码格式
        }
    }
    qDebug()<<"Data"<<Data;
    return Data;
}

void MainWidget::saveFile(const QString &s)
{

    QString _document = QProcessEnvironment::systemEnvironment().value("USERPROFILE");
    QString dirpath =
            QFileDialog::getSaveFileName(this, tr("Qt上位机V0.0.1"),
                                         _document,
                                         QString(tr("File (*.txt)")),
                                         Q_NULLPTR,
                                         QFileDialog::ShowDirsOnly |
                                         QFileDialog::DontResolveSymlinks);
    if(dirpath!=NULL)
    {
        QFile file(dirpath);
        //方式：Append为追加，WriteOnly，ReadOnly
        if (!file.open(QIODevice::WriteOnly|QIODevice::Text))
        {
            QMessageBox::critical(NULL,
                                  tr("提示"),
                                  tr("无法创建文件"));
            return ;
        }
        QTextStream out(&file);
        out<<s;
    }
}
void MainWidget::getTxedit()
{
    txEditnum=ui->TxEdit->toPlainText().toUtf8().length();
    qDebug() <<"ui->TxEdit->toPlainText().length()"<<ui->TxEdit->toPlainText().toUtf8().length();
    if(hextxFlag==true)
    {
        this->txData=QByteArray::fromHex(ui->TxEdit->toPlainText().toUtf8());
    }
    else
        this->txData=ui->TxEdit->toPlainText().toUtf8();   //更新tx数据
}
