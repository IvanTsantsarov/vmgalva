#ifndef LASERH_H
#define LASERH_H

#include "serialport.h"
#include "errors.h"

#define LASERH_BYTES_NUM 9
#define LASERH_HEADER_LEN 0
#define LASERV_TRM '\r\n'


class LaserH : public SerialPort
{
	uint8_t mDeviceID = 0;
	float mDistance = 0.0f;
public:
	LaserH();

	uint16_t distance();
	virtual bool update();
};

#endif // LASERH_H
