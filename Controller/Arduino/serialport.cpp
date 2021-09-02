#include "serialport.h"

/*
int SerialPort::
{
	switch(mIndex)
	{
		case 0: return  Serial.;
		case 1: return Serial1.;
		case 2: return Serial2.;
		case 3: return Serial3.;
	}

	return ;
}

int SerialPort::
{
	switch(mIndex)
	{
		case 0:   Serial.; break;
		case 1:  Serial1.; break;
		case 2:  Serial2.; break;
		case 3:  Serial3.; break;
	}
}

*/

bool gSerialPortUsed[4] = {0};

void SerialPort::enableRead()
{
    Controllino_RS485RxEnable();
}

void SerialPort::enableWrite()
{
    Controllino_RS485TxEnable();
}


SerialPort::SerialPort(int bufferSize, uint8_t* header, int headerLen)
	: SCom(bufferSize, header, headerLen)
{
}


SerialPort::SerialPort(uint8_t* footer, uint8_t footerLen, int bufferSize)
	: SCom(footer, footerLen, bufferSize)
{

}

void SerialPort::setupNormal(uint8_t index, SerialBaudrate baudrate)
{
    mSerialType = SerialType::Normal;
    mIndex = index;
    begin(baudrate);
}

void SerialPort::setupSoftware(uint8_t rx, uint8_t tx, SerialBaudrate baudrate)
{
    mSerialType = SerialType::Software;
    mSS = new SoftwareSerial(rx, tx);
    begin(baudrate);
}

void SerialPort::setupRS485(SerialBaudrate baudrate)
{
    mSerialType = SerialType::RS485;
    Controllino_RS485Init();
    enableRead();
    begin(baudrate);
}

// These params are individual for each device
// and must be overloaded in each device like lasers etc.
#ifdef __PC__
    SerialParams* SerialPort::bitParams()
#else
    unsigned int SerialPort::bitParams()
#endif
{
#ifdef __PC__
    SerialParams* p = new SerialParams;
    p->mDataBits = SerialParams::DataBits::Data8;
    p->mParity = SerialParams::Parity::No;
    p->mStopBits = SerialParams::StopBits::One;
    p->mFC = SerialParams::FlowControl::SW;

#ifdef __linux__
    p->mName = "ttyUSB0";
#else
    p->mName = "COM7";
#endif
#else
    unsigned int p = SERIAL_8N1;
#endif

    return p;
}




void SerialPort::begin(SerialBaudrate baudrate)
{
    mBaudRateReal = SCom::getBaudrate(baudrate);

#ifdef __PC__
    SerialParams* params = bitParams();
#else
    unsigned int params = bitParams();
#endif

    if( mSS ) {
        mSS->begin(mBaudRateReal);
        return;
    }

	switch(mIndex)
	{
        case 0:
            if( gSerialPortUsed[0] ) { return; }
            Serial.begin(mBaudRateReal, params);
            while( !Serial ){delay(10);};
            gSerialPortUsed[0] = true;
        break;

        case 1:
            if( gSerialPortUsed[1] ) {
                Serial.println("Error: Serial1 already open!");
                return;
            }

            Serial1.begin(mBaudRateReal, params);
            while( !Serial1){delay(10);};
            gSerialPortUsed[1] = true;
        break;

        case 2:
            if( gSerialPortUsed[2] ) {
                Serial.println("Error: Serial2 already open!");
                return;
            }

            Serial2.begin(mBaudRateReal, params);
            while( !Serial2){delay(10);};
            gSerialPortUsed[2] = true;
        break;

        case 3:

            if( gSerialPortUsed[3] ) {
                Serial.println("Error: Serial1 already open!");
                return;
            }

            Serial3.begin(mBaudRateReal, params);
            while( !Serial3){delay(10);};
            gSerialPortUsed[3] = true;
        break;
    }
}

int SerialPort::available()
{
    if( mSS ) {
        return mSS->available();
    }

	switch(mIndex)
	{
		case 0: return  Serial.available();
		case 1: return Serial1.available();
		case 2: return Serial2.available();
		case 3: return Serial3.available();
	}

	return 0;
}


char SerialPort::recieveChar()
{
    if( mSS ) {
        return mSS->read();
    }

	switch(mIndex)
	{
		case 0: return  Serial.read();
		case 1: return Serial1.read();
		case 2: return Serial2.read();
		case 3: return Serial3.read();
	}


	return 0;
}

void SerialPort::sendBuffer()
{

}

void SerialPort::print(const String& str)
{
    if( mSS ) {
        mSS->print(str);
        return;
    }

    if( isRS485() )    {
        enableWrite();
    }

	switch(mIndex)
	{
        case 0:  Serial.print(str); if( isRS485() ) { Serial.flush(); } break;
        case 1:  Serial1.print(str); if( isRS485() ) { Serial1.flush(); } break;
        case 2:  Serial2.print(str); if( isRS485() ) { Serial2.flush(); } break;
        case 3:  Serial3.print(str); if( isRS485() ) { Serial3.flush(); } break;
	}

    if( isRS485() ) {
        enableRead();
    }
}


void SerialPort::println(const String& str)
{
    if( mSS ) {
        mSS->println(str);
        return;
    }

    if( isRS485() )    {
        enableWrite();
    }

	switch(mIndex)
	{
        case 0:   Serial.println(str); if( isRS485() ) { Serial.flush(); } break;
        case 1:  Serial1.println(str); if( isRS485() ) { Serial1.flush(); } break;
        case 2:  Serial2.println(str); if( isRS485() ) { Serial2.flush(); } break;
        case 3:  Serial3.println(str); if( isRS485() ) { Serial3.flush(); } break;
	}

    if( isRS485() ) {
        enableRead();
    }
}


void SerialPort::flush()
{
    if( mSS ) {
        mSS->flush();
        return;
    }

	switch(mIndex)
	{
		case 0:   Serial.flush(); break;
		case 1:  Serial1.flush(); break;
		case 2:  Serial2.flush(); break;
		case 3:  Serial3.flush(); break;
	}
}

String SerialPort::stringHex()
{
	String str;

	for( int i = 0; i < count(); i ++ )
	{
        char buff[10] = {0};
        sprintf( buff, "0x%X,", static_cast<uint8_t>(buffer()[i]) );
		str += buff;
	}

    return str;
}

String SerialPort::string()
{
    String str;
    for( int i = 0; i < count(); i ++ )
    {
        char ch = static_cast<char>(toByte(i));
        if( !ch)
            break;
        str += ch;
    }

    return str;
}

String SerialPort::portSettingsString()
{
    String result = String("Serial: ") + mBaudRateReal + F("bps, ") + SCom::getTypeName(mSerialType) + F(" ");

    switch (mSerialType) {
    case SerialType::Normal: return result + mIndex;
    case SerialType::RS485: return result;
    case SerialType::Software: return result + F("Rx:") + mRx + F("Tx:") + mTx;
    default:
        break;

    }

    return result;
}

bool SerialPort::waitForRead(unsigned long msec, unsigned long msecStep)
{
    bool result = false;
    unsigned long duration = 0;
    do{
        result = available();

        if( result )
            return true;

        delay(msecStep);

        duration += msecStep;
    }while(duration < msec);

    return false;
}
