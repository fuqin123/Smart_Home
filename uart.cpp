#include "uart.h"

Uart::Uart()
{
    serial = new QSerialPort(this);
}

Uart::~Uart()
{
    close(fd);
}

void Uart::readdata()
{
    qDebug() << "线程正常启动,开始读取串口信息";
    
    serial->setPortName("/dev/ttymxc5");
    
    if (!serial->open(QIODevice::ReadOnly)) {
        qDebug() << "打开失败:" << serial->errorString();
        return;
    }
    
    //qDebug() << "串口打开成功:" << serial->portName();
    
    // 连接信号槽
    connect(serial, &QSerialPort::readyRead, this, [this]() {
        QByteArray data = serial->readAll();
        qDebug() << "收到数据:" << data << "长度:" << data.size();
        // 发送对应的执行信号
        emit ledchange(data);
    });
    
    // 关键：启动线程事件循环
    qDebug() << "进入事件循环，等待数据...";
    QEventLoop loop;
    loop.exec();  // 阻塞在此，保持线程和serial对象存活
}