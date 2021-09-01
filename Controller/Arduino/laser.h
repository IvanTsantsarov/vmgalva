#ifndef LASER_H
#define LASER_H

#include "serialport.h"
#include "errors.h"
#include "device.h"

#define LASER_STOP_LATER_TIMEOUT (1000ul * 60ul * 60ul * 4ul)
#define LASER_CMD_TIMEOUT 1000

class Laser : public Device, public SerialPort
{
    unsigned long mStopingLaterTimeout = 0;
    unsigned long mCmdTimeout = 0;

    bool mIsStopping = false;
    bool mIsStarting = false;


protected:

    FLOAT mDistanceReal = 0; // mm
    FLOAT mDistanceCalc = 0; // mm

    bool mIsPrimary = true;
    bool mIsOposite = false;
    FLOAT mDistP = 0;
    FLOAT mDistS = 0;
    FLOAT mCorrection = 0;

    Err mError = Err::Ok;
	uint16_t mSubError = 0;

    bool mIsRunning = false;
    bool mIsSetup = false;
    bool mIsKnown = false;
    bool mIsShowInLogger = false;

    bool mIsSimulation = false;
    uint32_t mSimulatationPos = 0;
    virtual void simulate() = 0;

public:
    Laser(Device::Type type, int deviceID, uint8_t index, int bufferSize = 0, uint8_t* header = nullptr, int headerLen = 0);
    Laser(Device::Type type, int deviceID, uint8_t index, uint8_t* footer, uint8_t footerLen, int bufferSize);
    virtual ~Laser();

    void setPrimary(bool is) {
        mIsPrimary = is;
    }

    void setOposite(bool is) {
        mIsOposite = is;
    }

    void setDistP(FLOAT val) {
        mDistP = val;
    }

    void setDistS(FLOAT val) {
        mDistS = val;
    }

    void setCorrection(FLOAT val) {
        mCorrection = val;
    }

    bool isPrimary(){ return mIsPrimary; }
    bool isOposite(){ return mIsOposite; }
    FLOAT distP(){ return mDistP; }
    FLOAT distS(){ return mDistS; }
    FLOAT correction(){ return mCorrection; }


    FLOAT distance(){ return mDistanceCalc; }
    FLOAT distanceReal(){ return mDistanceReal; }

    virtual bool setup(bool isSoftwareSerial, uint8_t rx, uint8_t tx); //  must be called first in child class
    virtual bool update(); //  must be called first in child class
    virtual bool measure() = 0; // measure one time
    virtual void start(); // start meaasuring - must be called first in child class
    virtual void stop(); // stop measuring
    virtual void pointerOn(bool is) = 0;
    void stopLater(unsigned long msec = LASER_STOP_LATER_TIMEOUT); // stop measuring
    bool isRuning(){ return mIsRunning; } // is measuring started
    bool isSetup(){ return mIsSetup; }
    bool isStarting(){ return mIsStarting; }
    bool isStopping(){ return mIsStopping; }
    bool isStoppingLater(){ return mStopingLaterTimeout > 0; }


	Err error(){ return mError; }
	bool isOk(){ return Err::Ok == mError; }
	uint16_t subError(){ return mSubError; }

    void setKnown(){ mIsKnown = true;}
    bool isKnown(){ return mIsKnown; }

    void enableSimulation(bool is){ mIsSimulation = is; }
    void simulatePos(uint32_t pos) { mSimulatationPos  = pos; }

    void showInLogger(bool is){ mIsShowInLogger = is; }
};

#endif // LASER_H


