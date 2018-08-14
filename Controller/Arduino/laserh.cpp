#include "laserh.h"

LaserH::LaserH()
	: SerialPort(LASERH_SERIAL_ID, (uint8_t*)LASERH_FOOTER, LASERH_FOOTER_LEN, LASERH_BYTES_NUM)
{

}

bool LaserH::update()
{
	if( !SerialPort::update())
		return false;

	// print(String())

	return true;
}


uint16_t LaserH::distance()
{
	return mDistance;
}
