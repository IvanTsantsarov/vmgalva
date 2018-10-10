#ifndef LASER_H
#define LASER_H

#include "serialport.h"
#include "errors.h"
#include "device.h"

#define LASER_STOP_LATER_TIMEOUT 5000

class Laser : public Device, public SerialPort
{
    uint32_t mStopTimeout = 0;

protected:
    FLOAT mDistance = 0; // mm

    Err mError = Err::Ok;
	uint16_t mSubError = 0;

    bool mIsRunning = false;
    bool mIsSetup = false;

public:
    Laser(Device::Type type, int deviceID, uint8_t index, int bufferSize = 0, uint8_t* header = nullptr, int headerLen = 0);
    Laser(Device::Type type, int deviceID, uint8_t index, uint8_t* footer, uint8_t footerLen, int bufferSize);
    virtual ~Laser();

    FLOAT distance(){ return mDistance; }

    virtual bool setup() = 0;
    virtual bool update(); //  must be called first in child class
    virtual bool measure() = 0; // measure one time
    virtual void start(); // start meaasuring - must be called first in child class
    virtual void stop() {} // stop measuring
    void stopLater(uint32_t msec = LASER_STOP_LATER_TIMEOUT); // stop measuring
    bool isRuning(){ return mIsRunning; } // is measuring started
    bool isSetup(){ return mIsSetup; }

	Err error(){ return mError; }
	bool isOk(){ return Err::Ok == mError; }
	uint16_t subError(){ return mSubError; }
};

#endif // LASER_H
