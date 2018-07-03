#ifndef CONTROLLER_H
#define CONTROLLER_H

class Crane;
class SerialPort;
class EtherPort;

#include "defines.h"
#include "includes.h"

class Controller
{
	bool mIsHello = false;
	unsigned long mTimeSendInfo = 0;

	Crane* mCrane[CRANES_COUNT];

	SerialPort* mSerial = nullptr;
	EtherPort * mEther = nullptr;

	void commandReady();

	void simStart();
	void simProcess();

	bool mIsSim = false;
	float mSimSpeed = 1.0f;

	bool mIsConnected = false;

public:
	Controller();

	void setup();
	void update();
	void simEnable(bool is)	{ mIsSim = is; }
	void simSetSpeed(float speed) { mSimSpeed = speed; }
	int memFree(); // free memory

};

#endif // CONTROLLER_H
