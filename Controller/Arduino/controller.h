#ifndef CONTROLLER_H
#define CONTROLLER_H

#define IS_SERVER 1

class Crane;
class EtherPort;

#include "defines.h"
#include "includes.h"

class Controller
{
	bool mIsHello = false;
    unsigned long mTimeSendInfo = 0;
    unsigned long mTimeEtherSilence = 0;

	Crane* mCrane[CRANES_COUNT];

	EtherPort * mEther = nullptr;

	void commandReady();
    void processUSB();

	void simStart();

	bool mIsSim = false;
	float mSimSpeed = 1.0f;

	bool mIsConnected = false;
    bool mIsPaused = false;
    bool mIsManualFast = false;
    bool mIsSetupReady = false;


public:
	Controller();
	void setup();
	void update();
    void simEnable(bool is);
	void simSetSpeed(float speed) { mSimSpeed = speed; }
	int memFree(); // free memory
    bool setupEnd();
    void restart();
    void pause(bool is);
    bool isPaused(){ return mIsPaused; }
    void setManualFast(bool is);
    EtherPort* eth(){return mEther; }
};

#endif // CONTROLLER_H

