#include <QSerialPortInfo>
#include <QThread>

#include "serialport.h"
#include "Controller/Arduino/com.h"
#include "mainwindow.h"


SerialPort::SerialPort()
{

}

void SerialPort::commandReady()
{

	// trash begin
	QString str;
	for( int i = 0; i < CMD_SIZE; i ++)
	{
		char ch[10] = {0};
		sprintf(ch, "0x%X", mBuffer[i]);
		str.append(ch);
		str.append(",");

	}
	gMainWindow->output(str);
	// trash end


	Cmd cmd = (Cmd) (char)mBuffer[0];
	switch(cmd)
	{
		case Hello:
			mIsOK = (HELLO == Com::buff2int(mBuffer));
			if( !mIsOK )
				mSerialPort.close();
		break;
		case CraneH: mCraneX = Com::buff2float(mBuffer); break;
		case CraneV: mCraneY = Com::buff2float(mBuffer); break;
		default:
		break;
	}
}

bool SerialPort::readCmd()
{
	while( mSerialPort.bytesAvailable() )
	{
		mSerialPort.read(&mBuffer[mBufferIndex++], 1);
		if( mBufferIndex >= CMD_SIZE)
		{
			mBufferIndex = 0;
			commandReady();
			return true;
		}
	}

	return false;
}

bool SerialPort::findCorrect()
{
	QList<QSerialPortInfo> ports = QSerialPortInfo::availablePorts();
	foreach(QSerialPortInfo info, ports )
	{
		gMainWindow->setStatus(QString("Testing %1 port...").arg(info.portName()));
		mSerialPort.setPort(info);
		mSerialPort.setBaudRate(BAUDRATE);
		if( mSerialPort.open(QIODevice::ReadWrite))
		{
			QThread::msleep(500); // WARNING!!! This delay is necessary!!!!!
			mSerialPort.clear();
			sendHello();
			if( mSerialPort.waitForReadyRead(100) )
			{
				gMainWindow->output("ready");
				gMainWindow->setStatus(QString("Port %1 sending info...").arg(info.portName()));
				readCmd();

			}
			if( !mIsOK )
				mSerialPort.close();
			else
				return true;
		}
	}

	return false;
}

void SerialPort::sendBuffer()
{
	mSerialPort.write(mBuffer, CMD_SIZE);
}


void SerialPort::sendHello()
{
	mBuffer[0] = Cmd::Hello;
	Com::int2buff(HELLO, mBuffer);
	sendBuffer();
}

void SerialPort::sendFloat(Cmd cmd, float value)
{
	mBuffer[0] = (char)cmd;
	Com::float2buff(value, mBuffer);
	sendBuffer();
}

void SerialPort::sendInt(Cmd cmd, int value)
{
	mBuffer[0] = (char)cmd;
	Com::int2buff(value, mBuffer);
	sendBuffer();
}

void SerialPort::sendCmd(Cmd cmd)
{
	mBuffer[0] = (char)cmd;
	sendBuffer();
}

void SerialPort::update()
{
	readCmd();
}

