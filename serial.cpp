#include <QSerialPortInfo>
#include <QThread>
#include <QDebug>

#include "serial.h"
#include "Controller/Arduino/defines.h"
 #include "os.h"


Serial::Serial()
{
	QList<QSerialPortInfo> ports = QSerialPortInfo::availablePorts();
	foreach(QSerialPortInfo info, ports )
	{
		qDebug() << QString("Opening %1 port...").arg(info.portName());
		gOS.chmod( QString("/dev/%1").arg(info.portName()), "0777" );
	}

}

void Serial::run()
{
	mSerialPort = new QSerialPort();

	while( !findCorrect())
	{
		msleep(500); // wait a second
	}

	while(!mIsQuit)
		update();
}

Serial::~Serial()
{
	mIsQuit = true;
	if( mSerialPort)
	{
		qDebug() << "Closing serial port...";
		mSerialPort->close();
		mSerialPort->deleteLater();
		mSerialPort = nullptr;
	}
}

bool Serial::findCorrect()
{
	QList<QSerialPortInfo> ports = QSerialPortInfo::availablePorts();
	foreach(QSerialPortInfo info, ports )
	{
		qDebug() << QString("Processing %1 port on %2...").arg(info.portName()).arg(BAUDRATE);

		mSerialPort->setPort(info);
		mSerialPort->setBaudRate(BAUDRATE);

		if( mSerialPort->open(QIODevice::ReadWrite))
		{
			msleep(500);
			qDebug() << QString("Port %1 opened!").arg(info.portName());
			mSerialPort->clear();
			msleep(500);
			sendHello();

			if( mSerialPort->waitForReadyRead(2000) )
			{
				update();
				if( isError() )
				{
					qDebug() << QString("Port %1 error %2!").arg(info.portName()).arg((ushort)error());
					mSerialPort->close();
					continue;
				}

				mIsOK = isHello();

				qDebug() << QString("Port %1 answer %2!").arg(info.portName()).arg((ushort)cmd());

				if( mIsOK )
				{
					qDebug() << QString("Port %1 FINDED!").arg(info.portName());
					return true;
				}else
				{
					qDebug() << QString("Port %1 wrong answer!").arg(info.portName());
					mSerialPort->close();
				}
			}
			else
			{
				qDebug() << QString("Port %1 timeout!").arg(info.portName());
				mSerialPort->close();
			}
		}else
			qDebug() << QString("Cannot open %1 port!").arg(info.portName());
	}

	return false;
}

void Serial::close()
{
	if( mSerialPort )
		mSerialPort->close();
	mIsOK = false;
}


int Serial::available()
{
	Q_ASSERT(mSerialPort);
	return mSerialPort->bytesAvailable();
}

char Serial::recieveChar()
{
	Q_ASSERT(mSerialPort);

	char ch = 0;
	mSerialPort->read(&ch, 1);
	return ch;
}

void Serial::sendBuffer()
{
	Q_ASSERT(mSerialPort);
	mSerialPort->write(mBuffer, CMD_SIZE);
}

void Serial::flush()
{
	Q_ASSERT(mSerialPort);
	mSerialPort->flush();
}
