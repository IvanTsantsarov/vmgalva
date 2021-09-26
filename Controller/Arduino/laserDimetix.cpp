#include "includes.h"
#include "logger.h"
#include "laserDimetix.h"

LaserDimetix::LaserDimetix() :
    Laser(Device::Type::DimetixDLS, (uint8_t*)LaserDimetix_FOOTER, LaserDimetix_FOOTER_LEN, LaserDimetix_BYTES_NUM)
{
    // init laser
}

LaserDimetix::~LaserDimetix()
{
    stop();
}



#ifdef __PC__
    SerialParams* LaserDimetix::bitParams()
#else
    unsigned int LaserDimetix::bitParams()
#endif
{
#ifdef __PC__
    SerialParams* p = new SerialParams;
    p->mDataBits = SerialParams::DataBits::Data7;
    p->mParity = SerialParams::Parity::Even;
    p->mStopBits = SerialParams::StopBits::One;
    p->mFC = SerialParams::FlowControl::SW;

#ifdef __linux__
    p->mName = "ttyUSB0";
#else
    p->mName = "COM7";
#endif
#else
    unsigned int p = SERIAL_7E1;
#endif

    return p;
}


bool LaserDimetix::update()
{
    mError = Err::Ok;
    mSubError = 0;

    // if no ID
    if( !isDimetixId() && (millis() > mIdTimeout) )
    {
        print( String("dg") + LaserDimetix_FOOTER );
        mIdTimeout = LaserDimetix_ID_Timeout + millis();

        if( mIsPrintWating ) {
            gLog.println(F("Waiting for Dimetix lazer"));
            // mIsPrintWating = false;
        }
    }

    if( !SerialPort::update())
        return false;

    // here for stopLater() update
    Laser::update();

	if( bufferLen() < 3 )
	{
        mError = Err::LaserLen;
		return false;
	}

	if( 'g' != (char)toByte(0) )
	{
         mError = Err::LaserProtocol;
		 return false;
	}

    if( '?' == (char)toByte(2) )
    {
        mIsRunning = false;
        return true;
    }

    // test for Device Get (dg) command received from laser
    if( !isDimetixId() && bufferLen() >= 4 )
    {
        // get device id from the laser
        if( 'd' == toByte(2) && 'g' == toByte(3) )
        {
            mDimetixId = static_cast<int8_t>(toByte(1)) - '0';
            String str = String( F("Laser Dimetrix responded! ID = ")) + String(mDimetixId, DEC);
            measure();
            gLog.info(str);
            mIsSetup = true;
            mIsPrintWating = true;
            return true;
        }
    }

    if( fromASCII(1) != mDimetixId )
    {
        mError = Err::LaserID;
        return false;
    }


    if( mDimetixId < 0 )
    {
        mError = Err::LaserInit;
        return false;
    }


	// distance command
	const char cmd = (char) toByte(2);
    if( 'h' == cmd || 'g' == cmd )
	{
        if( (bufferLen() < 12) || ('+' != (char)toByte(3))  )
		{
            mError = Err::LaserProtocol;
			return false;
		}


        mDistanceReal = (float)parseNumber(4, 8) * 0.1f; // because laser returns in 1/10 mm
        calcPosition(); // THIS MUST BE CALLED AFTER MEASURMENT!
		mIsRunning = true;
        mIsKnown = false; // new data has arrived
        mRunningTimeout = millis() + LaserDimetix_Running_Timeout;
        mIsPrintWating = true;
		return true;
	}

    if( mRunningTimeout && millis() > mRunningTimeout ){
        mIsRunning = false;
        gLog.debug(F("Laser dimetix timeout! Not running..."));
    }

	// parse error
    if( '@' == cmd )
	{
		// error
		if( bufferLen() < 6 )
		{
            mError = Err::LaserLen;
			return false;
		}

		if( toByte(3) != 'E' )
		{
            mError = Err::LaserProtocol;
			return false;
		}

        mError = Err::LaserError;
		mSubError = parseNumber(4, 3);
		return false;
	}

	return true;
}

void LaserDimetix::simulate()
{
    String a = String(F("            ")) + String(float(mSimulatationPos)) + F("m");
    inject(a.c_str());
}


bool LaserDimetix::measure()
{
    if( !isSetup())
    {
        mError = Err::DeviceNoID;
        return false;
    }

	sendCmd("g");

    while( !update() )
    {
        if( !isOk() )
            return false;

        if( !waitForRead(5000))
        {
            mError = Err::LaserTimeout;
            return false;
        }
    }

    return true;
}

void LaserDimetix::start()
{
    if( !isSetup())
    {
        mError = Err::DeviceNoID;
        return;
    }

    if( isStopping() )
        return;

    Laser::start();
	sendCmd("h");

    gLog.debug(F("Dimetix start"));

}

void LaserDimetix::stop()
{
    if( !isSetup())
    {
        mError = Err::DeviceNoID;
        return;
    }
    Laser::stop();
	sendCmd("c");
    gLog.debug(F("Dimetix stop"));// trash
}

String LaserDimetix::errorStringSub()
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

void LaserDimetix::sendCmd(const String& str, const String& param)
{
    String cmd = String("s") + String(mDimetixId, DEC);

    if( param.length() )
        cmd += String("+") + param;

    cmd += str + LaserDimetix_FOOTER;

    print(cmd);

    if( mIsShowInLogger) {
        gLog.println( String(F("=>")) + cmd);
    }

}
