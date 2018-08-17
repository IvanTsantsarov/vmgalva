#ifndef LASERH_H
#define LASERH_H

#include "serialport.h"
#include "errors.h"

#define LASERH_SERIAL_ID 1
#define LASERH_BYTES_NUM 100
#define LASERH_FOOTER_LEN 2
#define LASERH_FOOTER "\r\n" // <trm>
#define LASERH_BAUDRATE 19200
#define LASERH_MAX_NUMBER_LEN 8



class LaserH : public SerialPort
{
	uint32_t mDistance = 0; // 1/10 mm

	Err mError = Err::Ok;
	uint16_t mSubError = 0;

	bool mIsRunning = false;

	void sendCmd(const String& str, const String& param = String());
	uint32_t parseNumber(int byteIndex, int len);
	uint8_t mDeviceID = 0;

public:
	LaserH(uint8_t deviceID);
    ~LaserH();

	float distance(){ return (float)mDistance * 0.0001f; }

	void setup();
	virtual bool update();

	void measure(); // measure one time

	void start(); // start meaasuring
	void stop(); // stop measuring
	bool isRuning(){ return mIsRunning; } // is measuring started

	Err error(){ return mError; }
	bool isOk(){ return Err::Ok == mError; }
	uint16_t subError(){ return mSubError; }

	String errorStringSub();
};

#endif // LASERH_H
