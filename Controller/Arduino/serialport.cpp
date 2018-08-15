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

SerialPort::SerialPort(int index, int bufferSize, uint8_t* header, int headerLen, int baudrate)
	: SCom(bufferSize, header, headerLen)
{
	mIndex = index;
	setup(baudrate);
}

SerialPort::SerialPort(int index, uint8_t* footer, int footerLen, int bufferSize, int baudrate)
	: SCom(footer, footerLen, bufferSize)
{
	mIndex = index;
	setup(baudrate);
}

void SerialPort::setup(int baudrate)
{
	switch(mIndex)
	{
		case 0:  Serial.begin(baudrate); while( !Serial ); break;
		case 1: Serial1.begin(baudrate); while( !Serial1); break;
		case 2: Serial2.begin(baudrate); while( !Serial2); break;
		case 3: Serial3.begin(baudrate); while( !Serial3); break;
	}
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
	switch(mIndex)
	{
		case 0: return  Serial.read();
		case 1: return Serial1.read();
		case 2: return Serial2.read();
		case 3: return Serial3.read();
	}

	return 0;
}

void SerialPort::print(const String& str)
{
	switch(mIndex)
	{
		case 0:   Serial.print(str); break;
		case 1:  Serial1.print(str); break;
		case 2:  Serial2.print(str); break;
		case 3:  Serial3.print(str); break;
	}
}


void SerialPort::println(const String& str)
{
	switch(mIndex)
	{
		case 0:   Serial.println(str); break;
		case 1:  Serial1.println(str); break;
		case 2:  Serial2.println(str); break;
		case 3:  Serial3.println(str); break;
	}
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
		char buff[4] = {0};
		sprintf( buff, "0x%X,", (uint8_t) buffer()[i] );
		str += buff;
	}

	return str;
}
