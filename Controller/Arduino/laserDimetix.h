#ifndef LaserDimetix_H
#define LaserDimetix_H

#include "laser.h"

#define LaserDimetix_SERIAL_ID 3
#define LaserDimetix_BYTES_NUM 100
#define LaserDimetix_FOOTER_LEN 2
#define LaserDimetix_FOOTER "\r\n" // <trm>
#define LaserDimetix_BAUDRATE 19200
#define LaserDimetix_MAX_NUMBER_LEN 8


#define LaserDimetix_ID_Timeout 1000
#define LaserDimetix_Running_Timeout 2000

class LaserDimetix : public Laser
{
	void sendCmd(const String& str, const String& param = String());
    unsigned long mIdTimeout = 0;
    unsigned long mRunningTimeout = 0;
    bool mIsPrintWating = true;
    int8_t mDimetixId = -1;

public:
    LaserDimetix();
    ~LaserDimetix();

#ifdef __PC__
    SerialParams* bitParams();
#else
    unsigned int bitParams();
#endif

    bool isDimetixId(){ return -1 != mDimetixId; }

    bool setupLaser(){ return true;}
    bool update();
    bool measure(); // measure one time

	void start(); // start meaasuring
	void stop(); // stop measuring

    void pointerOn(bool is){};

	Err error(){ return mError; }
	bool isOk(){ return Err::Ok == mError; }
	uint16_t subError(){ return mSubError; }

	String errorStringSub();
    void simulate();
};

#endif // LaserDimetix_H


