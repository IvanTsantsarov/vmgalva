#ifndef LOGGER_H
#define LOGGER_H

#include "serialport.h"

#define LOGGER_DELAY 10

#define LOGGER 1

class EtherPort;

class Logger : public SerialPort
{
    bool mIsDebug = false;
    EtherPort* mEther = nullptr;
public:
    Logger() : SerialPort(0, 200) {}
    void setEther(EtherPort* ether);

    void debug(bool is){ mIsDebug = is; }

#ifdef LOGGER
    void info(const String& str){ Serial.print("I:"); Serial.println(str); delay(LOGGER_DELAY); }
    void error(const String& str);
    void warning(const String& str);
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


