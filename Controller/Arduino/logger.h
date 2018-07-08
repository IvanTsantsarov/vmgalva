#ifndef LOGGER_H
#define LOGGER_H

#ifdef SERIAL_PORT
	#undef SERIAL_PORT
#endif

#define SERIAL_PORT Serial

#include "serialport.h"

class Logger : public SerialPort
{
public:
	Logger();

	void info(const String& str){ Serial.print("INF:"); Serial.println(str); }
	void error(const String& str){ Serial.print("ERR:"); Serial.println(str); }
	void warning(const String& str){ Serial.print("WAR:"); Serial.println(str); }
};

#endif // LOGGER_H
