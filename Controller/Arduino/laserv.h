#ifndef LASERV_H
#define LASERV_H

#ifdef SERIAL_PORT
	#undef SERIAL_PORT
#endif

#define SERIAL_PORT Serial1


#include "serialport.h"

#define LASERV_BYTES_NUM 9

class LaserV : public SerialPort
{
public:
	enum struct Error
	{
		Ok = 0,
		Header,
		Strength,
		Checksum
	};

private:
	uint16_t mDistance = 0; // in santimeters
	uint16_t mStrength = 0;
	Error mErr = Error::Ok;

public:
	LaserV() : SerialPort(LASERV_BYTES_NUM) {}

	uint16_t distance(){ return mDistance; }
	uint16_t strength(){ return mStrength; }
	bool isOk(){ return Error::Ok == mErr; }
	Error error(){ return mErr; }
	const char* errorString();

	virtual bool update();
};

#endif // LASERV_H
