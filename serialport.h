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
	void sendBuffer();

public:
	SerialPort();
	bool findCorrect();
	bool isOK(){ return mIsOK; }

	float craneX(){ return mCraneX; }
	float craneY(){ return mCraneY; }

	void sendHello();
	void sendFloat(Cmd cmd, float value);
	void sendInt(Cmd cmd, int value);
	void sendCmd(Cmd cmd);

	void update();
};

#endif // SERIALPORT_H
