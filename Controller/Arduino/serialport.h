#ifndef SERIALPORT_H
#define SERIALPORT_H

#include "includes.h"
#include "defines.h"
#include "scom.h"


// WHEN INHERIT THIS CLASS SERIAL_PORT SHOULD BE DEFINED AS WELL!
// for example #define SERIAL_PORT Serial3


class SerialPort : public SCom
{
public:
	SerialPort(int bufferSize) : SCom(bufferSize){}

	void setup()
	{
#ifdef __linux__
		SERIAL_PORT.begin(BAUDRATE, "ttyS0");
#else
		SERIAL_PORT.begin(BAUDRATE);
#endif
		while(!SERIAL_PORT);
	}

	int available()	{ return SERIAL_PORT.available(); }
	char recieveChar()	{ return SERIAL_PORT.read();	}
	void sendBuffer() {}
	void print(const String& str) { SERIAL_PORT.print(str); }
	void println(const String& str) { SERIAL_PORT.println(str); }
	void flush(){ SERIAL_PORT.flush(); }
	virtual bool update(){ return SCom::update(); }
};


#endif // SERIALPORT_H
