#include "laserv.h"


uint8_t LaserV::mHeader[LASERV_HEADER_LEN] = {0x59, 0x59};


LaserV::LaserV()
	: SerialPort(LASERV_SERIAL_ID, LASERV_BYTES_NUM, mHeader, LASERV_HEADER_LEN)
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


	// get distance in santimeters
	mDistance = toShort(2);

	// get signal strength
	mStrength = toShort(4);
	if( mStrength < 10 )
	{
		// signal too weak
		mErr = Err::LaserHSignalL;
		return false;
	}

	if( mStrength > 1800 )
	{
		mErr = Err::LaserHSignalH;
		return false;
	}

	// get signal reliability
	mReliab = toByte(6);
	if( mReliab < 7 )
	{
		mErr = Err::LaserHUnreliab;
		return false;
	}


	mErr = Err::Ok;
	return true;
}


