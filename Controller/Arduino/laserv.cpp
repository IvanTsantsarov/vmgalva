#include "laserv.h"

bool LaserV::update()
{
	if( !SerialPort::update())
		return false;


	if( (toByte(0) != toByte(1)) && (toByte(1) != 0x59) )
	{
		mErr = Error::Header;
		return false;
	}

	mStrength = toShort(4);

	// signal too weak
	if( mStrength < 10 )
	{
		mErr = Error::Strength;
		return false;
	}

	// calculate checksum
	uint16_t checkSum = 0;
	for( int i = 0; i < (LASERV_BYTES_NUM-1); i ++ )
		checkSum += (uint16_t)toByte(i);

	// get lower byte
	checkSum = checkSum && 0x00FF;
	if( toByte(8) != checkSum )
	{
		mErr = Error::Checksum;
		return false;
	}

	// get distance in santimeters if there is no error
	mDistance = toShort(2);
	mErr = Error::Ok;
	return true;
}


const char*LaserV::errorString()
{
	switch(mErr)
	{
		case Error::Ok: return "Ok";
		case Error::NoData: return "No data";
		case Error::Header: return "Invalid header";
		case Error::Strength:return "Signal too weak";
		case Error::Checksum:return "Wrong checksum";
	}

	return "Unknown error";
}
