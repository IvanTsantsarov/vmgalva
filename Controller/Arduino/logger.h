#ifndef LOGGER_H
#define LOGGER_H

#include "serialport.h"

#define LOGGER_DELAY 10

#define LOGGER 1

class EtherPort;

class Logger : public SerialPort
{
public:
    enum struct Color {

            FG_BLACK    = 30,
            FG_RED      = 31,
            FG_GREEN    = 32,
            FG_YELLOW   = 33,
            FG_BLUE     = 34,
            FG_MAGENTA  = 35,
            FG_CYAN     = 36,
            FG_WHITE    = 37,
            FG_DEFAULT  = 39,

            BG_BLACK    = 40,
            BG_RED      = 41,
            BG_GREEN    = 42,
            BG_YELLOW   = 43,
            BG_BLUE     = 44,
            BG_MAGENTA  = 45,
            BG_CYAN     = 46,
            BG_WHITE    = 47,
            BG_DEFAULT  = 49,

            FG_BLACK_BR    = 90,
            FG_RED_BR      = 91,
            FG_GREEN_BR    = 92,
            FG_YELLOW_BR   = 93,
            FG_BLUE_BR     = 94,
            FG_MAGENTA_BR  = 95,
            FG_CYAN_BR     = 96,
            FG_WHITE_BR    = 97,

            BG_BLACK_BR    = 100,
            BG_RED_BR      = 101,
            BG_GREEN_BR    = 102,
            BG_YELLOW_BR   = 103,
            BG_BLUE_BR     = 104,
            BG_MAGENTA_BR  = 105,
            BG_CYAN_BR     = 106,
            BG_WHITE_BR    = 107,

        };

private:
    bool mIsDebug = false;
    EtherPort* mEther = nullptr;
    bool mIsColor =
#ifdef __PC__
            true;
#else
            false;
#endif

    String makeColor(Logger::Color fg  = Color::BG_DEFAULT, Logger::Color bk = Color::FG_DEFAULT);
public:
    Logger();

    void setup(EtherPort *ether);

    void debug(bool is){ mIsDebug = is; }

    void setColor( bool is ){ mIsColor = is; }
    void setCurrentColor(Color fg = Color::FG_DEFAULT, Color bk = Color::BG_DEFAULT);
    bool isColor(){ return mIsColor; }

#ifdef LOGGER
    void printColor(const String& str, bool isSend, Color fg, Color bk = Color::BG_DEFAULT );
    void info(const String& str);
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


