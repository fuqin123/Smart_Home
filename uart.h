#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <errno.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
#include <stdlib.h>
#include <QObject>
#include <QVariant>
#include <QMap>
#include <QDebug>
#include <QSerialPort>
#include <QEventLoop>

class Uart : public QObject
{
    Q_OBJECT
public:
    Uart();
    ~Uart();


signals:
    void ledchange(QByteArray data);

public:
    void readdata();

private:
    QSerialPort *serial;
    char buf;
    int len;
    int fd;
};

