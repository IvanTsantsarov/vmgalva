#ifndef LASER_H
#define LASER_H

#include "serialport.h"
#include "errors.h"
#include "device.h"


class Laser : public Device, public SerialPort
{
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
    virtual bool update() = 0;
    virtual bool measure() = 0; // measure one time
    virtual void start() = 0; // start meaasuring
    virtual void stop() {} // stop measuring
    bool isRuning(){ return mIsRunning; } // is measuring started
    bool isSetup(){ return mIsSetup; }

	Err error(){ return mError; }
	bool isOk(){ return Err::Ok == mError; }
	uint16_t subError(){ return mSubError; }
};

#endif // LASER_H
