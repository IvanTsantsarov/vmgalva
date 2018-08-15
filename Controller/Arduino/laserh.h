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

	float mDistance = 0.0f;

	Err mError = Err::Ok;
	uint16_t mSubError = 0;

	bool mIsRunning = false;

	void sendCmd(const String& str, const String& param = String());
	uint32_t parseNumber(int byteIndex, int len);
	uint8_t mDeviceID = 0;

public:
	LaserH(uint8_t deviceID);

	uint16_t distance();
	virtual bool update();

	void measure(); // measure one time

	void start(); // start meaasuring
	void stop(); // stop measuring
	bool isRuning(){ return mIsRunning; } // is measuring started

	Err error(){ return mError; }
	uint16_t subError(){ return mSubError; }

	const char* subErrorString();
};

#endif // LASERH_H
