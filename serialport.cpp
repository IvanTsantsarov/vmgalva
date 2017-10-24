#include <QSerialPortInfo>

#include "serialport.h"

void SerialPort::commandReady(QByteArray& ba)
{
	Cmd cmd = (Cmd) (char)ba[0];
	switch(cmd)
	{
		case CraneH: mCraneX = makeValue(ba); break;
		case CraneV: mCraneY = makeValue(ba); break;
		default:
		break;
	}
}

float SerialPort::makeValue(QByteArray& ba)
{
	float f;
	((uint8_t*)&f)[0] = ba[1];
	((uint8_t*)&f)[1] = ba[2];
	((uint8_t*)&f)[2] = ba[3];
	((uint8_t*)&f)[3] = ba[4];
	return f;
}

SerialPort::SerialPort()
{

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
			if( mSerialPort.waitForReadyRead(200) )
			{
				QByteArray ba = mSerialPort.read(CMD_SIZE);
				commandReady(ba);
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

