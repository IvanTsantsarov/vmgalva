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
	float makeFloat();
	uint32_t makeUint();


public:
	SerialPort();
	bool findCorrect();
	bool isOK(){ return mIsOK; }
	void sendCmd(uint8_t cmd, uint8_t p0 = 0, uint8_t p1 = 0, uint8_t p2 = 0, uint8_t p3 = 0 );
	void sendHello();
	float craneX(){ return mCraneX; }
	float craneY(){ return mCraneY; }

	void sendValue(Cmd cmd, float value);
	void update();
};

#endif // SERIALPORT_H
