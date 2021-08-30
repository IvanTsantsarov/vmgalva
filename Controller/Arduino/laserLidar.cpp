#include "laserLidar.h"


uint8_t LaserLidar::mHeader[LaserLidar_HEADER_LEN] = {0x59, 0x59};


LaserLidar::LaserLidar()
    : Laser(Device::Type::LidarTF, 0, LaserLidar_SERIAL_ID, LaserLidar_BYTES_NUM, mHeader, LaserLidar_HEADER_LEN)
{

}

bool LaserLidar::update()
{
	if( !SerialPort::update())
		return false;

	if( (toByte(0) != toByte(1)) && (toByte(1) != 0x59) )
	{
        mError = Err::LaserProtocol;
		return false;
	}


	// calculate checksum
	uint16_t checkSum = 0;
    for( int i = 0; i < (LaserLidar_BYTES_NUM-1); i ++ )
		checkSum += (uint16_t)toByte(i);

	// get lower byte
	checkSum = checkSum & 0x00FF;
	if( toByte(8) != checkSum )
	{
        mError = Err::LaserChecksum;
		return false;
	}


	// get distance in santimeters
    mDistanceReal = toShort(2);

	// get signal strength
	mStrength = toShort(4);
	if( mStrength < 10 )
	{
		// signal too weak
        mError = Err::LaserSignalL;
		return false;
	}

	if( mStrength > 1800 )
	{
        mError = Err::LaserSignalH;
		return false;
	}

	// get signal reliability
	mReliab = toByte(6);
	if( mReliab < 7 )
	{
        mError = Err::LaserUnreliab;
		return false;
	}


    mError = Err::Ok;
    return true;
}

void LaserLidar::simulate()
{

}
