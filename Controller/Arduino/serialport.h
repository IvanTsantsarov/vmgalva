#ifndef SERIALPORT_H
#define SERIALPORT_H

#include "com.h"
#include "includes.h"
#include "defines.h"


class SerialPort : public Com
{
public:
	SerialPort(){}

	void setup()
	{
#ifdef __linux__
		Serial.begin(BAUDRATE, "ttyS0");
#else
		Serial.begin(BAUDRATE);
#endif
		while(!Serial);
	}

	int available()	{ return Serial.available(); }
	char recieveChar()	{ return Serial.read();	}
	void sendBuffer() { Serial.write(mBuffer, CMD_SIZE);	}
	void flush(){ Serial.flush(); }
};


#endif // SERIALPORT_H
