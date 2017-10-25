#ifndef SERIALPORT_H
#define SERIALPORT_H

#include <QSerialPort>
#include "Controller/Arduino/commands.h"

class SerialPort
{
	bool mIsOK = false;
	QSerialPort mSerialPort;

	float mCraneX = -1.0f;
	float mCraneY = -1.0f;
	char mBuffer[CMD_SIZE];
	int mBufferIndex = 0;

	bool readCmd();
	void commandReady();


public:
	SerialPort();
	bool findCorrect();
	bool isOK(){ return mIsOK; }
	void sendCmd();
	void sendHello();
	float craneX(){ return mCraneX; }
	float craneY(){ return mCraneY; }

	void sendFloat(Cmd cmd, float value);
	void update();
};

#endif // SERIALPORT_H
