#include <QSerialPortInfo>
#include <QThread>

#include "serial.h"
#include "Controller/Arduino/defines.h"
#include "logger.h"
#include "os.h"


bool Serial::findCorrect()
{
	QList<QSerialPortInfo> ports = QSerialPortInfo::availablePorts();
	foreach(QSerialPortInfo info, ports )
	{
		gLog.status(QString("Testing %1 port...").arg(info.portName()));
		gOS.chmod( QString("/dev/%1").arg(info.portName()), "0777" );
		mSerialPort.setPort(info);
		mSerialPort.setBaudRate(BAUDRATE);
        if( mSerialPort.open(QIODevice::ReadWrite))
		{
			QThread::msleep(500); // WARNING!!! This delay is necessary!!!!!
			mSerialPort.clear();
			sendHello();
			if( mSerialPort.waitForReadyRead(100) )
			{
				update();
				mIsOK = isHello();
			}
			if( !mIsOK )
				mSerialPort.close();
			else
				return true;
		}
	}

	return false;
}

void Serial::disconnect()
{
	mSerialPort.close();
}


int Serial::available()
{
	return mSerialPort.bytesAvailable();
}

char Serial::recieveChar()
{
	char ch = 0;
	mSerialPort.read(&ch, 1);
	return ch;
}

void Serial::sendBuffer()
{
	mSerialPort.write(mBuffer, CMD_SIZE);
}

void Serial::flush()
{
	mSerialPort.flush();
}
