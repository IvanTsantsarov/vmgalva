#ifndef LOGGER_H
#define LOGGER_H

#include "serialport.h"

#define LOGGER_DELAY 10

#define LOGGER 1

class Logger : public SerialPort
{
public:
	Logger() : SerialPort(0, 200) {}

#ifdef LOGGER
	void info(const String& str){ Serial.print("INF:"); Serial.println(str); delay(LOGGER_DELAY); }
    void error(const String& str){ Serial.print("ERR:"); Serial.println(str);  delay(LOGGER_DELAY); }
	void warning(const String& str){ Serial.print("WAR:"); Serial.println(str);  delay(LOGGER_DELAY); }
#else
	void info(const String& str){}
	void error(const String& str){}
	void warning(const String& str){}
#endif
};

extern Logger gLog;

#endif // LOGGER_H
