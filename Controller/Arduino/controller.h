#ifndef CONTROLLER_H
#define CONTROLLER_H

class Crane;
class SerialPort;

class Controller
{
	bool mIsHello = false;
	unsigned long mTimeAlive = 0;
	unsigned long mTimeSendInfo = 0;

	Crane* mCrane = nullptr;
	SerialPort* mSerial = nullptr;

	void commandReady();

	void simulateStart();
	void simulate();

public:
	Controller();

	void setup();
	void update();

};

#endif // CONTROLLER_H
