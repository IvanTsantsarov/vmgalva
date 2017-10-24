#ifndef SERIALPORT_H
#define SERIALPORT_H

#include <QSerialPort>
#include "Controller/Arduino/commands.h"

class SerialPort
{
	bool mIsOK = false;
	QSerialPort mSerialPort;
public:
	SerialPort();
	bool findCorrect();
	bool isOK();
	void sendCmd(uint8_t cmd, uint8_t p0 = 0, uint8_t p1 = 0, uint8_t p2 = 0, uint8_t p3 = 0 );
	void sendHello();

	void sendValue(Cmd cmd, float value);
};

#endif // SERIALPORT_H
