#ifndef SERIALPORT_H
#define SERIALPORT_H

#include "includes.h"
#include "defines.h"


class SerialPort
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
	char read()	{ return Serial.read();	}
	void print(const String& str) { Serial.print(str); }
	void println(const String& str) { Serial.println(str); }
	void info(const String& str){ Serial.print("INF:"); Serial.println(str); }
	void error(const String& str){ Serial.print("ERR:"); Serial.println(str); }
	void warning(const String& str){ Serial.print("WAR:"); Serial.println(str); }

	void flush(){ Serial.flush(); }
};


#endif // SERIALPORT_H
