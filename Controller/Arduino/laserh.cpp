#include "laserh.h"

LaserH::LaserH()
	: SerialPort(1)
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
