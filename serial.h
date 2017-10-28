#ifndef SERIALPORT_H
#define SERIALPORT_H

#include <QSerialPort>
#include "Controller/Arduino/commands.h"
#include "Controller/Arduino/com.h"

class Serial : public Com
{
	bool mIsOK = false;
	QSerialPort mSerialPort;

public:
	bool findCorrect();
	bool isOK(){ return mIsOK; }
	virtual ~Serial(){}

	int available();
	char recieveChar();
	void sendBuffer();
	void flush();
};

#endif // SERIALPORT_H
