#ifndef CONTROLLER_H
#define CONTROLLER_H

class Crane;
class SerialPort;

#include "defines.h"

class Controller
{
	bool mIsHello = false;
	unsigned long mTimeSendInfo = 0;

	Crane* mCrane[CRANES_COUNT];
	SerialPort* mSerial = nullptr;

	void commandReady();

	void simStart();
	void simProcess();

	bool mIsSim = false;
	float mSimSpeed = 1.0f;

public:
	Controller();

	void setup();
	void update();
	void simEnable(bool is)	{ mIsSim = is; }
	void simSetSpeed(float speed) { mSimSpeed = speed; }
	int memFree(); // free memory

};

#endif // CONTROLLER_H
