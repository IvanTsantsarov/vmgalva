#ifndef LaserDimetix_H
#define LaserDimetix_H

#include "laser.h"

#define LaserDimetix_SERIAL_ID 1
#define LaserDimetix_BYTES_NUM 100
#define LaserDimetix_FOOTER_LEN 2
#define LaserDimetix_FOOTER "\r\n" // <trm>
#define LaserDimetix_BAUDRATE 19200
#define LaserDimetix_MAX_NUMBER_LEN 8



class LaserDimetix : public Laser
{

	void sendCmd(const String& str, const String& param = String());
	uint32_t parseNumber(int byteIndex, int len);

public:
    LaserDimetix(uint8_t deviceID);
    ~LaserDimetix();

    bool setup();
    bool update();

	void measure(); // measure one time

	void start(); // start meaasuring
	void stop(); // stop measuring
	bool isRuning(){ return mIsRunning; } // is measuring started

	Err error(){ return mError; }
	bool isOk(){ return Err::Ok == mError; }
	uint16_t subError(){ return mSubError; }

	String errorStringSub();
};

#endif // LaserDimetix_H
