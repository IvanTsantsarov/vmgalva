#include "logger.h"
#include "etherport.h"

Logger gLog;

Logger::Logger() : SerialPort(200)
{
}


String Logger::makeColor(Logger::Color fg, Logger::Color bk)
{
    // 033 is in octal!!!
    return String(F("\033[")) + String(ICAST(fg), DEC) + F(";") + String(ICAST(bk), DEC) + F("m");
}


void Logger::setup(EtherPort *ether)
{
    setupNormal(0);

    mEther = ether;
#ifdef __PC__
    printColor( F("ASCII table:"), false, Color::FG_YELLOW);

    uint8_t ascii[257];
    for( uint8_t i = 32; i < 255; i ++)
        ascii[i-32] = i;

    ascii[256] = 0;
    println( String(reinterpret_cast<char*>(ascii)) );
#endif
}

void Logger::setCurrentColor(Logger::Color fg, Logger::Color bk)
{
    if( mIsColor )
        print( makeColor(fg, bk) );
}

const char *Logger::timeString()
{
    long ms = static_cast<long>(millis());
    long h = ms / (60l*60l*1000l);
    ms -= h * (60l*60l*1000l);
    long m = ms / (60l*1000l);
    ms -= m * (60l*1000l);
    long s = ms / 1000l;
    ms -= s * 1000l;

    sprintf( mTimeString, "[%d:%02d:%02d::%04d]", ICAST(h), ICAST(m), ICAST(s), ICAST(ms) );

    return mTimeString;
}

void Logger::printColor(const String &str, bool isSend, Logger::Color fg, Logger::Color bk)
{
    String msg = mIsColor ? makeColor(fg, bk) + str : str;

    Serial.println(msg);
    delay(LOGGER_DELAY);

    if( isSend && mEther )
        mEther->sendLog(msg, 0);

    if( mIsColor )
        print( makeColor() );
}

void Logger::info(const String &str)
{
    printColor( String(timeString()) + String(F("I:")) + str, false, Color::FG_GREEN );
}

void Logger::error(const String &str)
{
    printColor( String(timeString()) + F("E:") + str, true, Color::FG_RED );
}

void Logger::warning(const String &str)
{
    printColor( String(F("W:")) + str, true, Color::FG_YELLOW );
}

void Logger::debug(const String &str)
{
    if( !mIsDebug) return;
    Serial.print(timeString());
    Serial.print(F("D:"));
    Serial.println(str);
    delay(LOGGER_DELAY);
}

void Logger::sendBuffer()
{

}

