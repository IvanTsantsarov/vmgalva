#include "includes.h"
#include "laserh.h"

LaserH::LaserH(uint8_t deviceID) :
    SerialPort(LASERH_SERIAL_ID, (uint8_t*)LASERH_FOOTER, LASERH_FOOTER_LEN, LASERH_BYTES_NUM)
{
	mDeviceID = deviceID;
    // init laser
}

LaserH::~LaserH()
{
    stop();
}

void LaserH::setup()
{
    SerialParams p;
    p.mDataBits = SerialParams::DataBits::Data7;
    p.mParity = SerialParams::Parity::Even;
    p.mStopBits = SerialParams::StopBits::One;
    p.mFC = SerialParams::FlowControl::SW;

#ifdef __PC__
    #ifdef __linux__
        p.mName = "ttyUSB0";
    #else
        p.mName = "COM7";
    #endif
#endif

   SerialPort::setup( LASERH_BAUDRATE, &p );

   start();
}

bool LaserH::update()
{
    mError = Err::Ok;
    mSubError = 0;

	if( !mDeviceID )
	{
		mError = Err::LaserHInit;
		return false;
	}

	if( !SerialPort::update())
		return false;

	if( bufferLen() < 3 )
	{
		mError = Err::LaserHLen;
		return false;
	}

	if( 'g' != (char)toByte(0) )
	{
		 mError = Err::LaserHProtocol;
		 return false;
	}


	if( fromASCII(1) != mDeviceID )
	{
		mError = Err::LaserHID;
		return false;
	}

	// distance command
	const char cmd = (char) toByte(2);
	if( 'h' == cmd || 'g' == cmd)
	{
		if( '+' != (char)toByte(3) )
		{
			mError = Err::LaserHProtocol;
			return false;
		}


        mDistance = static_cast<uint16_t>(parseNumber(4, 8) / 10); // because laser returns in 1/10 mm
		mIsRunning = true;
		return true;
	}

	// parse error
	if( '@' == cmd)
	{
		// error
		if( bufferLen() < 6 )
		{
			mError = Err::LaserHLen;
			return false;
		}

		if( toByte(3) != 'E' )
		{
			mError = Err::LaserHProtocol;
			return false;
		}

		mError = Err::LaserHError;
		mSubError = parseNumber(4, 3);
		return false;
	}

	return true;
}

void LaserH::measure()
{
	sendCmd("g");
}

void LaserH::start()
{
	sendCmd("h");
}

void LaserH::stop()
{
	sendCmd("c");
	mIsRunning = false;
}

String LaserH::errorStringSub()
{
	switch(mSubError)
	{
		case 0: return F("No error");
		case 203 : return F("Wrong syntax in command, prohibited parameter in command entry or non-valid result" );
		case 210 : return F("Not in tracking mode, start tracking mode first" );
		case 211 : return F("Sampling too fast, set the sampling time to a larger value" );
		case 212 : return F("Command cannot be executed, because tracking mode is active, first use command sNc to stop tracking mode" );
		case 220 : return F("Communication error, check configuration settings" );
		case 230 : return F("Distance value overflow caused by wrong user configuration. Change user offset (and/or user gain)" );
		case 231 : return F("Wrong mode for digital input status read, activate DI1" );
		case 232 : return F("Digital output 1 cannot be set if configured as digital input" );
		case 233 : return F("Number cannot be displayed. (Check output format)" );
		case 234 : return F("Distance out of range" );
		case 236 : return F("Digital output manual mode cannot be activated when configured as digital input" );
		case 252 : return F("Temperature too high (contact Dimetix if error occurs at room temperature)" );
		case 253 : return F("Temperature too low (contact Dimetix if error occurs at room temperature)" );
		case 254 : return F("Bad signal from target, It takes too long to measure according distance. Use white surface or reflective target." );
		case 255 : return F("Received signal too weak or target lost in moving target characteristic (Use different target and distances, if the problem persists, please contact Dimetix)" );
		case 256 : return F("Received signal too strong (Use different target and distances, if the problem persists, please contact Dimetix)" );
		case 258 : return F("Power supply voltage is too high" );
		case 259 : return F("Power supply voltage is too low" );
		case 260 : return F("Distance cannot be calculated because of ambiguous targets. Use clearly defined targets to measure the distance." );
		case 263 : return F("Too much light, use only Dimetix reflective target plate. In moving target characteristic, distance jump occured " );
		case 264 : return F("Too much light, measuring on reflective targets not possible" );
		case 330 : return F("Acceleration of the target too strong or distance jump (in moving target characteristic only)" );
		case 331 : return F("Over speed of target (in moving target characteristic only)" );
		case 360 : return F("Configured measuring time is too short, set longer time or use 0" );
		case 361 : return F("Configured measuring time is too long, set shorter time" );
		default:   return F("Unknown error");
	}

	return "";
}


void LaserH::sendCmd(const String& str, const String& param)
{
	String cmd = String("s") + mDeviceID + (param.length() ? String("+") + param : "") + str + LASERH_FOOTER;
	print(cmd);
}

uint32_t LaserH::parseNumber(int byteIndex, int len)
{
	if( (byteIndex + len) > bufferLen())
	{
		mError = Err::LaserHLen;
		return 0;
	}

	uint32_t mul = 1;
	uint32_t result = 0;
	for( int i = len; i; i --)
	{
		result += mul * (uint32_t)fromASCII(byteIndex + i - 1);
		mul *= 10ul;
	}

	return result;
}
