#include "laserv.h"
#include "errors.h"


uint8_t LaserV::mHeader[LASERV_HEADER_LEN] = {0x59, 0x59};


LaserV::LaserV()
	: SerialPort(2, LASERV_BYTES_NUM, mHeader, LASERV_HEADER_LEN)
{

}

bool LaserV::update()
{
	if( !SerialPort::update())
		return false;

	if( (toByte(0) != toByte(1)) && (toByte(1) != 0x59) )
	{
		mErr = Err::LaserHHeader;
		return false;
	}

	mStrength = toShort(4);
	mSequence = toShort(6);

	// signal too weak
	if( mStrength < 10 )
	{
		mErr = Err::LaserHSignal;
		return false;
	}

	// calculate checksum
	uint16_t checkSum = 0;
	for( int i = 0; i < (LASERV_BYTES_NUM-1); i ++ )
		checkSum += (uint16_t)toByte(i);

	// get lower byte
	checkSum = checkSum & 0x00FF;
	if( toByte(8) != checkSum )
	{
		mErr = Err::LaserHChecksum;
		return false;
	}


	// get distance in santimeters if there is no error
	mDistance = toShort(2);
	mErr = Err::Ok;
	return true;
}


