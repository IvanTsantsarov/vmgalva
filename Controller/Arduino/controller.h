#ifndef CONTROLLER_H
#define CONTROLLER_H

#define IS_SERVER 1

class Crane;
class EtherPort;
class SerialPort;

#include "defines.h"
#include "includes.h"

class Controller
{
	bool mIsHello = false;
    unsigned long mTimeSendInfo = 0;
    unsigned long mTimePlcSilence = 0;
    unsigned long mTimePcSilence = 0;

    int mCranesCount = 0;
    Crane** mCranes = nullptr;
    int mCurrentCrane = 0;

	EtherPort * mEther = nullptr;

	void commandReady();
    void processUSB();

	void simStart();

	bool mIsSim = false;
    float mSimSpeed = 1.0f; // measured in mm/sec

	bool mIsConnected = false;
    bool mIsPaused = false;
    bool mIsManualFast = false;
    bool mIsSetupReady = false;

    unsigned long mFrameMicrosPrev = 0;
    unsigned long mFrameDuration = 0; // in microseconds

    bool mIsExit = false; // in exit mode controller doesn't work

    int mCraneMinDist = 0, mCraneMinDistOk = 0;
    bool mIsLaserOutput = false;

    SerialPort* mSerialSpy = nullptr;
public:
	Controller();
    void setup(uint8_t *ip = nullptr);
    void setupCranes(uint8_t count);
	void update();
    void simEnable(bool is);
    void simSetSpeed(float speed);
    long int memFree(); // free memory
    bool setupEnd();
    void restart();
    void pause(bool is);
    bool isPaused(){ return mIsPaused; }
    void setManualFast(bool is);
    EtherPort* eth(){return mEther; }
    void exit(){ mIsExit = true; }
    bool isExit(){ return mIsExit; }

    inline
    Crane* getCrane(uint8_t index) {
        if( index >= mCranesCount) {
            return nullptr;
        }

        return mCranes[index];
    }

    unsigned long frameMicros();
};

extern Controller gController;

#endif // CONTROLLER_H


