#include <QSerialPortInfo>

#include "serialport.h"
#include "Controller/Arduino/com.h"


SerialPort::SerialPort()
{

}

void SerialPort::commandReady()
{
	Cmd cmd = (Cmd) (char)mBuffer[0];
	switch(cmd)
	{
		case Hello:
			mIsOK = HELLO == Com::buff2int(mBuffer);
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
		mSerialPort.setPort(info);
		mSerialPort.setBaudRate(BAUDRATE);
		if( mSerialPort.open(QIODevice::ReadWrite))
		{
			sendHello();
			if( mSerialPort.waitForReadyRead(100) )
				readCmd();
		}
	}

	return false;
}

void SerialPort::sendCmd()
{
	mSerialPort.write(mBuffer, CMD_SIZE);
}

void SerialPort::sendHello()
{
	Com::int2buff(HELLO, mBuffer);
	sendCmd();
}

void SerialPort::sendFloat(Cmd cmd, float value)
{
	mBuffer[0] = (char)cmd;
	Com::float2buff(value, mBuffer);
	sendCmd();
}

void SerialPort::update()
{
	readCmd();
	sendHello();
}

