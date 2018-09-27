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
    Controllino_SwitchRS485DE( isRead ? LOW : HIGH );
    Controllino_SwitchRS485RE( isRead ? LOW : HIGH );
}

SerialPort::SerialPort(uint8_t index, int bufferSize, uint8_t* header, int headerLen)
	: SCom(bufferSize, header, headerLen)
{
	mIndex = index;
}

SerialPort::SerialPort(uint8_t index, uint8_t* footer, uint8_t footerLen, int bufferSize)
	: SCom(footer, footerLen, bufferSize)
{
	mIndex = index;
}

void SerialPort::begin(uint32_t baudrate, SerialParams *params)
{
#ifdef __PC__
	switch(mIndex)
	{
        case 0:  Serial.begin(baudrate, params); while( !Serial ){}; break;
        case 1: Serial1.begin(baudrate, params); while( !Serial1){}; break;
        case 2: Serial2.begin(baudrate, params); while( !Serial2){}; break;
        case 3: Serial3.begin(baudrate, params); while( !Serial3){}; break;
	}
#else
    switch(mIndex)
    {
        case 0:  Serial.begin(baudrate); while( !Serial ){}; break;
        case 1: Serial1.begin(baudrate); while( !Serial1){}; break;
        case 2: Serial2.begin(baudrate); while( !Serial2){}; break;
        case 3: Serial3.begin(baudrate); while( !Serial3){}; break;
    }
#endif

}

void SerialPort::enable485()
{
    Controllino_RS485Init();
    mIs485 = true;
}

int SerialPort::available()
{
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
    if( mIs485 && !mIsLastRead)
        setReadMode485(true);

	switch(mIndex)
	{
		case 0: return  Serial.read();
		case 1: return Serial1.read();
		case 2: return Serial2.read();
		case 3: return Serial3.read();
	}

    mIsLastRead = true;

	return 0;
}

void SerialPort::print(const String& str)
{
    setReadMode485(false);

	switch(mIndex)
	{
        case 0:   Serial.print(str); if( mIs485 ) { Serial.flush(); } break;
        case 1:  Serial1.print(str); if( mIs485 ) { Serial.flush(); } break;
        case 2:  Serial2.print(str); if( mIs485 ) { Serial.flush(); } break;
        case 3:  Serial3.print(str); if( mIs485 ) { Serial.flush(); } break;
	}

    mIsLastRead = false;

    if( mIs485 )
        setReadMode485(true);
}


void SerialPort::println(const String& str)
{
    setReadMode485(false);

	switch(mIndex)
	{
        case 0:   Serial.println(str); if( mIs485 ) { Serial.flush(); } break;
        case 1:  Serial1.println(str); if( mIs485 ) { Serial.flush(); } break;
        case 2:  Serial2.println(str); if( mIs485 ) { Serial.flush(); } break;
        case 3:  Serial3.println(str); if( mIs485 ) { Serial.flush(); } break;
	}

    mIsLastRead = false;

    if( mIs485 )
        setReadMode485(true);
}


void SerialPort::flush()
{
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
        str += static_cast<char>(toByte(i));

    return str;
}

bool SerialPort::waitForRead(unsigned long msec, unsigned long msecStep)
{
    bool result = false;
    unsigned long duration = 0;
    do{
        switch(mIndex)
        {
            case 0:  result = Serial.available(); break;
            case 1:  result = Serial1.available(); break;
            case 2:  result = Serial2.available(); break;
            case 3:  result = Serial3.available(); break;
        }

        if( result )
            return true;

        delay(msecStep);

        duration += msecStep;
    }while(duration < msec);

    return false;
}
