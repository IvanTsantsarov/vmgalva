#ifndef LOGGER_H
#define LOGGER_H

#include "serialport.h"

#define LOGGER_DELAY 10

#define LOGGER 1

class Logger : public SerialPort
{
    bool mIsDebug = false;
public:
	Logger() : SerialPort(0, 200) {}

    void debug(bool is){ mIsDebug = is; }

#ifdef LOGGER
    void info(const String& str){ Serial.print("I:"); Serial.println(str); delay(LOGGER_DELAY); }
    void error(const String& str){ Serial.print("E:"); Serial.println(str);  delay(LOGGER_DELAY); }
    void warning(const String& str){ Serial.print("W:"); Serial.println(str);  delay(LOGGER_DELAY); }
    void debug(const String& str){ if( !mIsDebug) return; Serial.print("D:"); Serial.println(str);  delay(LOGGER_DELAY); }
#else
	void info(const String& str){}
	void error(const String& str){}
	void warning(const String& str){}
    void debug(const String& str){}
#endif
    void sendBuffer();
};

extern Logger gLog;

#endif // LOGGER_H

