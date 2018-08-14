#ifndef LASERH_H
#define LASERH_H

#include "serialport.h"
#include "errors.h"

#define LASERH_SERIAL_ID 1
#define LASERH_BYTES_NUM 100
#define LASERH_FOOTER_LEN 2
#define LASERH_FOOTER "\r\n" // <trm>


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
