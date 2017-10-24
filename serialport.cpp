#include <QSerialPortInfo>

#include "serialport.h"


SerialPort::SerialPort()
{

}

void SerialPort::commandReady()
{
	Cmd cmd = (Cmd) (char)mBuffer[0];
	switch(cmd)
	{
		case Hello:
			mIsOK = HELLO == makeUint();
		break;
		case CraneH: mCraneX = makeFloat(); break;
		case CraneV: mCraneY = makeFloat(); break;
		default:
		break;
	}
}

template<typename T> T makeValue(char* ba)
{
	T f;
	((T*)&f)[0] = ba[1];
	((T*)&f)[1] = ba[2];
	((T*)&f)[2] = ba[3];
	((T*)&f)[3] = ba[4];
	return f;
}

float SerialPort::makeFloat()
{
	return makeValue<float>(mBuffer);
}

uint32_t SerialPort::makeUint()
{
	return makeValue<uint32_t>(mBuffer);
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
			{
				readCmd();
			}

		}
	}

	return false;
}

void SerialPort::sendCmd(uint8_t cmd, uint8_t p0, uint8_t p1, uint8_t p2, uint8_t p3)
{
	uint8_t buffer[CMD_SIZE] = { cmd, p0, p1, p2, p3 };
	mSerialPort.write((const char*)buffer, CMD_SIZE);
}

void SerialPort::sendHello()
{
	uint32_t hello = HELLO;
	uint8_t* p = (uint8_t*) &hello;
	sendCmd(Hello, p[0], p[1], p[2], p[3] );
}

void SerialPort::sendValue(Cmd cmd, float value)
{
	uint8_t* p = (uint8_t*) &value;
	sendCmd(cmd, p[0], p[1], p[2], p[3] );
}

void SerialPort::update()
{
	readCmd();
}

