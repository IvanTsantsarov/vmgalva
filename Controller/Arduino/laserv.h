#ifndef LASERV_H
#define LASERV_H

#include "serialport.h"
#include "errors.h"

#define LASERV_SERIAL_ID 2
#define LASERV_BYTES_NUM 9
#define LASERV_HEADER_LEN 2

class LaserV : public SerialPort
{
	static uint8_t mHeader[LASERV_HEADER_LEN];
public:

private:
	uint16_t mDistance = 0; // in santimeters
	uint16_t mStrength = 0;	// signal strength
	uint8_t mReliab = 0;	// data relaibility
	uint8_t mExposure = 0; // expotior time
	Err mErr = Err::LaserHData;

public:
	LaserV();

	uint16_t distance(){ return mDistance; }
	uint16_t strength(){ return mStrength; }
	bool isOk(){ return Err::Ok == mErr; }
	Err error(){ return mErr; }
	bool isRelaible(){ return mReliab >= 7; }

	virtual bool update();
};

#endif // LASERV_H
