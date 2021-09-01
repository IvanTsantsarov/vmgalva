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

void SerialPort::setReadMode485(bool isRead)
{
    /* old style
    Controllino_SwitchRS485DE( isRead ? LOW : HIGH );
    Controllino_SwitchRS485RE( isRead ? LOW : HIGH );
    */

    if( isRead ) {
        Controllino_RS485RxEnable();
    }else {
        Controllino_RS485TxEnable();
    }
}

SerialPort::SerialPort(uint8_t index, int bufferSize, uint8_t* header, int headerLen)
	: SCom(bufferSize, header, headerLen)
{
    mIndex = index;
    mSerialType = SerialType::Normal;
}


SerialPort::SerialPort(uint8_t index, uint8_t* footer, uint8_t footerLen, int bufferSize)
	: SCom(footer, footerLen, bufferSize)
{
	mIndex = index;
}



#ifdef __PC__
void SerialPort::begin(uint32_t baudrate, SerialParams *params )
#else
void SerialPort::begin(uint32_t baudrate, unsigned int params)
#endif
{
	switch(mIndex)
	{
        case 0:  Serial.begin(baudrate, params); while( !Serial ){}; break;
        case 1: Serial1.begin(baudrate, params); while( !Serial1){}; break;
        case 2: Serial2.begin(baudrate, params); while( !Serial2){}; break;
        case 3: Serial3.begin(baudrate, params); while( !Serial3){}; break;
	}
}

void SerialPort::enable485()
{
    Controllino_RS485Init();
    mSerialType = SerialType::RS485;
    setReadMode485(true);
}

void SerialPort::enableSoftwareSerial(uint8_t rx, uint8_t tx)
{
    mSS = new SoftwareSerial(rx, tx);
    mSerialType = SerialType::Software;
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

    bool is485 = SerialType::RS485 == mSerialType;

    if( is485 )
    {
        setReadMode485(false);
    }

	switch(mIndex)
	{
        case 0:   Serial.print(str); if( is485 ) { Serial.flush(); } break;
        case 1:  Serial1.print(str); if( is485 ) { Serial1.flush(); } break;
        case 2:  Serial2.print(str); if( is485 ) { Serial2.flush(); } break;
        case 3:  Serial3.print(str); if( is485 ) { Serial3.flush(); } break;
	}

    if( is485 )
        setReadMode485(true);
}


void SerialPort::println(const String& str)
{
    if( mSS ) {
        mSS->println(str);
        return;
    }

    bool is485 = SerialType::RS485 == mSerialType;

    if( is485 )
    {
        setReadMode485(false);
    }

	switch(mIndex)
	{
        case 0:   Serial.println(str); if( is485 ) { Serial.flush(); } break;
        case 1:  Serial1.println(str); if( is485 ) { Serial1.flush(); } break;
        case 2:  Serial2.println(str); if( is485 ) { Serial2.flush(); } break;
        case 3:  Serial3.println(str); if( is485 ) { Serial3.flush(); } break;
	}

    if( is485 )
        setReadMode485(true);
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


